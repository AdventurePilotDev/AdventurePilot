#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_7572688899663191217);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6169745376034267390);
void pose_H_mod_fun(double *state, double *out_8796635023981279737);
void pose_f_fun(double *state, double dt, double *out_3218122275266411268);
void pose_F_fun(double *state, double dt, double *out_865124780626581993);
void pose_h_4(double *state, double *unused, double *out_936556799194596455);
void pose_H_4(double *state, double *unused, double *out_3644116638942199002);
void pose_h_10(double *state, double *unused, double *out_4916605336058272322);
void pose_H_10(double *state, double *unused, double *out_2229635986980800214);
void pose_h_13(double *state, double *unused, double *out_3833052054837889831);
void pose_H_13(double *state, double *unused, double *out_7477872102244723026);
void pose_h_14(double *state, double *unused, double *out_6972418113377256295);
void pose_H_14(double *state, double *unused, double *out_6726905071237571298);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}