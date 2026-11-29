#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_785966784861286404);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6478157856702096281);
void pose_H_mod_fun(double *state, double *out_9216476143927273721);
void pose_f_fun(double *state, double dt, double *out_7769445860570950187);
void pose_F_fun(double *state, double dt, double *out_4163924084603311387);
void pose_h_4(double *state, double *unused, double *out_1055624249599892189);
void pose_H_4(double *state, double *unused, double *out_5444668934083366149);
void pose_h_10(double *state, double *unused, double *out_3357050007149611070);
void pose_H_10(double *state, double *unused, double *out_7866112443117830443);
void pose_h_13(double *state, double *unused, double *out_6583273033262105881);
void pose_H_13(double *state, double *unused, double *out_4880067014401522045);
void pose_h_14(double *state, double *unused, double *out_2403391669474631888);
void pose_H_14(double *state, double *unused, double *out_8527457366378738445);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}