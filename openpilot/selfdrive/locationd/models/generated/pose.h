#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_7040239770793230850);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4517589385372299511);
void pose_H_mod_fun(double *state, double *out_224273768959047799);
void pose_f_fun(double *state, double dt, double *out_5429564435336811216);
void pose_F_fun(double *state, double dt, double *out_4344835214060195700);
void pose_h_4(double *state, double *unused, double *out_5056204636234754430);
void pose_H_4(double *state, double *unused, double *out_3547533440884859773);
void pose_h_10(double *state, double *unused, double *out_6132536803540800019);
void pose_H_10(double *state, double *unused, double *out_6465794306774190071);
void pose_h_13(double *state, double *unused, double *out_1232010447160843895);
void pose_H_13(double *state, double *unused, double *out_4112135360566703877);
void pose_h_14(double *state, double *unused, double *out_5640713208662431379);
void pose_H_14(double *state, double *unused, double *out_464745008589487477);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}