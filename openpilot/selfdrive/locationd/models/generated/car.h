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
void car_err_fun(double *nom_x, double *delta_x, double *out_2197230473846784793);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_347775141889206161);
void car_H_mod_fun(double *state, double *out_3973688940910729122);
void car_f_fun(double *state, double dt, double *out_2579330907005017584);
void car_F_fun(double *state, double dt, double *out_3719574390354124002);
void car_h_25(double *state, double *unused, double *out_4594095450432081360);
void car_H_25(double *state, double *unused, double *out_7496669590900220799);
void car_h_24(double *state, double *unused, double *out_3995986378216651145);
void car_H_24(double *state, double *unused, double *out_5138688851786553852);
void car_h_30(double *state, double *unused, double *out_732411974003579708);
void car_H_30(double *state, double *unused, double *out_4033384141317714062);
void car_h_26(double *state, double *unused, double *out_8996495179837279582);
void car_H_26(double *state, double *unused, double *out_3755166272026164575);
void car_h_27(double *state, double *unused, double *out_3994067231372760048);
void car_H_27(double *state, double *unused, double *out_6208147453118138973);
void car_h_29(double *state, double *unused, double *out_4269261293657265937);
void car_H_29(double *state, double *unused, double *out_3523152797003321878);
void car_h_28(double *state, double *unused, double *out_8574391354778076480);
void car_H_28(double *state, double *unused, double *out_8605551814072852452);
void car_h_31(double *state, double *unused, double *out_4645055564542107947);
void car_H_31(double *state, double *unused, double *out_7527315552777181227);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}