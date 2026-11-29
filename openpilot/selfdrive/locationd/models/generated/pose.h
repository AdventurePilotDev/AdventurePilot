#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_1534392369499749630);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6319865480001138878);
void pose_H_mod_fun(double *state, double *out_3914691251928350058);
void pose_f_fun(double *state, double dt, double *out_5779885195730678506);
void pose_F_fun(double *state, double dt, double *out_6990928201344126529);
void pose_h_4(double *state, double *unused, double *out_9034336687541093152);
void pose_H_4(double *state, double *unused, double *out_4668852253983062665);
void pose_h_10(double *state, double *unused, double *out_8282637857160674816);
void pose_H_10(double *state, double *unused, double *out_1936797985805380995);
void pose_h_13(double *state, double *unused, double *out_2997792093031496190);
void pose_H_13(double *state, double *unused, double *out_6167260611409788022);
void pose_h_14(double *state, double *unused, double *out_3222920633581703975);
void pose_H_14(double *state, double *unused, double *out_1586063821687690369);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}