#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_956338883623171542);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5695863910298871921);
void pose_H_mod_fun(double *state, double *out_3458255515657359562);
void pose_f_fun(double *state, double dt, double *out_6718200832713248413);
void pose_F_fun(double *state, double dt, double *out_4171085251818102090);
void pose_h_4(double *state, double *unused, double *out_2230213775387620936);
void pose_H_4(double *state, double *unused, double *out_4513768065994915287);
void pose_h_10(double *state, double *unused, double *out_267891315579336803);
void pose_H_10(double *state, double *unused, double *out_1987999401280674496);
void pose_h_13(double *state, double *unused, double *out_4387184384396035649);
void pose_H_13(double *state, double *unused, double *out_3096863142321785642);
void pose_h_14(double *state, double *unused, double *out_1943727717146918045);
void pose_H_14(double *state, double *unused, double *out_7596556498290287583);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}