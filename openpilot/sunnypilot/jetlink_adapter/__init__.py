"""Pure-Python JetLink adapter for sunnypilot 1.0 (MQB fork).

Top-level imports are Python standard library only so manager and jetlinkd stay
lightweight. File-backed param helpers bypass C++ params_keys.h so /data/openpilot/prebuilt
stays intact without recompiling extensions.
"""
from __future__ import annotations

import functools
import json
import os
import tempfile
import threading
from collections import namedtuple
from pathlib import Path

API = 4
OWNER = 'jetlinkd'

MODES = ('off', 'usb', 'ios', 'wifi')
PANEL_MODES = MODES[:3]
PORT_MODES = ('usb', 'ios')

_Keys = namedtuple('_Keys', 'link offroad progress spec big_model catalog charge_phone select fetch')
KEYS = _Keys(
  link='../jetlink/JetlinkLink',
  offroad='IsOffroad',
  progress='../jetlink/JetlinkProgress',
  spec='../jetlink/JetlinkSpec',
  big_model='ModelManager_ActiveBundleChestnut',
  catalog='ModelManager_ModelsCache_Chestnut',
  charge_phone='../jetlink/JetlinkChargePhone',
  select='ModelManager_DownloadRef',
  fetch='../jetlink/JetlinkFetch',
)

_FILE_KEYS = frozenset({KEYS.link, KEYS.spec, KEYS.progress, KEYS.charge_phone, KEYS.fetch})
_JSON_FILE_KEYS = frozenset({KEYS.spec, KEYS.progress, KEYS.fetch})
_CLEAR_ON_START_KEYS = (KEYS.progress, KEYS.fetch)

_AGNOS = os.path.isfile('/AGNOS')


def _params_dir() -> Path:
  """Return the active openpilot params directory following params.cc rules."""
  prefix = os.environ.get('OPENPILOT_PREFIX', '')
  root = os.environ.get('PARAMS_ROOT')
  if root is None:
    root = '/data/params' if _AGNOS else os.path.join(os.environ.get('HOME', ''), f'.comma{prefix}', 'params')
  return Path(root) / os.environ.get('OPENPILOT_PREFIX', 'd')


def read_file_param(key: str, directory: Path | str | None = None):
  """Read a file-backed JetLink param, returning None when unset or unreadable."""
  d = Path(directory) if directory is not None else _params_dir()
  target = (d / key).resolve()
  try:
    raw = target.read_bytes()
  except OSError:
    return None

  if key == KEYS.link:
    try:
      return int(raw.strip())
    except ValueError:
      return None
  if key == KEYS.charge_phone:
    return raw.strip() in (b'1', b'true', b'True')
  if key in _JSON_FILE_KEYS:
    try:
      return json.loads(raw.decode('utf-8'))
    except (UnicodeDecodeError, ValueError):
      return None
  return raw.decode('utf-8', errors='replace')


def write_file_param(key: str, value, directory: Path | str | None = None) -> None:
  """Atomically write a file-backed JetLink param matching params.cc / FileParams format."""
  d = Path(directory) if directory is not None else _params_dir()
  if not d.exists():
    d.mkdir(parents=True, exist_ok=True)
  target = (d / key).resolve()
  target.parent.mkdir(parents=True, exist_ok=True)

  if isinstance(value, bool):
    payload = b'1' if value else b'0'
  elif isinstance(value, int):
    payload = str(value).encode('ascii')
  elif key in _JSON_FILE_KEYS or isinstance(value, (dict, list)):
    payload = json.dumps(value).encode('utf-8')
  elif isinstance(value, bytes):
    payload = value
  else:
    payload = str(value).encode('utf-8')

  fd, tmp_name = tempfile.mkstemp(prefix=f'.{target.name}.', dir=str(target.parent))
  try:
    try:
      view = memoryview(payload)
      while view:
        written = os.write(fd, view)
        view = view[written:]
      os.fsync(fd)
    finally:
      os.close(fd)
    os.replace(tmp_name, target)
  except BaseException:
    try:
      os.unlink(tmp_name)
    except OSError:
      pass
    raise


