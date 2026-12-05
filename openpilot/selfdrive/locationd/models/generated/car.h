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
void car_err_fun(double *nom_x, double *delta_x, double *out_4308279432894735058);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_2274927988878692135);
void car_H_mod_fun(double *state, double *out_204917587465969071);
void car_f_fun(double *state, double dt, double *out_3788500144283358583);
void car_F_fun(double *state, double dt, double *out_4125085490230478597);
void car_h_25(double *state, double *unused, double *out_6339515389544771065);
void car_H_25(double *state, double *unused, double *out_6474778532370335840);
void car_h_24(double *state, double *unused, double *out_8321947460129199666);
void car_H_24(double *state, double *unused, double *out_4302128933364836274);
void car_h_30(double *state, double *unused, double *out_5336393457814429615);
void car_H_30(double *state, double *unused, double *out_8993111490877584467);
void car_h_26(double *state, double *unused, double *out_6279903310716092050);
void car_H_26(double *state, double *unused, double *out_8667439571578415175);
void car_h_27(double *state, double *unused, double *out_1337842121883925420);
void car_H_27(double *state, double *unused, double *out_7230038511648023932);
void car_h_29(double *state, double *unused, double *out_2299607406370096930);
void car_H_29(double *state, double *unused, double *out_8943401238517574965);
void car_h_28(double *state, double *unused, double *out_3942247442692623071);
void car_H_28(double *state, double *unused, double *out_4420943818122446077);
void car_h_31(double *state, double *unused, double *out_4888883996915887898);
void car_H_31(double *state, double *unused, double *out_9153096399897784965);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}