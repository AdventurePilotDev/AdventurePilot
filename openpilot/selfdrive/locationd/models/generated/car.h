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
void car_err_fun(double *nom_x, double *delta_x, double *out_3655580563655407408);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6009145931012219320);
void car_H_mod_fun(double *state, double *out_3308551508398075669);
void car_f_fun(double *state, double dt, double *out_6207238596919810383);
void car_F_fun(double *state, double dt, double *out_7411675638642458135);
void car_h_25(double *state, double *unused, double *out_5847530488082734964);
void car_H_25(double *state, double *unused, double *out_5945004339399238710);
void car_h_24(double *state, double *unused, double *out_2806022998727379782);
void car_H_24(double *state, double *unused, double *out_3772354740393739144);
void car_h_30(double *state, double *unused, double *out_1173979042813860947);
void car_H_30(double *state, double *unused, double *out_8463337297906487337);
void car_h_26(double *state, double *unused, double *out_230469189912198512);
void car_H_26(double *state, double *unused, double *out_2203501020525182486);
void car_h_27(double *state, double *unused, double *out_8451935808891432615);
void car_H_27(double *state, double *unused, double *out_6288573986106062426);
void car_h_29(double *state, double *unused, double *out_8609122477242561760);
void car_H_29(double *state, double *unused, double *out_8973568642220879521);
void car_h_28(double *state, double *unused, double *out_3450262541230586970);
void car_H_28(double *state, double *unused, double *out_3891169625151348947);
void car_h_31(double *state, double *unused, double *out_6443766389786156523);
void car_H_31(double *state, double *unused, double *out_1577292918291831010);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}