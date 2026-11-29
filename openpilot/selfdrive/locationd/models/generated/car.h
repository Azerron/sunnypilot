#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_4223956979710894501);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_2234902310937298072);
void car_H_mod_fun(double *state, double *out_2918909446808084147);
void car_f_fun(double *state, double dt, double *out_2715964742222876241);
void car_F_fun(double *state, double dt, double *out_3343863651077447260);
void car_h_25(double *state, double *unused, double *out_2944934730913208470);
void car_H_25(double *state, double *unused, double *out_6334646400989230232);
void car_h_24(double *state, double *unused, double *out_854584784483402813);
void car_H_24(double *state, double *unused, double *out_4161996801983730666);
void car_h_30(double *state, double *unused, double *out_3418659247388607391);
void car_H_30(double *state, double *unused, double *out_8852979359496478859);
void car_h_26(double *state, double *unused, double *out_979292833893021621);
void car_H_26(double *state, double *unused, double *out_2593143082115174008);
void car_h_27(double *state, double *unused, double *out_9200759452872255724);
void car_H_27(double *state, double *unused, double *out_7370170643029129540);
void car_h_29(double *state, double *unused, double *out_5563309924618233374);
void car_H_29(double *state, double *unused, double *out_9083533369898680573);
void car_h_28(double *state, double *unused, double *out_4199086185211410079);
void car_H_28(double *state, double *unused, double *out_4280811686741340469);
void car_h_31(double *state, double *unused, double *out_5694942745805333414);
void car_H_31(double *state, double *unused, double *out_1966934979881822532);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}