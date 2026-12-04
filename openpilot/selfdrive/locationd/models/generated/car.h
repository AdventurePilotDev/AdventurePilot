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
void car_err_fun(double *nom_x, double *delta_x, double *out_4260830610287480065);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3070092341713566622);
void car_H_mod_fun(double *state, double *out_4350815416125077850);
void car_f_fun(double *state, double dt, double *out_1133592084626405498);
void car_F_fun(double *state, double dt, double *out_5227942553317573248);
void car_h_25(double *state, double *unused, double *out_2479512905115385578);
void car_H_25(double *state, double *unused, double *out_5117263178207285099);
void car_h_24(double *state, double *unused, double *out_4200267031570022920);
void car_H_24(double *state, double *unused, double *out_4554588487690095623);
void car_h_30(double *state, double *unused, double *out_2754706967399891467);
void car_H_30(double *state, double *unused, double *out_8801784565374658319);
void car_h_26(double *state, double *unused, double *out_3698216820301553902);
void car_H_26(double *state, double *unused, double *out_8858766497081341323);
void car_h_27(double *state, double *unused, double *out_124892415693312073);
void car_H_27(double *state, double *unused, double *out_7421365437150950080);
void car_h_29(double *state, double *unused, double *out_7756380235060737112);
void car_H_29(double *state, double *unused, double *out_9134728164020501113);
void car_h_28(double *state, double *unused, double *out_478423468983165444);
void car_H_28(double *state, double *unused, double *out_4229616892619519929);
void car_h_31(double *state, double *unused, double *out_8074291673709642679);
void car_H_31(double *state, double *unused, double *out_5086617216330324671);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}