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
void car_err_fun(double *nom_x, double *delta_x, double *out_863873626116625170);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_7451858591344554876);
void car_H_mod_fun(double *state, double *out_8968418346344256852);
void car_f_fun(double *state, double dt, double *out_8841907990701404949);
void car_F_fun(double *state, double dt, double *out_8521866503903427087);
void car_h_25(double *state, double *unused, double *out_5998417891920418615);
void car_H_25(double *state, double *unused, double *out_204260486284988255);
void car_h_24(double *state, double *unused, double *out_254703148927961385);
void car_H_24(double *state, double *unused, double *out_8933541386187298864);
void car_h_30(double *state, double *unused, double *out_1757247177287179632);
void car_H_30(double *state, double *unused, double *out_2314072472222260372);
void car_h_26(double *state, double *unused, double *out_6758920444948025277);
void car_H_26(double *state, double *unused, double *out_3945763805159044479);
void car_h_27(double *state, double *unused, double *out_328279186822859259);
void car_H_27(double *state, double *unused, double *out_139309160421835461);
void car_h_29(double *state, double *unused, double *out_1153931292610702115);
void car_H_29(double *state, double *unused, double *out_2824303816536652556);
void car_h_28(double *state, double *unused, double *out_8468030277443137881);
void car_H_28(double *state, double *unused, double *out_2258095200532878018);
void car_h_31(double *state, double *unused, double *out_84684865249670242);
void car_H_31(double *state, double *unused, double *out_4571971907392395955);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}