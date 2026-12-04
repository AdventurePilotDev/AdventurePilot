#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_863873626116625170) {
   out_863873626116625170[0] = delta_x[0] + nom_x[0];
   out_863873626116625170[1] = delta_x[1] + nom_x[1];
   out_863873626116625170[2] = delta_x[2] + nom_x[2];
   out_863873626116625170[3] = delta_x[3] + nom_x[3];
   out_863873626116625170[4] = delta_x[4] + nom_x[4];
   out_863873626116625170[5] = delta_x[5] + nom_x[5];
   out_863873626116625170[6] = delta_x[6] + nom_x[6];
   out_863873626116625170[7] = delta_x[7] + nom_x[7];
   out_863873626116625170[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7451858591344554876) {
   out_7451858591344554876[0] = -nom_x[0] + true_x[0];
   out_7451858591344554876[1] = -nom_x[1] + true_x[1];
   out_7451858591344554876[2] = -nom_x[2] + true_x[2];
   out_7451858591344554876[3] = -nom_x[3] + true_x[3];
   out_7451858591344554876[4] = -nom_x[4] + true_x[4];
   out_7451858591344554876[5] = -nom_x[5] + true_x[5];
   out_7451858591344554876[6] = -nom_x[6] + true_x[6];
   out_7451858591344554876[7] = -nom_x[7] + true_x[7];
   out_7451858591344554876[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_8968418346344256852) {
   out_8968418346344256852[0] = 1.0;
   out_8968418346344256852[1] = 0.0;
   out_8968418346344256852[2] = 0.0;
   out_8968418346344256852[3] = 0.0;
   out_8968418346344256852[4] = 0.0;
   out_8968418346344256852[5] = 0.0;
   out_8968418346344256852[6] = 0.0;
   out_8968418346344256852[7] = 0.0;
   out_8968418346344256852[8] = 0.0;
   out_8968418346344256852[9] = 0.0;
   out_8968418346344256852[10] = 1.0;
   out_8968418346344256852[11] = 0.0;
   out_8968418346344256852[12] = 0.0;
   out_8968418346344256852[13] = 0.0;
   out_8968418346344256852[14] = 0.0;
   out_8968418346344256852[15] = 0.0;
   out_8968418346344256852[16] = 0.0;
   out_8968418346344256852[17] = 0.0;
   out_8968418346344256852[18] = 0.0;
   out_8968418346344256852[19] = 0.0;
   out_8968418346344256852[20] = 1.0;
   out_8968418346344256852[21] = 0.0;
   out_8968418346344256852[22] = 0.0;
   out_8968418346344256852[23] = 0.0;
   out_8968418346344256852[24] = 0.0;
   out_8968418346344256852[25] = 0.0;
   out_8968418346344256852[26] = 0.0;
   out_8968418346344256852[27] = 0.0;
   out_8968418346344256852[28] = 0.0;
   out_8968418346344256852[29] = 0.0;
   out_8968418346344256852[30] = 1.0;
   out_8968418346344256852[31] = 0.0;
   out_8968418346344256852[32] = 0.0;
   out_8968418346344256852[33] = 0.0;
   out_8968418346344256852[34] = 0.0;
   out_8968418346344256852[35] = 0.0;
   out_8968418346344256852[36] = 0.0;
   out_8968418346344256852[37] = 0.0;
   out_8968418346344256852[38] = 0.0;
   out_8968418346344256852[39] = 0.0;
   out_8968418346344256852[40] = 1.0;
   out_8968418346344256852[41] = 0.0;
   out_8968418346344256852[42] = 0.0;
   out_8968418346344256852[43] = 0.0;
   out_8968418346344256852[44] = 0.0;
   out_8968418346344256852[45] = 0.0;
   out_8968418346344256852[46] = 0.0;
   out_8968418346344256852[47] = 0.0;
   out_8968418346344256852[48] = 0.0;
   out_8968418346344256852[49] = 0.0;
   out_8968418346344256852[50] = 1.0;
   out_8968418346344256852[51] = 0.0;
   out_8968418346344256852[52] = 0.0;
   out_8968418346344256852[53] = 0.0;
   out_8968418346344256852[54] = 0.0;
   out_8968418346344256852[55] = 0.0;
   out_8968418346344256852[56] = 0.0;
   out_8968418346344256852[57] = 0.0;
   out_8968418346344256852[58] = 0.0;
   out_8968418346344256852[59] = 0.0;
   out_8968418346344256852[60] = 1.0;
   out_8968418346344256852[61] = 0.0;
   out_8968418346344256852[62] = 0.0;
   out_8968418346344256852[63] = 0.0;
   out_8968418346344256852[64] = 0.0;
   out_8968418346344256852[65] = 0.0;
   out_8968418346344256852[66] = 0.0;
   out_8968418346344256852[67] = 0.0;
   out_8968418346344256852[68] = 0.0;
   out_8968418346344256852[69] = 0.0;
   out_8968418346344256852[70] = 1.0;
   out_8968418346344256852[71] = 0.0;
   out_8968418346344256852[72] = 0.0;
   out_8968418346344256852[73] = 0.0;
   out_8968418346344256852[74] = 0.0;
   out_8968418346344256852[75] = 0.0;
   out_8968418346344256852[76] = 0.0;
   out_8968418346344256852[77] = 0.0;
   out_8968418346344256852[78] = 0.0;
   out_8968418346344256852[79] = 0.0;
   out_8968418346344256852[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_8841907990701404949) {
   out_8841907990701404949[0] = state[0];
   out_8841907990701404949[1] = state[1];
   out_8841907990701404949[2] = state[2];
   out_8841907990701404949[3] = state[3];
   out_8841907990701404949[4] = state[4];
   out_8841907990701404949[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_8841907990701404949[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_8841907990701404949[7] = state[7];
   out_8841907990701404949[8] = state[8];
}
void F_fun(double *state, double dt, double *out_8521866503903427087) {
   out_8521866503903427087[0] = 1;
   out_8521866503903427087[1] = 0;
   out_8521866503903427087[2] = 0;
   out_8521866503903427087[3] = 0;
   out_8521866503903427087[4] = 0;
   out_8521866503903427087[5] = 0;
   out_8521866503903427087[6] = 0;
   out_8521866503903427087[7] = 0;
   out_8521866503903427087[8] = 0;
   out_8521866503903427087[9] = 0;
   out_8521866503903427087[10] = 1;
   out_8521866503903427087[11] = 0;
   out_8521866503903427087[12] = 0;
   out_8521866503903427087[13] = 0;
   out_8521866503903427087[14] = 0;
   out_8521866503903427087[15] = 0;
   out_8521866503903427087[16] = 0;
   out_8521866503903427087[17] = 0;
   out_8521866503903427087[18] = 0;
   out_8521866503903427087[19] = 0;
   out_8521866503903427087[20] = 1;
   out_8521866503903427087[21] = 0;
   out_8521866503903427087[22] = 0;
   out_8521866503903427087[23] = 0;
   out_8521866503903427087[24] = 0;
   out_8521866503903427087[25] = 0;
   out_8521866503903427087[26] = 0;
   out_8521866503903427087[27] = 0;
   out_8521866503903427087[28] = 0;
   out_8521866503903427087[29] = 0;
   out_8521866503903427087[30] = 1;
   out_8521866503903427087[31] = 0;
   out_8521866503903427087[32] = 0;
   out_8521866503903427087[33] = 0;
   out_8521866503903427087[34] = 0;
   out_8521866503903427087[35] = 0;
   out_8521866503903427087[36] = 0;
   out_8521866503903427087[37] = 0;
   out_8521866503903427087[38] = 0;
   out_8521866503903427087[39] = 0;
   out_8521866503903427087[40] = 1;
   out_8521866503903427087[41] = 0;
   out_8521866503903427087[42] = 0;
   out_8521866503903427087[43] = 0;
   out_8521866503903427087[44] = 0;
   out_8521866503903427087[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_8521866503903427087[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_8521866503903427087[47] = -dt*stiffness_front*state[0]/state[1];
   out_8521866503903427087[48] = -dt*stiffness_front*state[0]/state[1];
   out_8521866503903427087[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_8521866503903427087[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_8521866503903427087[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_8521866503903427087[52] = dt*stiffness_front*state[0]/state[1];
   out_8521866503903427087[53] = -9.8100000000000005*dt;
   out_8521866503903427087[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_8521866503903427087[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_8521866503903427087[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8521866503903427087[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8521866503903427087[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_8521866503903427087[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_8521866503903427087[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_8521866503903427087[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8521866503903427087[62] = 0;
   out_8521866503903427087[63] = 0;
   out_8521866503903427087[64] = 0;
   out_8521866503903427087[65] = 0;
   out_8521866503903427087[66] = 0;
   out_8521866503903427087[67] = 0;
   out_8521866503903427087[68] = 0;
   out_8521866503903427087[69] = 0;
   out_8521866503903427087[70] = 1;
   out_8521866503903427087[71] = 0;
   out_8521866503903427087[72] = 0;
   out_8521866503903427087[73] = 0;
   out_8521866503903427087[74] = 0;
   out_8521866503903427087[75] = 0;
   out_8521866503903427087[76] = 0;
   out_8521866503903427087[77] = 0;
   out_8521866503903427087[78] = 0;
   out_8521866503903427087[79] = 0;
   out_8521866503903427087[80] = 1;
}
void h_25(double *state, double *unused, double *out_5998417891920418615) {
   out_5998417891920418615[0] = state[6];
}
void H_25(double *state, double *unused, double *out_204260486284988255) {
   out_204260486284988255[0] = 0;
   out_204260486284988255[1] = 0;
   out_204260486284988255[2] = 0;
   out_204260486284988255[3] = 0;
   out_204260486284988255[4] = 0;
   out_204260486284988255[5] = 0;
   out_204260486284988255[6] = 1;
   out_204260486284988255[7] = 0;
   out_204260486284988255[8] = 0;
}
void h_24(double *state, double *unused, double *out_254703148927961385) {
   out_254703148927961385[0] = state[4];
   out_254703148927961385[1] = state[5];
}
void H_24(double *state, double *unused, double *out_8933541386187298864) {
   out_8933541386187298864[0] = 0;
   out_8933541386187298864[1] = 0;
   out_8933541386187298864[2] = 0;
   out_8933541386187298864[3] = 0;
   out_8933541386187298864[4] = 1;
   out_8933541386187298864[5] = 0;
   out_8933541386187298864[6] = 0;
   out_8933541386187298864[7] = 0;
   out_8933541386187298864[8] = 0;
   out_8933541386187298864[9] = 0;
   out_8933541386187298864[10] = 0;
   out_8933541386187298864[11] = 0;
   out_8933541386187298864[12] = 0;
   out_8933541386187298864[13] = 0;
   out_8933541386187298864[14] = 1;
   out_8933541386187298864[15] = 0;
   out_8933541386187298864[16] = 0;
   out_8933541386187298864[17] = 0;
}
void h_30(double *state, double *unused, double *out_1757247177287179632) {
   out_1757247177287179632[0] = state[4];
}
void H_30(double *state, double *unused, double *out_2314072472222260372) {
   out_2314072472222260372[0] = 0;
   out_2314072472222260372[1] = 0;
   out_2314072472222260372[2] = 0;
   out_2314072472222260372[3] = 0;
   out_2314072472222260372[4] = 1;
   out_2314072472222260372[5] = 0;
   out_2314072472222260372[6] = 0;
   out_2314072472222260372[7] = 0;
   out_2314072472222260372[8] = 0;
}
void h_26(double *state, double *unused, double *out_6758920444948025277) {
   out_6758920444948025277[0] = state[7];
}
void H_26(double *state, double *unused, double *out_3945763805159044479) {
   out_3945763805159044479[0] = 0;
   out_3945763805159044479[1] = 0;
   out_3945763805159044479[2] = 0;
   out_3945763805159044479[3] = 0;
   out_3945763805159044479[4] = 0;
   out_3945763805159044479[5] = 0;
   out_3945763805159044479[6] = 0;
   out_3945763805159044479[7] = 1;
   out_3945763805159044479[8] = 0;
}
void h_27(double *state, double *unused, double *out_328279186822859259) {
   out_328279186822859259[0] = state[3];
}
void H_27(double *state, double *unused, double *out_139309160421835461) {
   out_139309160421835461[0] = 0;
   out_139309160421835461[1] = 0;
   out_139309160421835461[2] = 0;
   out_139309160421835461[3] = 1;
   out_139309160421835461[4] = 0;
   out_139309160421835461[5] = 0;
   out_139309160421835461[6] = 0;
   out_139309160421835461[7] = 0;
   out_139309160421835461[8] = 0;
}
void h_29(double *state, double *unused, double *out_1153931292610702115) {
   out_1153931292610702115[0] = state[1];
}
void H_29(double *state, double *unused, double *out_2824303816536652556) {
   out_2824303816536652556[0] = 0;
   out_2824303816536652556[1] = 1;
   out_2824303816536652556[2] = 0;
   out_2824303816536652556[3] = 0;
   out_2824303816536652556[4] = 0;
   out_2824303816536652556[5] = 0;
   out_2824303816536652556[6] = 0;
   out_2824303816536652556[7] = 0;
   out_2824303816536652556[8] = 0;
}
void h_28(double *state, double *unused, double *out_8468030277443137881) {
   out_8468030277443137881[0] = state[0];
}
void H_28(double *state, double *unused, double *out_2258095200532878018) {
   out_2258095200532878018[0] = 1;
   out_2258095200532878018[1] = 0;
   out_2258095200532878018[2] = 0;
   out_2258095200532878018[3] = 0;
   out_2258095200532878018[4] = 0;
   out_2258095200532878018[5] = 0;
   out_2258095200532878018[6] = 0;
   out_2258095200532878018[7] = 0;
   out_2258095200532878018[8] = 0;
}
void h_31(double *state, double *unused, double *out_84684865249670242) {
   out_84684865249670242[0] = state[8];
}
void H_31(double *state, double *unused, double *out_4571971907392395955) {
   out_4571971907392395955[0] = 0;
   out_4571971907392395955[1] = 0;
   out_4571971907392395955[2] = 0;
   out_4571971907392395955[3] = 0;
   out_4571971907392395955[4] = 0;
   out_4571971907392395955[5] = 0;
   out_4571971907392395955[6] = 0;
   out_4571971907392395955[7] = 0;
   out_4571971907392395955[8] = 1;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_863873626116625170) {
  err_fun(nom_x, delta_x, out_863873626116625170);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_7451858591344554876) {
  inv_err_fun(nom_x, true_x, out_7451858591344554876);
}
void car_H_mod_fun(double *state, double *out_8968418346344256852) {
  H_mod_fun(state, out_8968418346344256852);
}
void car_f_fun(double *state, double dt, double *out_8841907990701404949) {
  f_fun(state,  dt, out_8841907990701404949);
}
void car_F_fun(double *state, double dt, double *out_8521866503903427087) {
  F_fun(state,  dt, out_8521866503903427087);
}
void car_h_25(double *state, double *unused, double *out_5998417891920418615) {
  h_25(state, unused, out_5998417891920418615);
}
void car_H_25(double *state, double *unused, double *out_204260486284988255) {
  H_25(state, unused, out_204260486284988255);
}
void car_h_24(double *state, double *unused, double *out_254703148927961385) {
  h_24(state, unused, out_254703148927961385);
}
void car_H_24(double *state, double *unused, double *out_8933541386187298864) {
  H_24(state, unused, out_8933541386187298864);
}
void car_h_30(double *state, double *unused, double *out_1757247177287179632) {
  h_30(state, unused, out_1757247177287179632);
}
void car_H_30(double *state, double *unused, double *out_2314072472222260372) {
  H_30(state, unused, out_2314072472222260372);
}
void car_h_26(double *state, double *unused, double *out_6758920444948025277) {
  h_26(state, unused, out_6758920444948025277);
}
void car_H_26(double *state, double *unused, double *out_3945763805159044479) {
  H_26(state, unused, out_3945763805159044479);
}
void car_h_27(double *state, double *unused, double *out_328279186822859259) {
  h_27(state, unused, out_328279186822859259);
}
void car_H_27(double *state, double *unused, double *out_139309160421835461) {
  H_27(state, unused, out_139309160421835461);
}
void car_h_29(double *state, double *unused, double *out_1153931292610702115) {
  h_29(state, unused, out_1153931292610702115);
}
void car_H_29(double *state, double *unused, double *out_2824303816536652556) {
  H_29(state, unused, out_2824303816536652556);
}
void car_h_28(double *state, double *unused, double *out_8468030277443137881) {
  h_28(state, unused, out_8468030277443137881);
}
void car_H_28(double *state, double *unused, double *out_2258095200532878018) {
  H_28(state, unused, out_2258095200532878018);
}
void car_h_31(double *state, double *unused, double *out_84684865249670242) {
  h_31(state, unused, out_84684865249670242);
}
void car_H_31(double *state, double *unused, double *out_4571971907392395955) {
  H_31(state, unused, out_4571971907392395955);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
