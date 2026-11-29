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
void car_err_fun(double *nom_x, double *delta_x, double *out_3658948628638998361);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_7036907624015433890);
void car_H_mod_fun(double *state, double *out_1902514253510476578);
void car_f_fun(double *state, double dt, double *out_6121970659752602843);
void car_F_fun(double *state, double dt, double *out_8955534125037725019);
void car_h_25(double *state, double *unused, double *out_3793164230815678910);
void car_H_25(double *state, double *unused, double *out_6697345096438345687);
void car_h_24(double *state, double *unused, double *out_2605325922705237323);
void car_H_24(double *state, double *unused, double *out_8869994695443845253);
void car_h_30(double *state, double *unused, double *out_2342532838186795743);
void car_H_30(double *state, double *unused, double *out_7221702647143597731);
void car_h_26(double *state, double *unused, double *out_2279653191269312571);
void car_H_26(double *state, double *unused, double *out_8007895658397149705);
void car_h_27(double *state, double *unused, double *out_7069012043563135499);
void car_H_27(double *state, double *unused, double *out_5046939335343172820);
void car_h_29(double *state, double *unused, double *out_7344206105847641388);
void car_H_29(double *state, double *unused, double *out_7731933991457989915);
void car_h_28(double *state, double *unused, double *out_669970526149286353);
void car_H_28(double *state, double *unused, double *out_8751179810686235450);
void car_h_31(double *state, double *unused, double *out_7882744616543521770);
void car_H_31(double *state, double *unused, double *out_7381687556163798229);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}