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
void car_err_fun(double *nom_x, double *delta_x, double *out_4154099564133242242);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8230082747327284172);
void car_H_mod_fun(double *state, double *out_5309884964751124413);
void car_f_fun(double *state, double dt, double *out_6473515135026886340);
void car_F_fun(double *state, double dt, double *out_550439096397223316);
void car_h_25(double *state, double *unused, double *out_1119159870966402026);
void car_H_25(double *state, double *unused, double *out_2215866691958727905);
void car_h_24(double *state, double *unused, double *out_3041137514807183237);
void car_H_24(double *state, double *unused, double *out_4388516290964227471);
void car_h_30(double *state, double *unused, double *out_3122010843666836957);
void car_H_30(double *state, double *unused, double *out_302466266548520722);
void car_h_26(double *state, double *unused, double *out_6342764058035873894);
void car_H_26(double *state, double *unused, double *out_5957370010832784129);
void car_h_27(double *state, double *unused, double *out_3882513396694443619);
void car_H_27(double *state, double *unused, double *out_4519968950902392886);
void car_h_29(double *state, double *unused, double *out_3880751860126228822);
void car_H_29(double *state, double *unused, double *out_6233331677771943919);
void car_h_28(double *state, double *unused, double *out_845727345250110934);
void car_H_28(double *state, double *unused, double *out_4269701406206617668);
void car_h_31(double *state, double *unused, double *out_331471521662481141);
void car_H_31(double *state, double *unused, double *out_6583578113066135605);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}