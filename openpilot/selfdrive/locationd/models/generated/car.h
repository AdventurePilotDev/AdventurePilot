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
void car_err_fun(double *nom_x, double *delta_x, double *out_9040438044467525451);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4993992133036589791);
void car_H_mod_fun(double *state, double *out_6834033074367770833);
void car_f_fun(double *state, double dt, double *out_1339079899933997220);
void car_F_fun(double *state, double dt, double *out_5381390802987613908);
void car_h_25(double *state, double *unused, double *out_173822641236496774);
void car_H_25(double *state, double *unused, double *out_5884912152339288624);
void car_h_24(double *state, double *unused, double *out_5777691559836199803);
void car_H_24(double *state, double *unused, double *out_3343153033729906601);
void car_h_30(double *state, double *unused, double *out_1020732847486163308);
void car_H_30(double *state, double *unused, double *out_8034135591242654794);
void car_h_26(double *state, double *unused, double *out_5378308669927685838);
void car_H_26(double *state, double *unused, double *out_8820328602496206768);
void car_h_27(double *state, double *unused, double *out_6862028093831179062);
void car_H_27(double *state, double *unused, double *out_8189014411282953605);
void car_h_29(double *state, double *unused, double *out_6586834031546673173);
void car_H_29(double *state, double *unused, double *out_8544366935557046978);
void car_h_28(double *state, double *unused, double *out_4154118545582491894);
void car_H_28(double *state, double *unused, double *out_3461967918487516404);
void car_h_31(double *state, double *unused, double *out_3367040680228284715);
void car_H_31(double *state, double *unused, double *out_8194120500262855292);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}