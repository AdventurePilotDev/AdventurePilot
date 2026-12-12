#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_435069173865462780);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7708362953470444164);
void pose_H_mod_fun(double *state, double *out_6434027006382546321);
void pose_f_fun(double *state, double dt, double *out_4118505233694462917);
void pose_F_fun(double *state, double dt, double *out_589768695108582155);
void pose_h_4(double *state, double *unused, double *out_5177569395501709296);
void pose_H_4(double *state, double *unused, double *out_5236079524499648217);
void pose_h_10(double *state, double *unused, double *out_7718441737224494942);
void pose_H_10(double *state, double *unused, double *out_2265400465742528293);
void pose_h_13(double *state, double *unused, double *out_5545303771652230395);
void pose_H_13(double *state, double *unused, double *out_2023805699167315416);
void pose_h_14(double *state, double *unused, double *out_8494298547547372123);
void pose_H_14(double *state, double *unused, double *out_8318867956795020513);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}