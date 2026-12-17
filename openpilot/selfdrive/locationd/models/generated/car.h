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
void car_err_fun(double *nom_x, double *delta_x, double *out_4617884145146792832);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8637715434594711498);
void car_H_mod_fun(double *state, double *out_1417506594869276310);
void car_f_fun(double *state, double dt, double *out_6102209997242601595);
void car_F_fun(double *state, double dt, double *out_481509398232963983);
void car_h_25(double *state, double *unused, double *out_9112432893976621426);
void car_H_25(double *state, double *unused, double *out_4402663885404877087);
void car_h_24(double *state, double *unused, double *out_1389169605194493916);
void car_H_24(double *state, double *unused, double *out_870830397508135507);
void car_h_30(double *state, double *unused, double *out_9059117117448424301);
void car_H_30(double *state, double *unused, double *out_1884330926897628460);
void car_h_26(double *state, double *unused, double *out_3285107520527932925);
void car_H_26(double *state, double *unused, double *out_8144167204278933311);
void car_h_27(double *state, double *unused, double *out_4332637912072084545);
void car_H_27(double *state, double *unused, double *out_4059094238698053371);
void car_h_29(double *state, double *unused, double *out_5093545766802430323);
void car_H_29(double *state, double *unused, double *out_1374099582583236276);
void car_h_28(double *state, double *unused, double *out_3729322027395607028);
void car_H_28(double *state, double *unused, double *out_6456498599652766850);
void car_h_31(double *state, double *unused, double *out_6164706903621136465);
void car_H_31(double *state, double *unused, double *out_8770375306512284787);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}