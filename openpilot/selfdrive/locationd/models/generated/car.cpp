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
void err_fun(double *nom_x, double *delta_x, double *out_9040438044467525451) {
   out_9040438044467525451[0] = delta_x[0] + nom_x[0];
   out_9040438044467525451[1] = delta_x[1] + nom_x[1];
   out_9040438044467525451[2] = delta_x[2] + nom_x[2];
   out_9040438044467525451[3] = delta_x[3] + nom_x[3];
   out_9040438044467525451[4] = delta_x[4] + nom_x[4];
   out_9040438044467525451[5] = delta_x[5] + nom_x[5];
   out_9040438044467525451[6] = delta_x[6] + nom_x[6];
   out_9040438044467525451[7] = delta_x[7] + nom_x[7];
   out_9040438044467525451[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4993992133036589791) {
   out_4993992133036589791[0] = -nom_x[0] + true_x[0];
   out_4993992133036589791[1] = -nom_x[1] + true_x[1];
   out_4993992133036589791[2] = -nom_x[2] + true_x[2];
   out_4993992133036589791[3] = -nom_x[3] + true_x[3];
   out_4993992133036589791[4] = -nom_x[4] + true_x[4];
   out_4993992133036589791[5] = -nom_x[5] + true_x[5];
   out_4993992133036589791[6] = -nom_x[6] + true_x[6];
   out_4993992133036589791[7] = -nom_x[7] + true_x[7];
   out_4993992133036589791[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_6834033074367770833) {
   out_6834033074367770833[0] = 1.0;
   out_6834033074367770833[1] = 0.0;
   out_6834033074367770833[2] = 0.0;
   out_6834033074367770833[3] = 0.0;
   out_6834033074367770833[4] = 0.0;
   out_6834033074367770833[5] = 0.0;
   out_6834033074367770833[6] = 0.0;
   out_6834033074367770833[7] = 0.0;
   out_6834033074367770833[8] = 0.0;
   out_6834033074367770833[9] = 0.0;
   out_6834033074367770833[10] = 1.0;
   out_6834033074367770833[11] = 0.0;
   out_6834033074367770833[12] = 0.0;
   out_6834033074367770833[13] = 0.0;
   out_6834033074367770833[14] = 0.0;
   out_6834033074367770833[15] = 0.0;
   out_6834033074367770833[16] = 0.0;
   out_6834033074367770833[17] = 0.0;
   out_6834033074367770833[18] = 0.0;
   out_6834033074367770833[19] = 0.0;
   out_6834033074367770833[20] = 1.0;
   out_6834033074367770833[21] = 0.0;
   out_6834033074367770833[22] = 0.0;
   out_6834033074367770833[23] = 0.0;
   out_6834033074367770833[24] = 0.0;
   out_6834033074367770833[25] = 0.0;
   out_6834033074367770833[26] = 0.0;
   out_6834033074367770833[27] = 0.0;
   out_6834033074367770833[28] = 0.0;
   out_6834033074367770833[29] = 0.0;
   out_6834033074367770833[30] = 1.0;
   out_6834033074367770833[31] = 0.0;
   out_6834033074367770833[32] = 0.0;
   out_6834033074367770833[33] = 0.0;
   out_6834033074367770833[34] = 0.0;
   out_6834033074367770833[35] = 0.0;
   out_6834033074367770833[36] = 0.0;
   out_6834033074367770833[37] = 0.0;
   out_6834033074367770833[38] = 0.0;
   out_6834033074367770833[39] = 0.0;
   out_6834033074367770833[40] = 1.0;
   out_6834033074367770833[41] = 0.0;
   out_6834033074367770833[42] = 0.0;
   out_6834033074367770833[43] = 0.0;
   out_6834033074367770833[44] = 0.0;
   out_6834033074367770833[45] = 0.0;
   out_6834033074367770833[46] = 0.0;
   out_6834033074367770833[47] = 0.0;
   out_6834033074367770833[48] = 0.0;
   out_6834033074367770833[49] = 0.0;
   out_6834033074367770833[50] = 1.0;
   out_6834033074367770833[51] = 0.0;
   out_6834033074367770833[52] = 0.0;
   out_6834033074367770833[53] = 0.0;
   out_6834033074367770833[54] = 0.0;
   out_6834033074367770833[55] = 0.0;
   out_6834033074367770833[56] = 0.0;
   out_6834033074367770833[57] = 0.0;
   out_6834033074367770833[58] = 0.0;
   out_6834033074367770833[59] = 0.0;
   out_6834033074367770833[60] = 1.0;
   out_6834033074367770833[61] = 0.0;
   out_6834033074367770833[62] = 0.0;
   out_6834033074367770833[63] = 0.0;
   out_6834033074367770833[64] = 0.0;
   out_6834033074367770833[65] = 0.0;
   out_6834033074367770833[66] = 0.0;
   out_6834033074367770833[67] = 0.0;
   out_6834033074367770833[68] = 0.0;
   out_6834033074367770833[69] = 0.0;
   out_6834033074367770833[70] = 1.0;
   out_6834033074367770833[71] = 0.0;
   out_6834033074367770833[72] = 0.0;
   out_6834033074367770833[73] = 0.0;
   out_6834033074367770833[74] = 0.0;
   out_6834033074367770833[75] = 0.0;
   out_6834033074367770833[76] = 0.0;
   out_6834033074367770833[77] = 0.0;
   out_6834033074367770833[78] = 0.0;
   out_6834033074367770833[79] = 0.0;
   out_6834033074367770833[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_1339079899933997220) {
   out_1339079899933997220[0] = state[0];
   out_1339079899933997220[1] = state[1];
   out_1339079899933997220[2] = state[2];
   out_1339079899933997220[3] = state[3];
   out_1339079899933997220[4] = state[4];
   out_1339079899933997220[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_1339079899933997220[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_1339079899933997220[7] = state[7];
   out_1339079899933997220[8] = state[8];
}
void F_fun(double *state, double dt, double *out_5381390802987613908) {
   out_5381390802987613908[0] = 1;
   out_5381390802987613908[1] = 0;
   out_5381390802987613908[2] = 0;
   out_5381390802987613908[3] = 0;
   out_5381390802987613908[4] = 0;
   out_5381390802987613908[5] = 0;
   out_5381390802987613908[6] = 0;
   out_5381390802987613908[7] = 0;
   out_5381390802987613908[8] = 0;
   out_5381390802987613908[9] = 0;
   out_5381390802987613908[10] = 1;
   out_5381390802987613908[11] = 0;
   out_5381390802987613908[12] = 0;
   out_5381390802987613908[13] = 0;
   out_5381390802987613908[14] = 0;
   out_5381390802987613908[15] = 0;
   out_5381390802987613908[16] = 0;
   out_5381390802987613908[17] = 0;
   out_5381390802987613908[18] = 0;
   out_5381390802987613908[19] = 0;
   out_5381390802987613908[20] = 1;
   out_5381390802987613908[21] = 0;
   out_5381390802987613908[22] = 0;
   out_5381390802987613908[23] = 0;
   out_5381390802987613908[24] = 0;
   out_5381390802987613908[25] = 0;
   out_5381390802987613908[26] = 0;
   out_5381390802987613908[27] = 0;
   out_5381390802987613908[28] = 0;
   out_5381390802987613908[29] = 0;
   out_5381390802987613908[30] = 1;
   out_5381390802987613908[31] = 0;
   out_5381390802987613908[32] = 0;
   out_5381390802987613908[33] = 0;
   out_5381390802987613908[34] = 0;
   out_5381390802987613908[35] = 0;
   out_5381390802987613908[36] = 0;
   out_5381390802987613908[37] = 0;
   out_5381390802987613908[38] = 0;
   out_5381390802987613908[39] = 0;
   out_5381390802987613908[40] = 1;
   out_5381390802987613908[41] = 0;
   out_5381390802987613908[42] = 0;
   out_5381390802987613908[43] = 0;
   out_5381390802987613908[44] = 0;
   out_5381390802987613908[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_5381390802987613908[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_5381390802987613908[47] = -dt*stiffness_front*state[0]/state[1];
   out_5381390802987613908[48] = -dt*stiffness_front*state[0]/state[1];
   out_5381390802987613908[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_5381390802987613908[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_5381390802987613908[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_5381390802987613908[52] = dt*stiffness_front*state[0]/state[1];
   out_5381390802987613908[53] = -9.8100000000000005*dt;
   out_5381390802987613908[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_5381390802987613908[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_5381390802987613908[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5381390802987613908[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5381390802987613908[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_5381390802987613908[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_5381390802987613908[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_5381390802987613908[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5381390802987613908[62] = 0;
   out_5381390802987613908[63] = 0;
   out_5381390802987613908[64] = 0;
   out_5381390802987613908[65] = 0;
   out_5381390802987613908[66] = 0;
   out_5381390802987613908[67] = 0;
   out_5381390802987613908[68] = 0;
   out_5381390802987613908[69] = 0;
   out_5381390802987613908[70] = 1;
   out_5381390802987613908[71] = 0;
   out_5381390802987613908[72] = 0;
   out_5381390802987613908[73] = 0;
   out_5381390802987613908[74] = 0;
   out_5381390802987613908[75] = 0;
   out_5381390802987613908[76] = 0;
   out_5381390802987613908[77] = 0;
   out_5381390802987613908[78] = 0;
   out_5381390802987613908[79] = 0;
   out_5381390802987613908[80] = 1;
}
void h_25(double *state, double *unused, double *out_173822641236496774) {
   out_173822641236496774[0] = state[6];
}
void H_25(double *state, double *unused, double *out_5884912152339288624) {
   out_5884912152339288624[0] = 0;
   out_5884912152339288624[1] = 0;
   out_5884912152339288624[2] = 0;
   out_5884912152339288624[3] = 0;
   out_5884912152339288624[4] = 0;
   out_5884912152339288624[5] = 0;
   out_5884912152339288624[6] = 1;
   out_5884912152339288624[7] = 0;
   out_5884912152339288624[8] = 0;
}
void h_24(double *state, double *unused, double *out_5777691559836199803) {
   out_5777691559836199803[0] = state[4];
   out_5777691559836199803[1] = state[5];
}
void H_24(double *state, double *unused, double *out_3343153033729906601) {
   out_3343153033729906601[0] = 0;
   out_3343153033729906601[1] = 0;
   out_3343153033729906601[2] = 0;
   out_3343153033729906601[3] = 0;
   out_3343153033729906601[4] = 1;
   out_3343153033729906601[5] = 0;
   out_3343153033729906601[6] = 0;
   out_3343153033729906601[7] = 0;
   out_3343153033729906601[8] = 0;
   out_3343153033729906601[9] = 0;
   out_3343153033729906601[10] = 0;
   out_3343153033729906601[11] = 0;
   out_3343153033729906601[12] = 0;
   out_3343153033729906601[13] = 0;
   out_3343153033729906601[14] = 1;
   out_3343153033729906601[15] = 0;
   out_3343153033729906601[16] = 0;
   out_3343153033729906601[17] = 0;
}
void h_30(double *state, double *unused, double *out_1020732847486163308) {
   out_1020732847486163308[0] = state[4];
}
void H_30(double *state, double *unused, double *out_8034135591242654794) {
   out_8034135591242654794[0] = 0;
   out_8034135591242654794[1] = 0;
   out_8034135591242654794[2] = 0;
   out_8034135591242654794[3] = 0;
   out_8034135591242654794[4] = 1;
   out_8034135591242654794[5] = 0;
   out_8034135591242654794[6] = 0;
   out_8034135591242654794[7] = 0;
   out_8034135591242654794[8] = 0;
}
void h_26(double *state, double *unused, double *out_5378308669927685838) {
   out_5378308669927685838[0] = state[7];
}
void H_26(double *state, double *unused, double *out_8820328602496206768) {
   out_8820328602496206768[0] = 0;
   out_8820328602496206768[1] = 0;
   out_8820328602496206768[2] = 0;
   out_8820328602496206768[3] = 0;
   out_8820328602496206768[4] = 0;
   out_8820328602496206768[5] = 0;
   out_8820328602496206768[6] = 0;
   out_8820328602496206768[7] = 1;
   out_8820328602496206768[8] = 0;
}
void h_27(double *state, double *unused, double *out_6862028093831179062) {
   out_6862028093831179062[0] = state[3];
}
void H_27(double *state, double *unused, double *out_8189014411282953605) {
   out_8189014411282953605[0] = 0;
   out_8189014411282953605[1] = 0;
   out_8189014411282953605[2] = 0;
   out_8189014411282953605[3] = 1;
   out_8189014411282953605[4] = 0;
   out_8189014411282953605[5] = 0;
   out_8189014411282953605[6] = 0;
   out_8189014411282953605[7] = 0;
   out_8189014411282953605[8] = 0;
}
void h_29(double *state, double *unused, double *out_6586834031546673173) {
   out_6586834031546673173[0] = state[1];
}
void H_29(double *state, double *unused, double *out_8544366935557046978) {
   out_8544366935557046978[0] = 0;
   out_8544366935557046978[1] = 1;
   out_8544366935557046978[2] = 0;
   out_8544366935557046978[3] = 0;
   out_8544366935557046978[4] = 0;
   out_8544366935557046978[5] = 0;
   out_8544366935557046978[6] = 0;
   out_8544366935557046978[7] = 0;
   out_8544366935557046978[8] = 0;
}
void h_28(double *state, double *unused, double *out_4154118545582491894) {
   out_4154118545582491894[0] = state[0];
}
void H_28(double *state, double *unused, double *out_3461967918487516404) {
   out_3461967918487516404[0] = 1;
   out_3461967918487516404[1] = 0;
   out_3461967918487516404[2] = 0;
   out_3461967918487516404[3] = 0;
   out_3461967918487516404[4] = 0;
   out_3461967918487516404[5] = 0;
   out_3461967918487516404[6] = 0;
   out_3461967918487516404[7] = 0;
   out_3461967918487516404[8] = 0;
}
void h_31(double *state, double *unused, double *out_3367040680228284715) {
   out_3367040680228284715[0] = state[8];
}
void H_31(double *state, double *unused, double *out_8194120500262855292) {
   out_8194120500262855292[0] = 0;
   out_8194120500262855292[1] = 0;
   out_8194120500262855292[2] = 0;
   out_8194120500262855292[3] = 0;
   out_8194120500262855292[4] = 0;
   out_8194120500262855292[5] = 0;
   out_8194120500262855292[6] = 0;
   out_8194120500262855292[7] = 0;
   out_8194120500262855292[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_9040438044467525451) {
  err_fun(nom_x, delta_x, out_9040438044467525451);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4993992133036589791) {
  inv_err_fun(nom_x, true_x, out_4993992133036589791);
}
void car_H_mod_fun(double *state, double *out_6834033074367770833) {
  H_mod_fun(state, out_6834033074367770833);
}
void car_f_fun(double *state, double dt, double *out_1339079899933997220) {
  f_fun(state,  dt, out_1339079899933997220);
}
void car_F_fun(double *state, double dt, double *out_5381390802987613908) {
  F_fun(state,  dt, out_5381390802987613908);
}
void car_h_25(double *state, double *unused, double *out_173822641236496774) {
  h_25(state, unused, out_173822641236496774);
}
void car_H_25(double *state, double *unused, double *out_5884912152339288624) {
  H_25(state, unused, out_5884912152339288624);
}
void car_h_24(double *state, double *unused, double *out_5777691559836199803) {
  h_24(state, unused, out_5777691559836199803);
}
void car_H_24(double *state, double *unused, double *out_3343153033729906601) {
  H_24(state, unused, out_3343153033729906601);
}
void car_h_30(double *state, double *unused, double *out_1020732847486163308) {
  h_30(state, unused, out_1020732847486163308);
}
void car_H_30(double *state, double *unused, double *out_8034135591242654794) {
  H_30(state, unused, out_8034135591242654794);
}
void car_h_26(double *state, double *unused, double *out_5378308669927685838) {
  h_26(state, unused, out_5378308669927685838);
}
void car_H_26(double *state, double *unused, double *out_8820328602496206768) {
  H_26(state, unused, out_8820328602496206768);
}
void car_h_27(double *state, double *unused, double *out_6862028093831179062) {
  h_27(state, unused, out_6862028093831179062);
}
void car_H_27(double *state, double *unused, double *out_8189014411282953605) {
  H_27(state, unused, out_8189014411282953605);
}
void car_h_29(double *state, double *unused, double *out_6586834031546673173) {
  h_29(state, unused, out_6586834031546673173);
}
void car_H_29(double *state, double *unused, double *out_8544366935557046978) {
  H_29(state, unused, out_8544366935557046978);
}
void car_h_28(double *state, double *unused, double *out_4154118545582491894) {
  h_28(state, unused, out_4154118545582491894);
}
void car_H_28(double *state, double *unused, double *out_3461967918487516404) {
  H_28(state, unused, out_3461967918487516404);
}
void car_h_31(double *state, double *unused, double *out_3367040680228284715) {
  h_31(state, unused, out_3367040680228284715);
}
void car_H_31(double *state, double *unused, double *out_8194120500262855292) {
  H_31(state, unused, out_8194120500262855292);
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
