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
void car_err_fun(double *nom_x, double *delta_x, double *out_3258745213085715983);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_1877885471217181800);
void car_H_mod_fun(double *state, double *out_1029984608083659272);
void car_f_fun(double *state, double dt, double *out_4565338692908433357);
void car_F_fun(double *state, double dt, double *out_2615651842116319740);
void car_h_25(double *state, double *unused, double *out_6406603408765158464);
void car_H_25(double *state, double *unused, double *out_8223571239713655107);
void car_h_24(double *state, double *unused, double *out_1163804666312220482);
void car_H_24(double *state, double *unused, double *out_6050921640708155541);
void car_h_30(double *state, double *unused, double *out_4276875408123720711);
void car_H_30(double *state, double *unused, double *out_3695874909586046909);
void car_h_26(double *state, double *unused, double *out_7313661459568053396);
void car_H_26(double *state, double *unused, double *out_4482067920839598883);
void car_h_27(double *state, double *unused, double *out_6282155750950655196);
void car_H_27(double *state, double *unused, double *out_5919468980769990126);
void car_h_29(double *state, double *unused, double *out_9168195397924985260);
void car_H_29(double *state, double *unused, double *out_4206106253900439093);
void car_h_28(double *state, double *unused, double *out_2224825857881473990);
void car_H_28(double *state, double *unused, double *out_6169736525465765344);
void car_h_31(double *state, double *unused, double *out_364231817585192472);
void car_H_31(double *state, double *unused, double *out_3855859818606247407);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}