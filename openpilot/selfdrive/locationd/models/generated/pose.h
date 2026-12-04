#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_8303482996506159674);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1253363579152155577);
void pose_H_mod_fun(double *state, double *out_2138997715649104949);
void pose_f_fun(double *state, double dt, double *out_5678710463159178523);
void pose_F_fun(double *state, double dt, double *out_6016861990010156710);
void pose_h_4(double *state, double *unused, double *out_4061914875619689303);
void pose_H_4(double *state, double *unused, double *out_941050233766206845);
void pose_h_10(double *state, double *unused, double *out_2826404171587420633);
void pose_H_10(double *state, double *unused, double *out_5459392450251934453);
void pose_h_13(double *state, double *unused, double *out_246711448484685259);
void pose_H_13(double *state, double *unused, double *out_2271223591566125956);
void pose_h_14(double *state, double *unused, double *out_7926796355594948117);
void pose_H_14(double *state, double *unused, double *out_4023838666061579141);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}