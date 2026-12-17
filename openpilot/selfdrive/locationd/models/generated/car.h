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
void car_err_fun(double *nom_x, double *delta_x, double *out_5812428135636467598);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6066668151243697326);
void car_H_mod_fun(double *state, double *out_713961861382857565);
void car_f_fun(double *state, double dt, double *out_7291596054435832998);
void car_F_fun(double *state, double dt, double *out_7251796592964755572);
void car_h_25(double *state, double *unused, double *out_4225580211842844343);
void car_H_25(double *state, double *unused, double *out_8479226364529379672);
void car_h_24(double *state, double *unused, double *out_5926228015278378097);
void car_H_24(double *state, double *unused, double *out_7794868110174672378);
void car_h_30(double *state, double *unused, double *out_7826043702156906909);
void car_H_30(double *state, double *unused, double *out_5960893406022131045);
void car_h_26(double *state, double *unused, double *out_8583893847317725719);
void car_H_26(double *state, double *unused, double *out_5174700394768579071);
void car_h_27(double *state, double *unused, double *out_4671250256779197480);
void car_H_27(double *state, double *unused, double *out_3737299334838187828);
void car_h_29(double *state, double *unused, double *out_4637776532246502954);
void car_H_29(double *state, double *unused, double *out_5450662061707738861);
void car_h_28(double *state, double *unused, double *out_7708036308223530165);
void car_H_28(double *state, double *unused, double *out_7913682994932282181);
void car_h_31(double *state, double *unused, double *out_4500774274127350232);
void car_H_31(double *state, double *unused, double *out_1402551114017562419);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}