#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_6501064202225882545);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7743349045956638728);
void pose_H_mod_fun(double *state, double *out_8797390082079685110);
void pose_f_fun(double *state, double dt, double *out_4979351126940454305);
void pose_F_fun(double *state, double dt, double *out_1957193671753326845);
void pose_h_4(double *state, double *unused, double *out_1420479415166914340);
void pose_H_4(double *state, double *unused, double *out_1449049107656641739);
void pose_h_10(double *state, double *unused, double *out_2539753229881426083);
void pose_H_10(double *state, double *unused, double *out_3650480004557799361);
void pose_h_13(double *state, double *unused, double *out_7119579414598203172);
void pose_H_13(double *state, double *unused, double *out_6161582100660059190);
void pose_h_14(double *state, double *unused, double *out_4414985037874008833);
void pose_H_14(double *state, double *unused, double *out_2514191748682842790);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}