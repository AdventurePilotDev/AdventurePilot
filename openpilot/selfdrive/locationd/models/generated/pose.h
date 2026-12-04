#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_1244775790324309153);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5958263193900381967);
void pose_H_mod_fun(double *state, double *out_2706404973546492706);
void pose_f_fun(double *state, double dt, double *out_8021121987594943493);
void pose_F_fun(double *state, double dt, double *out_7227122153728352053);
void pose_h_4(double *state, double *unused, double *out_2983260279006955628);
void pose_H_4(double *state, double *unused, double *out_1508457491663594602);
void pose_h_10(double *state, double *unused, double *out_3015440585028748272);
void pose_H_10(double *state, double *unused, double *out_5727908315932970387);
void pose_h_13(double *state, double *unused, double *out_9104184477344786467);
void pose_H_13(double *state, double *unused, double *out_5342212954966118626);
void pose_h_14(double *state, double *unused, double *out_3188935125283398652);
void pose_H_14(double *state, double *unused, double *out_4591245923958966898);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}