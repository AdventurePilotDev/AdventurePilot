#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_8671762424529403446);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1397291771381643074);
void pose_H_mod_fun(double *state, double *out_4697449342306381098);
void pose_f_fun(double *state, double dt, double *out_5164270133459863248);
void pose_F_fun(double *state, double dt, double *out_7873013763646901939);
void pose_h_4(double *state, double *unused, double *out_134519841797385298);
void pose_H_4(double *state, double *unused, double *out_9134667694473854154);
void pose_h_10(double *state, double *unused, double *out_5667229312182531519);
void pose_H_10(double *state, double *unused, double *out_1991114127340931663);
void pose_h_13(double *state, double *unused, double *out_4982311811290779640);
void pose_H_13(double *state, double *unused, double *out_1524036486157153225);
void pose_h_14(double *state, double *unused, double *out_2641401796433646993);
void pose_H_14(double *state, double *unused, double *out_5171426838134369625);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}