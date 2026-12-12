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
void car_err_fun(double *nom_x, double *delta_x, double *out_3372348420631282884);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_2294297814446988138);
void car_H_mod_fun(double *state, double *out_5724595532577966348);
void car_f_fun(double *state, double dt, double *out_190599244303908648);
void car_F_fun(double *state, double dt, double *out_3060414274862282960);
void car_h_25(double *state, double *unused, double *out_857746661824478546);
void car_H_25(double *state, double *unused, double *out_7818456715946920428);
void car_h_24(double *state, double *unused, double *out_3410817682386405115);
void car_H_24(double *state, double *unused, double *out_1853394949950460294);
void car_h_30(double *state, double *unused, double *out_6103014251058513208);
void car_H_30(double *state, double *unused, double *out_7947795663090160498);
void car_h_26(double *state, double *unused, double *out_585191201536169080);
void car_H_26(double *state, double *unused, double *out_6886784038888574964);
void car_h_27(double *state, double *unused, double *out_30196828973521727);
void car_H_27(double *state, double *unused, double *out_8324185098818966207);
void car_h_29(double *state, double *unused, double *out_7793462085794194168);
void car_H_29(double *state, double *unused, double *out_6610822371949415174);
void car_h_28(double *state, double *unused, double *out_3066982880417854412);
void car_H_28(double *state, double *unused, double *out_1528423354879884600);
void car_h_31(double *state, double *unused, double *out_4495196190078500896);
void car_H_31(double *state, double *unused, double *out_7787810754069960000);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}