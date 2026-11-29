#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_7043914925795053912);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_421991847160312520);
void pose_H_mod_fun(double *state, double *out_993620529106940068);
void pose_f_fun(double *state, double dt, double *out_5185518558943660842);
void pose_F_fun(double *state, double dt, double *out_5492060233645895477);
void pose_h_4(double *state, double *unused, double *out_949012811639609797);
void pose_H_4(double *state, double *unused, double *out_1585038127971131199);
void pose_h_10(double *state, double *unused, double *out_6288523274796391040);
void pose_H_10(double *state, double *unused, double *out_8654892065470711374);
void pose_h_13(double *state, double *unused, double *out_1190730512483433058);
void pose_H_13(double *state, double *unused, double *out_4797311953303464000);
void pose_h_14(double *state, double *unused, double *out_1433372873947325020);
void pose_H_14(double *state, double *unused, double *out_5548278984310615728);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}