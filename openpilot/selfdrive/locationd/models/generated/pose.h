#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_6426463083718475411);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4764126571249993926);
void pose_H_mod_fun(double *state, double *out_8662521706469208865);
void pose_f_fun(double *state, double dt, double *out_6320764885835602100);
void pose_F_fun(double *state, double dt, double *out_183906200626629674);
void pose_h_4(double *state, double *unused, double *out_6439855913412289352);
void pose_H_4(double *state, double *unused, double *out_281839959588612477);
void pose_h_10(double *state, double *unused, double *out_2745125714744841377);
void pose_H_10(double *state, double *unused, double *out_8171255494229460813);
void pose_h_13(double *state, double *unused, double *out_169499262075989786);
void pose_H_13(double *state, double *unused, double *out_2930433865743720324);
void pose_h_14(double *state, double *unused, double *out_7477722415154223541);
void pose_H_14(double *state, double *unused, double *out_3364628391883984773);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}