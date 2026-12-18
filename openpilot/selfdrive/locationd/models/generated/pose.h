#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_3161695401928714149);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4022915316220126476);
void pose_H_mod_fun(double *state, double *out_8850160037063845015);
void pose_f_fun(double *state, double dt, double *out_4935872753909487939);
void pose_F_fun(double *state, double dt, double *out_726780338820488346);
void pose_h_4(double *state, double *unused, double *out_379796861903153425);
void pose_H_4(double *state, double *unused, double *out_8842423034590993994);
void pose_h_10(double *state, double *unused, double *out_1242570471947012129);
void pose_H_10(double *state, double *unused, double *out_4554946350669895100);
void pose_h_13(double *state, double *unused, double *out_3536093260527639602);
void pose_H_13(double *state, double *unused, double *out_1231791826274293065);
void pose_h_14(double *state, double *unused, double *out_1908636444250280727);
void pose_H_14(double *state, double *unused, double *out_6521532606823185326);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}