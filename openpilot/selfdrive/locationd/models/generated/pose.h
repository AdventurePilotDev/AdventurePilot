#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_7306137406364930013);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7731985541572101803);
void pose_H_mod_fun(double *state, double *out_2357892514343662519);
void pose_f_fun(double *state, double dt, double *out_9209317393000621669);
void pose_F_fun(double *state, double dt, double *out_3363876115489172373);
void pose_h_4(double *state, double *unused, double *out_1731756927085753388);
void pose_H_4(double *state, double *unused, double *out_3555839996226560623);
void pose_h_10(double *state, double *unused, double *out_8243580678694021048);
void pose_H_10(double *state, double *unused, double *out_2607855619500254485);
void pose_h_13(double *state, double *unused, double *out_6411632195047562507);
void pose_H_13(double *state, double *unused, double *out_277915467075963401);
void pose_h_14(double *state, double *unused, double *out_1165220223391440388);
void pose_H_14(double *state, double *unused, double *out_473051563931188327);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}