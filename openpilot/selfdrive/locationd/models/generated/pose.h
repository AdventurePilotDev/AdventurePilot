#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_5752392521994120541);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6358364182799037904);
void pose_H_mod_fun(double *state, double *out_5698428767427890214);
void pose_f_fun(double *state, double dt, double *out_1676707437132335500);
void pose_F_fun(double *state, double dt, double *out_5000793688590560382);
void pose_h_4(double *state, double *unused, double *out_5880927894773682783);
void pose_H_4(double *state, double *unused, double *out_8972650846218839467);
void pose_h_10(double *state, double *unused, double *out_7540651790471374702);
void pose_H_10(double *state, double *unused, double *out_2149315160785527264);
void pose_h_13(double *state, double *unused, double *out_3731703280184100666);
void pose_H_13(double *state, double *unused, double *out_1362019637902138538);
void pose_h_14(double *state, double *unused, double *out_2101003416039139250);
void pose_H_14(double *state, double *unused, double *out_5009409989879354938);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}