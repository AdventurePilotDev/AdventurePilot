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
void car_err_fun(double *nom_x, double *delta_x, double *out_5393650821986956166);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5325991830510519606);
void car_H_mod_fun(double *state, double *out_3506178930691006639);
void car_f_fun(double *state, double dt, double *out_6450102111097075737);
void car_F_fun(double *state, double dt, double *out_4370076939728564587);
void car_h_25(double *state, double *unused, double *out_5268217430951758670);
void car_H_25(double *state, double *unused, double *out_7458189946533466956);
void car_h_24(double *state, double *unused, double *out_6906280353453016522);
void car_H_24(double *state, double *unused, double *out_8815904528170585094);
void car_h_30(double *state, double *unused, double *out_3254111823222401705);
void car_H_30(double *state, double *unused, double *out_4939856988026218329);
void car_h_26(double *state, double *unused, double *out_1406018148746596365);
void car_H_26(double *state, double *unused, double *out_4153663976772666355);
void car_h_27(double *state, double *unused, double *out_374512440129198165);
void car_H_27(double *state, double *unused, double *out_2716262916842275112);
void car_h_29(double *state, double *unused, double *out_649706502413704054);
void car_H_29(double *state, double *unused, double *out_4429625643711826145);
void car_h_28(double *state, double *unused, double *out_6477031875862392555);
void car_H_28(double *state, double *unused, double *out_8934719412928194897);
void car_h_31(double *state, double *unused, double *out_8264610355785669830);
void car_H_31(double *state, double *unused, double *out_6620842706068676960);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}