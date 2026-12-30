import importlib.util
import json
import os
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest import mock

from jetlink.openpilot.settings import FileParams, Settings
from jetlink.openpilot.testing import FakeSubMaster, _PROBE, _foreign, check_adapter, check_fallback, check_seam
from openpilot.common.basedir import BASEDIR
from openpilot.sunnypilot import jetlink_adapter

_HAS_CAPNP = importlib.util.find_spec('capnp') is not None


class TestJetlinkAdapter(unittest.TestCase):
  def setUp(self):
    self.store = tempfile.TemporaryDirectory()
    self.addCleanup(self.store.cleanup)
    self.env = mock.patch.dict(os.environ, {'PARAMS_ROOT': self.store.name, 'OPENPILOT_PREFIX': 'd'})
    self.env.start()
    self.addCleanup(self.env.stop)

  def test_lightweight_imports_and_owner_config(self):
    heavy = ('openpilot.common.params', 'openpilot.common.swaglog', 'openpilot.cereal')
    run = subprocess.run(
      [sys.executable, '-c', _PROBE, jetlink_adapter.__name__],
      capture_output=True,
      text=True,
      timeout=60,
      check=True,
      env={**os.environ, 'PYTHONPATH': os.pathsep.join(p for p in sys.path if p)},
    )
    found = json.loads(run.stdout.strip().splitlines()[-1])
    name = jetlink_adapter.__name__
    allowed = {name.rsplit('.', i)[0] for i in range(name.count('.') + 1)}
    self.assertEqual(_foreign(found['import'], '', heavy, allowed), [])
    self.assertNotIn('error', found)
    self.assertEqual(_foreign(found['owner_config'], name.split('.')[0], heavy), [])
    self.assertTrue(found.get('config'))

    cfg = jetlink_adapter.owner_config()
    self.assertEqual(cfg.adapter, jetlink_adapter.__name__)
    self.assertIn(str(Path(BASEDIR) / 'jetlink_repo'), cfg.env['PYTHONPATH'])

  @unittest.skipUnless(_HAS_CAPNP, 'requires openpilot C extensions (capnp)')
  def test_adapter_contract_and_in_control(self):
    heavy = ('openpilot.common.params', 'openpilot.common.swaglog', 'openpilot.cereal')
    self.assertEqual(check_adapter(jetlink_adapter, heavy=heavy), [])

  def test_modeld_seams(self):
    self.assertEqual(check_seam(Path(BASEDIR) / 'openpilot/selfdrive/modeld/modeld.py'), [])
    self.assertEqual(check_seam(Path(BASEDIR) / 'openpilot/sunnypilot/modeld_v2/modeld.py'), [])

  def test_off_fallback(self):
    hooks = (
      'should_run',
      'status',
      'reason',
      'prepare',
      'handed_over',
      'state',
      'shutdown_step',
      'runtime',
      'lists_big_models',
      'big_catalog',
      'swap_events',
    )
    fallback = jetlink_adapter._Off('jetlink missing')
    self.assertEqual(check_fallback(fallback, hooks, link_on=jetlink_adapter.link_on), [])

  def test_file_params_round_trip(self):
    params_dir = Path(self.store.name) / 'd'
    op = jetlink_adapter.adapter()
    fp = FileParams(params_dir)
    settings = Settings(fp, op.keys)

    self.assertFalse(jetlink_adapter.link_on())
    self.assertEqual(settings.mode(), 'off')
    jetlink_adapter.set_link_mode_index(1)
    self.assertTrue(jetlink_adapter.link_on())
    self.assertTrue(jetlink_adapter.link_holds_port())
    self.assertEqual(fp.get_int(op.keys.link), 1)
    self.assertEqual(settings.mode(), 'usb')
    self.assertTrue(settings.holds_port())

    jetlink_adapter.set_link_mode_index(2)
    self.assertEqual(settings.mode(), 'ios')
    self.assertTrue(settings.holds_port())

    with self.assertRaises(ValueError):
      jetlink_adapter.set_link_mode_index(99)

    op.put(op.keys.charge_phone, True)
    self.assertTrue(op.get(op.keys.charge_phone))
    self.assertTrue(fp.get_bool(op.keys.charge_phone))
    self.assertTrue(settings.charge_phone())

    spec_val = {'sha256': 'abc123', 'display_name': 'Springbock Model'}
    prog_val = {'stage': 'build', 'frac': 0.5, 'msg': 'building'}
    fetch_val = {'state': 'downloading', 'name': 'Springbock Model', 'got': 100, 'total': 200}
    op.put(op.keys.spec, spec_val)
    op.put(op.keys.progress, prog_val)
    op.put(op.keys.fetch, fetch_val)

    self.assertEqual(op.get(op.keys.spec), spec_val)
    self.assertEqual(op.get(op.keys.progress), prog_val)
    self.assertEqual(op.get(op.keys.fetch), fetch_val)

    op.remove(op.keys.progress)
    self.assertIsNone(op.get(op.keys.progress))
    self.assertIsNone(fp.raw(op.keys.progress))

  def test_survives_params_dir_wipe(self):
    # Simulate openpilot C++ Params::clearAll() deleting all regular files inside PARAMS_ROOT/d/
    d_dir = Path(self.store.name) / 'd'
    d_dir.mkdir(parents=True, exist_ok=True)
    op = jetlink_adapter.adapter()
    jetlink_adapter.set_link_mode_index(1)
    op.put(op.keys.spec, {'sha256': 'deadbeef', 'display_name': 'Springbock Model'})
    op.put(op.keys.charge_phone, True)
    (d_dir / 'DummyUnrelatedParam').write_bytes(b'1')

    for entry in d_dir.iterdir():
      if entry.is_file():
        entry.unlink()

    fp = FileParams(d_dir)
    settings = Settings(fp, op.keys)
    self.assertEqual(jetlink_adapter.get_link_mode(), 'usb')
    self.assertTrue(jetlink_adapter.link_on())
    self.assertEqual(fp.get_int(op.keys.link), 1)
    self.assertEqual(settings.mode(), 'usb')
    self.assertTrue(settings.holds_port())
    self.assertEqual(op.get(op.keys.spec), {'sha256': 'deadbeef', 'display_name': 'Springbock Model'})
    self.assertTrue(op.get(op.keys.charge_phone))
    self.assertTrue(settings.charge_phone())

  def test_engaged_checks_mads_and_carcontrol(self):
    op = jetlink_adapter.adapter()
    sm_off = FakeSubMaster(
      carState=SimpleNamespace(),
      carControl=SimpleNamespace(enabled=False),
      carControlSP=SimpleNamespace(mads=SimpleNamespace(enabled=False)),
    )
    sm_mads = FakeSubMaster(
      carState=SimpleNamespace(),
      carControl=SimpleNamespace(enabled=False),
      carControlSP=SimpleNamespace(mads=SimpleNamespace(enabled=True)),
    )
    sm_cc = FakeSubMaster(
      carState=SimpleNamespace(),
      carControl=SimpleNamespace(enabled=True),
      carControlSP=SimpleNamespace(mads=SimpleNamespace(enabled=False)),
    )
    self.assertFalse(op.engaged(sm_off))
    self.assertTrue(op.engaged(sm_mads))
    self.assertTrue(op.engaged(sm_cc))


if __name__ == '__main__':
  unittest.main()
