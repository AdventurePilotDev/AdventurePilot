#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_8260025774752176747);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_382816153589826267);
void pose_H_mod_fun(double *state, double *out_4778790813686379775);
void pose_f_fun(double *state, double dt, double *out_2224927705839095036);
void pose_F_fun(double *state, double dt, double *out_8964357738971059006);
void pose_h_4(double *state, double *unused, double *out_2852227208781279617);
void pose_H_4(double *state, double *unused, double *out_1069290993065578946);
void pose_h_10(double *state, double *unused, double *out_595663130616009105);
void pose_H_10(double *state, double *unused, double *out_7104352435485638637);
void pose_h_13(double *state, double *unused, double *out_2469970909340000873);
void pose_H_13(double *state, double *unused, double *out_2142982832266753855);
void pose_h_14(double *state, double *unused, double *out_7622549111000701598);
void pose_H_14(double *state, double *unused, double *out_2893949863273905583);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}