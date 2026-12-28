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
void car_err_fun(double *nom_x, double *delta_x, double *out_6864550144418509613);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_9012697735416410549);
void car_H_mod_fun(double *state, double *out_2709509298452385251);
void car_f_fun(double *state, double dt, double *out_6120923288198188579);
void car_F_fun(double *state, double dt, double *out_6379677040371248811);
void car_h_25(double *state, double *unused, double *out_3955892916017713805);
void car_H_25(double *state, double *unused, double *out_2194182526732279589);
void car_h_24(double *state, double *unused, double *out_8962665436701423911);
void car_H_24(double *state, double *unused, double *out_4371396950339429562);
void car_h_30(double *state, double *unused, double *out_1570164520533309308);
void car_H_30(double *state, double *unused, double *out_4712515485239528216);
void car_h_26(double *state, double *unused, double *out_3418258195009114648);
void car_H_26(double *state, double *unused, double *out_1547320792141776635);
void car_h_27(double *state, double *unused, double *out_3012383063116051370);
void car_H_27(double *state, double *unused, double *out_2537752173439103305);
void car_h_29(double *state, double *unused, double *out_6649832591370073720);
void car_H_29(double *state, double *unused, double *out_5222746829553920400);
void car_h_28(double *state, double *unused, double *out_2342479070005218931);
void car_H_28(double *state, double *unused, double *out_140347812484389826);
void car_h_31(double *state, double *unused, double *out_538658811915911108);
void car_H_31(double *state, double *unused, double *out_2173528894375128111);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}