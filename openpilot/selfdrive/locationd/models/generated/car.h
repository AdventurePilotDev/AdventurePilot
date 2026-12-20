#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_4087997684610396640);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3897571495215218989);
void car_H_mod_fun(double *state, double *out_9167373065519376339);
void car_f_fun(double *state, double dt, double *out_6085217858131918703);
void car_F_fun(double *state, double dt, double *out_2935777416739098760);
void car_h_25(double *state, double *unused, double *out_1427024782948192071);
void car_H_25(double *state, double *unused, double *out_25815160392860898);
void car_h_24(double *state, double *unused, double *out_860815201921624844);
void car_H_24(double *state, double *unused, double *out_2199892623586007664);
void car_h_30(double *state, double *unused, double *out_3624594157411093763);
void car_H_30(double *state, double *unused, double *out_6890875181098755857);
void car_h_26(double *state, double *unused, double *out_3378168546381972016);
void car_H_26(double *state, double *unused, double *out_3767318479266917122);
void car_h_27(double *state, double *unused, double *out_4843298072597262087);
void car_H_27(double *state, double *unused, double *out_4716111869298330946);
void car_h_29(double *state, double *unused, double *out_4568104010312756198);
void car_H_29(double *state, double *unused, double *out_7401106525413148041);
void car_h_28(double *state, double *unused, double *out_158375195063583558);
void car_H_28(double *state, double *unused, double *out_2318707508343617467);
void car_h_31(double *state, double *unused, double *out_8394339947629224565);
void car_H_31(double *state, double *unused, double *out_4830801484099530);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}