#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_4730175571721146646);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_401263606157179144);
void pose_H_mod_fun(double *state, double *out_5564041206949532806);
void pose_f_fun(double *state, double dt, double *out_2071423381786571760);
void pose_F_fun(double *state, double dt, double *out_4787563091795090781);
void pose_h_4(double *state, double *unused, double *out_9111790595015401416);
void pose_H_4(double *state, double *unused, double *out_4366093725066634702);
void pose_h_10(double *state, double *unused, double *out_7445594412950972928);
void pose_H_10(double *state, double *unused, double *out_3045708124260396539);
void pose_h_13(double *state, double *unused, double *out_7149181176229038671);
void pose_H_13(double *state, double *unused, double *out_1153819899734301901);
void pose_h_14(double *state, double *unused, double *out_1826174932136168560);
void pose_H_14(double *state, double *unused, double *out_402852868727150173);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}