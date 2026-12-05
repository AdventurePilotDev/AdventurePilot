#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_7941541668268049019);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1965527658174404914);
void pose_H_mod_fun(double *state, double *out_3326106899140045661);
void pose_f_fun(double *state, double dt, double *out_853816981602312558);
void pose_F_fun(double *state, double dt, double *out_1832460529866288764);
void pose_h_4(double *state, double *unused, double *out_8435592646284871896);
void pose_H_4(double *state, double *unused, double *out_125696998038575637);
void pose_h_10(double *state, double *unused, double *out_2622306788926920947);
void pose_H_10(double *state, double *unused, double *out_7677876995222185641);
void pose_h_13(double *state, double *unused, double *out_4530751163487900856);
void pose_H_13(double *state, double *unused, double *out_690298917720419741);
void pose_h_14(double *state, double *unused, double *out_3071822017147693088);
void pose_H_14(double *state, double *unused, double *out_2957091434256796659);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}