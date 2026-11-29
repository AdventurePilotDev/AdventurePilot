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
void live_H(double *in_vec, double *out_8280761821258397813);
void live_err_fun(double *nom_x, double *delta_x, double *out_7582993742359938446);
void live_inv_err_fun(double *nom_x, double *true_x, double *out_697951318717299143);
void live_H_mod_fun(double *state, double *out_4472694561309892255);
void live_f_fun(double *state, double dt, double *out_2888128406333245565);
void live_F_fun(double *state, double dt, double *out_1072189078549796498);
void live_h_4(double *state, double *unused, double *out_1059203182414214377);
void live_H_4(double *state, double *unused, double *out_334088845126816475);
void live_h_9(double *state, double *unused, double *out_5107405214816303182);
void live_H_9(double *state, double *unused, double *out_6953130090137630995);
void live_h_10(double *state, double *unused, double *out_5660495842425529065);
void live_H_10(double *state, double *unused, double *out_4025254914050941032);
void live_h_12(double *state, double *unused, double *out_8199295788146410920);
void live_H_12(double *state, double *unused, double *out_6715347222169549471);
void live_h_35(double *state, double *unused, double *out_2620009108985137303);
void live_H_35(double *state, double *unused, double *out_7430930595230159029);
void live_h_32(double *state, double *unused, double *out_7250032686855772631);
void live_H_32(double *state, double *unused, double *out_9074975141146383786);
void live_h_13(double *state, double *unused, double *out_6122299399991568766);
void live_H_13(double *state, double *unused, double *out_7656381043571169862);
void live_h_14(double *state, double *unused, double *out_5107405214816303182);
void live_H_14(double *state, double *unused, double *out_6953130090137630995);
void live_h_33(double *state, double *unused, double *out_285856527594001686);
void live_H_33(double *state, double *unused, double *out_819227185205678158);
void live_predict(double *in_x, double *in_P, double *in_Q, double dt);
}