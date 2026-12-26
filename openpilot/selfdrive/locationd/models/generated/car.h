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
void car_err_fun(double *nom_x, double *delta_x, double *out_7779346626114611385);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_2816837581369761396);
void car_H_mod_fun(double *state, double *out_8020848912958740588);
void car_f_fun(double *state, double dt, double *out_7241568490625769396);
void car_F_fun(double *state, double dt, double *out_803198778182456057);
void car_h_25(double *state, double *unused, double *out_5857631353763802806);
void car_H_25(double *state, double *unused, double *out_3117157087774075748);
void car_h_24(double *state, double *unused, double *out_169594617656825722);
void car_H_24(double *state, double *unused, double *out_3458414718817442353);
void car_h_30(double *state, double *unused, double *out_5700444685412673661);
void car_H_30(double *state, double *unused, double *out_598824129266827121);
void car_h_26(double *state, double *unused, double *out_698771417751828016);
void car_H_26(double *state, double *unused, double *out_6858660406648131972);
void car_h_27(double *state, double *unused, double *out_2820845302319470121);
void car_H_27(double *state, double *unused, double *out_5421259346717740729);
void car_h_29(double *state, double *unused, double *out_3096039364603976010);
void car_H_29(double *state, double *unused, double *out_7134622073587291762);
void car_h_28(double *state, double *unused, double *out_7976553598078747153);
void car_H_28(double *state, double *unused, double *out_5170991802021965511);
void car_h_31(double *state, double *unused, double *out_5818277493595397874);
void car_H_31(double *state, double *unused, double *out_3086511125897115320);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}