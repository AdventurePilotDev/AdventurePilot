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
void car_err_fun(double *nom_x, double *delta_x, double *out_2382033069419083305);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4546055804386870662);
void car_H_mod_fun(double *state, double *out_1606459616913179557);
void car_f_fun(double *state, double dt, double *out_2021951260679081628);
void car_F_fun(double *state, double dt, double *out_2401745017530780032);
void car_h_25(double *state, double *unused, double *out_2302226177726983265);
void car_H_25(double *state, double *unused, double *out_3297232208271485283);
void car_h_24(double *state, double *unused, double *out_1285429757468014299);
void car_H_24(double *state, double *unused, double *out_2826774726228146559);
void car_h_30(double *state, double *unused, double *out_3448065206998519150);
void car_H_30(double *state, double *unused, double *out_3167893261128245213);
void car_h_26(double *state, double *unused, double *out_4957591612645707503);
void car_H_26(double *state, double *unused, double *out_444271110602570941);
void car_h_27(double *state, double *unused, double *out_7944956048807940100);
void car_H_27(double *state, double *unused, double *out_993129949327820302);
void car_h_29(double *state, double *unused, double *out_2620515374147562331);
void car_H_29(double *state, double *unused, double *out_720232777541730731);
void car_h_28(double *state, double *unused, double *out_2982576051126646868);
void car_H_28(double *state, double *unused, double *out_1243397494023595520);
void car_h_31(double *state, double *unused, double *out_4393914173775977622);
void car_H_31(double *state, double *unused, double *out_3327878170148445711);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}