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
void car_err_fun(double *nom_x, double *delta_x, double *out_7839115540077041400);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8789360280664216925);
void car_H_mod_fun(double *state, double *out_3857074257850587658);
void car_f_fun(double *state, double dt, double *out_1451554595595577147);
void car_F_fun(double *state, double dt, double *out_4915036388253828548);
void car_h_25(double *state, double *unused, double *out_3265242826196283503);
void car_H_25(double *state, double *unused, double *out_5336113968061649579);
void car_h_24(double *state, double *unused, double *out_6166359686736355014);
void car_H_24(double *state, double *unused, double *out_7508763567067149145);
void car_h_30(double *state, double *unused, double *out_7720942483264379788);
void car_H_30(double *state, double *unused, double *out_2817781009554400952);
void car_h_26(double *state, double *unused, double *out_8664452336166042223);
void car_H_26(double *state, double *unused, double *out_9077617286935705803);
void car_h_27(double *state, double *unused, double *out_1736430441464562142);
void car_H_27(double *state, double *unused, double *out_4992544321354825863);
void car_h_29(double *state, double *unused, double *out_5724128322784326183);
void car_H_29(double *state, double *unused, double *out_2307549665240008768);
void car_h_28(double *state, double *unused, double *out_867974879344135509);
void car_H_28(double *state, double *unused, double *out_7389948682309539342);
void car_h_31(double *state, double *unused, double *out_3108056157845154358);
void car_H_31(double *state, double *unused, double *out_8742918684540494337);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}