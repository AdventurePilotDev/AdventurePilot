#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_4123319102707339098);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3497286036792916193);
void pose_H_mod_fun(double *state, double *out_8191642551332520378);
void pose_f_fun(double *state, double dt, double *out_520442097723238874);
void pose_F_fun(double *state, double dt, double *out_6584279025116758398);
void pose_h_4(double *state, double *unused, double *out_4978970683185074840);
void pose_H_4(double *state, double *unused, double *out_5102583137337950503);
void pose_h_10(double *state, double *unused, double *out_7709220035694319519);
void pose_H_10(double *state, double *unused, double *out_1634938432463718473);
void pose_h_13(double *state, double *unused, double *out_1264469236668480193);
void pose_H_13(double *state, double *unused, double *out_1890309312005617702);
void pose_h_14(double *state, double *unused, double *out_7448650089492096607);
void pose_H_14(double *state, double *unused, double *out_1139342280998465974);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}