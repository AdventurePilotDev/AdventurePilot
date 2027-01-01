#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_3450530107541929007);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7907420861793020427);
void pose_H_mod_fun(double *state, double *out_1085745171077018156);
void pose_f_fun(double *state, double dt, double *out_5705408770603274819);
void pose_F_fun(double *state, double dt, double *out_2099233965434766268);
void pose_h_4(double *state, double *unused, double *out_2396112764309677885);
void pose_H_4(double *state, double *unused, double *out_1370607947939855293);
void pose_h_10(double *state, double *unused, double *out_2718025736619349843);
void pose_H_10(double *state, double *unused, double *out_6956036317130412424);
void pose_h_13(double *state, double *unused, double *out_145433289936112668);
void pose_H_13(double *state, double *unused, double *out_4582881773272188094);
void pose_h_14(double *state, double *unused, double *out_4656532735882401130);
void pose_H_14(double *state, double *unused, double *out_5333848804279339822);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}