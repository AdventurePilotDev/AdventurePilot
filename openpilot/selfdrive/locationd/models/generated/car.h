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
void car_err_fun(double *nom_x, double *delta_x, double *out_2651668506556195210);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8168090055329672639);
void car_H_mod_fun(double *state, double *out_6524150311134550548);
void car_f_fun(double *state, double dt, double *out_2184128035146957116);
void car_F_fun(double *state, double dt, double *out_1739312479125116560);
void car_h_25(double *state, double *unused, double *out_1885191979214384615);
void car_H_25(double *state, double *unused, double *out_2729405536662763831);
void car_h_24(double *state, double *unused, double *out_9080726461361292924);
void car_H_24(double *state, double *unused, double *out_2090915967993224432);
void car_h_30(double *state, double *unused, double *out_8680279443741117816);
void car_H_30(double *state, double *unused, double *out_2600066589519523761);
void car_h_26(double *state, double *unused, double *out_4540557414133108853);
void car_H_26(double *state, double *unused, double *out_1012097782211292393);
void car_h_27(double *state, double *unused, double *out_6886865246875230260);
void car_H_27(double *state, double *unused, double *out_425303277719098850);
void car_h_29(double *state, double *unused, double *out_7922429298580299006);
void car_H_29(double *state, double *unused, double *out_3110297933833915945);
void car_h_28(double *state, double *unused, double *out_6493461308115978633);
void car_H_28(double *state, double *unused, double *out_6370458466219982757);
void car_h_31(double *state, double *unused, double *out_1062534011141100346);
void car_H_31(double *state, double *unused, double *out_2760051498539724259);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}