def remove_file_param(key: str, directory: Path | str | None = None) -> None:
  """Remove a file-backed JetLink param if present."""
  d = Path(directory) if directory is not None else _params_dir()
  target = (d / key).resolve()
  try:
    target.unlink(missing_ok=True)
  except OSError:
    pass


def get_link_mode_index() -> int:
  """Return the configured JetlinkLink integer mode index (0 for off)."""
  idx = read_file_param(KEYS.link)
  return idx if isinstance(idx, int) and 0 <= idx < len(MODES) else 0


def get_link_mode() -> str:
  """Return the configured JetlinkLink mode string."""
  return MODES[get_link_mode_index()]


def set_link_mode_index(idx: int) -> None:
  """Persist a validated JetlinkLink mode index to the file-backed store."""
  if not isinstance(idx, int) or isinstance(idx, bool) or not 0 <= idx < len(MODES):
    raise ValueError(f"invalid JetlinkLink mode index: {idx!r}")
  write_file_param(KEYS.link, idx)


def link_on() -> bool:
  """Return True when JetLink is enabled (any mode other than off)."""
  return get_link_mode_index() != 0


def link_holds_port() -> bool:
  """Return True when JetLink claims the comma USB-C port (usb or ios)."""
  return get_link_mode() in PORT_MODES


def chestnut_cable(connected: bool | None = None) -> bool:
  """Return True only if an attached USB cable could be a Chestnut, not a JetLink host."""
  from openpilot.common.hardware.usb import cable_connected, usb_host_connected
  if connected is None:
    connected = cable_connected()
  return bool(connected and not link_holds_port() and not usb_host_connected())


@functools.cache
def _adapter_class():
  from jetlink.openpilot.interface import Keys, OwnerConfig
  from jetlink.openpilot.stock import Stock

  class Adapter(Stock):
    """JetLink Openpilot adapter over sunnypilot 1.0 with file-backed JetLink params."""

    KEYS = Keys(**KEYS._asdict())
    IN_CONTROL_SERVICES = ('carState', 'carControl', 'carControlSP')

    def get(self, key: str):
      if key in _FILE_KEYS:
        return read_file_param(key, self.params_dir())
      return super().get(key)

    def put(self, key: str, value, *, block: bool = False) -> None:
      if key in _FILE_KEYS:
        write_file_param(key, value, self.params_dir())
        return
      super().put(key, value, block=block)

    def remove(self, key: str) -> None:
      if key in _FILE_KEYS:
        remove_file_param(key, self.params_dir())
        return
      super().remove(key)

    def chestnut_present(self) -> bool:
      from openpilot.selfdrive.modeld.helpers import chestnut_present
      return chestnut_present()

    def engaged(self, sm) -> bool:
      return bool(sm['carControl'].enabled or sm['carControlSP'].mads.enabled)

    def model_constants(self):
      from openpilot.sunnypilot.modeld_v2.constants import ModelConstants
      return ModelConstants

    def action_function(self):
      from openpilot.selfdrive.modeld.modeld import get_action_from_model
      return get_action_from_model

    def small_reset(self, small):
      names = ('input_queues', 'state_pairs', 'packed_input', 'outputs')
      if not all(hasattr(small, name) for name in names):
        return super().small_reset(small)
      from jetlink.openpilot.warp import reset_queues
      queues = [q for name, next_name in small.state_pairs.items()
                for q in (small.input_queues[name], small.outputs[next_name])]
      return reset_queues(queues, (small.packed_input,), getattr(small, 'prev_desire', None))

    def camera_clients(self):
      import time
      from msgq.visionipc import VisionIpcClient
      from openpilot.cereal.visionipc import VisionStreamType

      available = VisionIpcClient.available_streams('camerad', False)
      if not available:
        return None
      kinds = [VisionStreamType.VISION_STREAM_WIDE_ROAD]
      if VisionStreamType.VISION_STREAM_NARROW_ROAD in available:
        kinds.insert(0, VisionStreamType.VISION_STREAM_NARROW_ROAD)
      clients = [VisionIpcClient('camerad', kind, True) for kind in kinds]
      end = time.monotonic() + 5.0
      for client in clients:
        while not client.connect(False):
          if time.monotonic() > end:
            return None
          time.sleep(0.05)
      return clients[0], clients[-1]

    @classmethod
    def owner_config(cls) -> OwnerConfig:
      cfg = super().owner_config()
      pythonpath = os.pathsep.join((str(cfg.cwd), str(cfg.cwd / 'jetlink_repo')))
      return OwnerConfig(
        params_dir=cfg.params_dir,
        keys=cfg.keys,
        chestnut_ids=cfg.chestnut_ids,
        adapter=cls.__module__,
        cwd=cfg.cwd,
        env={**cfg.env, 'PYTHONPATH': pythonpath},
        log_file=cfg.log_file,
      )

    @classmethod
    def main(cls) -> None:
      params_dir = cls().params_dir()
      for key in _CLEAR_ON_START_KEYS:
        remove_file_param(key, params_dir)
      from jetlink.openpilot.owner import main
      main(cls.owner_config())

  return Adapter


