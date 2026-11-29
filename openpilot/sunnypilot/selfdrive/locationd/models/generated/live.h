#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void live_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_9(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_12(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_35(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_32(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_33(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_H(double *in_vec, double *out_79820711128058018);
void live_err_fun(double *nom_x, double *delta_x, double *out_4440471105238540726);
void live_inv_err_fun(double *nom_x, double *true_x, double *out_5963623859407343789);
void live_H_mod_fun(double *state, double *out_8234098929781222702);
void live_f_fun(double *state, double dt, double *out_3959359469235084575);
void live_F_fun(double *state, double dt, double *out_7587382836606046557);
void live_h_4(double *state, double *unused, double *out_1961890373996784665);
void live_H_4(double *state, double *unused, double *out_970020168537776640);
void live_h_9(double *state, double *unused, double *out_5436932683763913872);
void live_H_9(double *state, double *unused, double *out_6317198766726670830);
void live_h_10(double *state, double *unused, double *out_1091227121547948430);
void live_H_10(double *state, double *unused, double *out_8894857931063643077);
void live_h_12(double *state, double *unused, double *out_2210018580230010287);
void live_H_12(double *state, double *unused, double *out_4049436239494185155);
void live_h_35(double *state, double *unused, double *out_3140317114169521815);
void live_H_35(double *state, double *unused, double *out_6794999271819198864);
void live_h_32(double *state, double *unused, double *out_3778150173291912253);
void live_H_32(double *state, double *unused, double *out_322840001926835965);
void live_h_13(double *state, double *unused, double *out_8198361296932815380);
void live_H_13(double *state, double *unused, double *out_7842677738012151012);
void live_h_14(double *state, double *unused, double *out_5436932683763913872);
void live_H_14(double *state, double *unused, double *out_6317198766726670830);
void live_h_33(double *state, double *unused, double *out_2732364622239303977);
void live_H_33(double *state, double *unused, double *out_8501187797251495148);
void live_predict(double *in_x, double *in_P, double *in_Q, double dt);
}