#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_4075719161953238695);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1168146556994823383);
void pose_H_mod_fun(double *state, double *out_7977514511361665561);
void pose_f_fun(double *state, double dt, double *out_4224200867249150846);
void pose_F_fun(double *state, double dt, double *out_8124863195477113121);
void pose_h_4(double *state, double *unused, double *out_1966192294812302156);
void pose_H_4(double *state, double *unused, double *out_2824996126322584826);
void pose_h_10(double *state, double *unused, double *out_8010170091647275235);
void pose_H_10(double *state, double *unused, double *out_2554561813798080267);
void pose_h_13(double *state, double *unused, double *out_3971273659580727405);
void pose_H_13(double *state, double *unused, double *out_387277699009747975);
void pose_h_14(double *state, double *unused, double *out_1703497043691619589);
void pose_H_14(double *state, double *unused, double *out_1138244730016899703);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}