def adapter():
  """Construct the JetLink Openpilot adapter instance."""
  return _adapter_class()()


def owner_config():
  """Return lightweight OwnerConfig for jetlinkd without heavy imports."""
  return _adapter_class().owner_config()


def main() -> None:
  """Entrypoint for the resident jetlinkd USB gadget owner process."""
  _adapter_class().main()


_hooks = None
_making = threading.Lock()


def hooks():
  """Return process-wide JetLink hooks or safe _Off fallback on error."""
  global _hooks
  with _making:
    if _hooks is None:
      _hooks = _guard()
    return _hooks


def _guard():
  try:
    import jetlink
    if getattr(jetlink, '__file__', None) is None:
      return _Off()
    from jetlink.openpilot.hooks import Hooks
  except ModuleNotFoundError as e:
    if e.name == 'jetlink':
      return _Off()
    if (e.name or '').startswith('jetlink.'):
      return _unusable("jetlink package too old for this build", e)
    return _unusable(f"jetlink failed to load: {e}", e)
  except Exception as e:
    return _unusable(f"jetlink failed to load: {type(e).__name__}: {e}", e)
  try:
    return Hooks(API, adapter, link_on=link_on, log=_cloudlog)
  except Exception as e:
    return _unusable(str(e), e)


def _cloudlog():
  from openpilot.common.swaglog import cloudlog
  return cloudlog


def _unusable(why: str, error: Exception) -> _Off:
  try:
    _cloudlog().error("jetlink: %s", why, exc_info=error)
  except Exception:
    pass
  return _Off(why)


class _Off:
  """Fallback hooks when jetlink is absent or failed to load."""

  ANSWERS = {
    'should_run': False,
    'status': None,
    'prepare': False,
    'attach': lambda model, *_: model,
    'handed_over': False,
    'state': 'none',
    'shutdown_step': lambda wanted, reason='': wanted,
    'request_shutdown': False,
    'shutdown_pending': False,
    'model_state': None,
    'lists_big_models': False,
    'big_catalog': None,
    'listed_ref': None,
    'runtime': None,
    'swap_events': None,
  }

  def __init__(self, why: str = ''):
    self.why = why

  def reason(self) -> str | None:
    return self.why if self.why and link_on() else None

  def __getattr__(self, name: str):
    if name not in self.ANSWERS:
      raise AttributeError(name)
    answer = self.ANSWERS[name]
    return answer if callable(answer) else lambda *args: answer


def _hook(name: str):
  def call(*args):
    return getattr(hooks(), name)(*args)
  call.__name__ = call.__qualname__ = name
  return call


HOOK_NAMES = (*_Off.ANSWERS, 'reason')
(
  should_run,
  status,
  prepare,
  attach,
  handed_over,
  state,
  shutdown_step,
  request_shutdown,
  shutdown_pending,
  model_state,
  lists_big_models,
  big_catalog,
  listed_ref,
  runtime,
  swap_events,
  reason,
) = map(_hook, HOOK_NAMES)
