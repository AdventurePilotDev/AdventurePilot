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
void err_fun(double *nom_x, double *delta_x, double *out_5393650821986956166) {
   out_5393650821986956166[0] = delta_x[0] + nom_x[0];
   out_5393650821986956166[1] = delta_x[1] + nom_x[1];
   out_5393650821986956166[2] = delta_x[2] + nom_x[2];
   out_5393650821986956166[3] = delta_x[3] + nom_x[3];
   out_5393650821986956166[4] = delta_x[4] + nom_x[4];
   out_5393650821986956166[5] = delta_x[5] + nom_x[5];
   out_5393650821986956166[6] = delta_x[6] + nom_x[6];
   out_5393650821986956166[7] = delta_x[7] + nom_x[7];
   out_5393650821986956166[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5325991830510519606) {
   out_5325991830510519606[0] = -nom_x[0] + true_x[0];
   out_5325991830510519606[1] = -nom_x[1] + true_x[1];
   out_5325991830510519606[2] = -nom_x[2] + true_x[2];
   out_5325991830510519606[3] = -nom_x[3] + true_x[3];
   out_5325991830510519606[4] = -nom_x[4] + true_x[4];
   out_5325991830510519606[5] = -nom_x[5] + true_x[5];
   out_5325991830510519606[6] = -nom_x[6] + true_x[6];
   out_5325991830510519606[7] = -nom_x[7] + true_x[7];
   out_5325991830510519606[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_3506178930691006639) {
   out_3506178930691006639[0] = 1.0;
   out_3506178930691006639[1] = 0.0;
   out_3506178930691006639[2] = 0.0;
   out_3506178930691006639[3] = 0.0;
   out_3506178930691006639[4] = 0.0;
   out_3506178930691006639[5] = 0.0;
   out_3506178930691006639[6] = 0.0;
   out_3506178930691006639[7] = 0.0;
   out_3506178930691006639[8] = 0.0;
   out_3506178930691006639[9] = 0.0;
   out_3506178930691006639[10] = 1.0;
   out_3506178930691006639[11] = 0.0;
   out_3506178930691006639[12] = 0.0;
   out_3506178930691006639[13] = 0.0;
   out_3506178930691006639[14] = 0.0;
   out_3506178930691006639[15] = 0.0;
   out_3506178930691006639[16] = 0.0;
   out_3506178930691006639[17] = 0.0;
   out_3506178930691006639[18] = 0.0;
   out_3506178930691006639[19] = 0.0;
   out_3506178930691006639[20] = 1.0;
   out_3506178930691006639[21] = 0.0;
   out_3506178930691006639[22] = 0.0;
   out_3506178930691006639[23] = 0.0;
   out_3506178930691006639[24] = 0.0;
   out_3506178930691006639[25] = 0.0;
   out_3506178930691006639[26] = 0.0;
   out_3506178930691006639[27] = 0.0;
   out_3506178930691006639[28] = 0.0;
   out_3506178930691006639[29] = 0.0;
   out_3506178930691006639[30] = 1.0;
   out_3506178930691006639[31] = 0.0;
   out_3506178930691006639[32] = 0.0;
   out_3506178930691006639[33] = 0.0;
   out_3506178930691006639[34] = 0.0;
   out_3506178930691006639[35] = 0.0;
   out_3506178930691006639[36] = 0.0;
   out_3506178930691006639[37] = 0.0;
   out_3506178930691006639[38] = 0.0;
   out_3506178930691006639[39] = 0.0;
   out_3506178930691006639[40] = 1.0;
   out_3506178930691006639[41] = 0.0;
   out_3506178930691006639[42] = 0.0;
   out_3506178930691006639[43] = 0.0;
   out_3506178930691006639[44] = 0.0;
   out_3506178930691006639[45] = 0.0;
   out_3506178930691006639[46] = 0.0;
   out_3506178930691006639[47] = 0.0;
   out_3506178930691006639[48] = 0.0;
   out_3506178930691006639[49] = 0.0;
   out_3506178930691006639[50] = 1.0;
   out_3506178930691006639[51] = 0.0;
   out_3506178930691006639[52] = 0.0;
   out_3506178930691006639[53] = 0.0;
   out_3506178930691006639[54] = 0.0;
   out_3506178930691006639[55] = 0.0;
   out_3506178930691006639[56] = 0.0;
   out_3506178930691006639[57] = 0.0;
   out_3506178930691006639[58] = 0.0;
   out_3506178930691006639[59] = 0.0;
   out_3506178930691006639[60] = 1.0;
   out_3506178930691006639[61] = 0.0;
   out_3506178930691006639[62] = 0.0;
   out_3506178930691006639[63] = 0.0;
   out_3506178930691006639[64] = 0.0;
   out_3506178930691006639[65] = 0.0;
   out_3506178930691006639[66] = 0.0;
   out_3506178930691006639[67] = 0.0;
   out_3506178930691006639[68] = 0.0;
   out_3506178930691006639[69] = 0.0;
   out_3506178930691006639[70] = 1.0;
   out_3506178930691006639[71] = 0.0;
   out_3506178930691006639[72] = 0.0;
   out_3506178930691006639[73] = 0.0;
   out_3506178930691006639[74] = 0.0;
   out_3506178930691006639[75] = 0.0;
   out_3506178930691006639[76] = 0.0;
   out_3506178930691006639[77] = 0.0;
   out_3506178930691006639[78] = 0.0;
   out_3506178930691006639[79] = 0.0;
   out_3506178930691006639[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_6450102111097075737) {
   out_6450102111097075737[0] = state[0];
   out_6450102111097075737[1] = state[1];
   out_6450102111097075737[2] = state[2];
   out_6450102111097075737[3] = state[3];
   out_6450102111097075737[4] = state[4];
   out_6450102111097075737[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_6450102111097075737[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_6450102111097075737[7] = state[7];
   out_6450102111097075737[8] = state[8];
}
void F_fun(double *state, double dt, double *out_4370076939728564587) {
   out_4370076939728564587[0] = 1;
   out_4370076939728564587[1] = 0;
   out_4370076939728564587[2] = 0;
   out_4370076939728564587[3] = 0;
   out_4370076939728564587[4] = 0;
   out_4370076939728564587[5] = 0;
   out_4370076939728564587[6] = 0;
   out_4370076939728564587[7] = 0;
   out_4370076939728564587[8] = 0;
   out_4370076939728564587[9] = 0;
   out_4370076939728564587[10] = 1;
   out_4370076939728564587[11] = 0;
   out_4370076939728564587[12] = 0;
   out_4370076939728564587[13] = 0;
   out_4370076939728564587[14] = 0;
   out_4370076939728564587[15] = 0;
   out_4370076939728564587[16] = 0;
   out_4370076939728564587[17] = 0;
   out_4370076939728564587[18] = 0;
   out_4370076939728564587[19] = 0;
   out_4370076939728564587[20] = 1;
   out_4370076939728564587[21] = 0;
   out_4370076939728564587[22] = 0;
   out_4370076939728564587[23] = 0;
   out_4370076939728564587[24] = 0;
   out_4370076939728564587[25] = 0;
   out_4370076939728564587[26] = 0;
   out_4370076939728564587[27] = 0;
   out_4370076939728564587[28] = 0;
   out_4370076939728564587[29] = 0;
   out_4370076939728564587[30] = 1;
   out_4370076939728564587[31] = 0;
   out_4370076939728564587[32] = 0;
   out_4370076939728564587[33] = 0;
   out_4370076939728564587[34] = 0;
   out_4370076939728564587[35] = 0;
   out_4370076939728564587[36] = 0;
   out_4370076939728564587[37] = 0;
   out_4370076939728564587[38] = 0;
   out_4370076939728564587[39] = 0;
   out_4370076939728564587[40] = 1;
   out_4370076939728564587[41] = 0;
   out_4370076939728564587[42] = 0;
   out_4370076939728564587[43] = 0;
   out_4370076939728564587[44] = 0;
   out_4370076939728564587[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_4370076939728564587[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_4370076939728564587[47] = -dt*stiffness_front*state[0]/state[1];
   out_4370076939728564587[48] = -dt*stiffness_front*state[0]/state[1];
   out_4370076939728564587[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_4370076939728564587[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_4370076939728564587[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_4370076939728564587[52] = dt*stiffness_front*state[0]/state[1];
   out_4370076939728564587[53] = -9.8100000000000005*dt;
   out_4370076939728564587[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_4370076939728564587[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_4370076939728564587[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4370076939728564587[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4370076939728564587[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_4370076939728564587[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_4370076939728564587[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_4370076939728564587[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4370076939728564587[62] = 0;
   out_4370076939728564587[63] = 0;
   out_4370076939728564587[64] = 0;
   out_4370076939728564587[65] = 0;
   out_4370076939728564587[66] = 0;
   out_4370076939728564587[67] = 0;
   out_4370076939728564587[68] = 0;
   out_4370076939728564587[69] = 0;
   out_4370076939728564587[70] = 1;
   out_4370076939728564587[71] = 0;
   out_4370076939728564587[72] = 0;
   out_4370076939728564587[73] = 0;
   out_4370076939728564587[74] = 0;
   out_4370076939728564587[75] = 0;
   out_4370076939728564587[76] = 0;
   out_4370076939728564587[77] = 0;
   out_4370076939728564587[78] = 0;
   out_4370076939728564587[79] = 0;
   out_4370076939728564587[80] = 1;
}
void h_25(double *state, double *unused, double *out_5268217430951758670) {
   out_5268217430951758670[0] = state[6];
}
void H_25(double *state, double *unused, double *out_7458189946533466956) {
   out_7458189946533466956[0] = 0;
   out_7458189946533466956[1] = 0;
   out_7458189946533466956[2] = 0;
   out_7458189946533466956[3] = 0;
   out_7458189946533466956[4] = 0;
   out_7458189946533466956[5] = 0;
   out_7458189946533466956[6] = 1;
   out_7458189946533466956[7] = 0;
   out_7458189946533466956[8] = 0;
}
void h_24(double *state, double *unused, double *out_6906280353453016522) {
   out_6906280353453016522[0] = state[4];
   out_6906280353453016522[1] = state[5];
}
void H_24(double *state, double *unused, double *out_8815904528170585094) {
   out_8815904528170585094[0] = 0;
   out_8815904528170585094[1] = 0;
   out_8815904528170585094[2] = 0;
   out_8815904528170585094[3] = 0;
   out_8815904528170585094[4] = 1;
   out_8815904528170585094[5] = 0;
   out_8815904528170585094[6] = 0;
   out_8815904528170585094[7] = 0;
   out_8815904528170585094[8] = 0;
   out_8815904528170585094[9] = 0;
   out_8815904528170585094[10] = 0;
   out_8815904528170585094[11] = 0;
   out_8815904528170585094[12] = 0;
   out_8815904528170585094[13] = 0;
   out_8815904528170585094[14] = 1;
   out_8815904528170585094[15] = 0;
   out_8815904528170585094[16] = 0;
   out_8815904528170585094[17] = 0;
}
void h_30(double *state, double *unused, double *out_3254111823222401705) {
   out_3254111823222401705[0] = state[4];
}
void H_30(double *state, double *unused, double *out_4939856988026218329) {
   out_4939856988026218329[0] = 0;
   out_4939856988026218329[1] = 0;
   out_4939856988026218329[2] = 0;
   out_4939856988026218329[3] = 0;
   out_4939856988026218329[4] = 1;
   out_4939856988026218329[5] = 0;
   out_4939856988026218329[6] = 0;
   out_4939856988026218329[7] = 0;
   out_4939856988026218329[8] = 0;
}
void h_26(double *state, double *unused, double *out_1406018148746596365) {
   out_1406018148746596365[0] = state[7];
}
void H_26(double *state, double *unused, double *out_4153663976772666355) {
   out_4153663976772666355[0] = 0;
   out_4153663976772666355[1] = 0;
   out_4153663976772666355[2] = 0;
   out_4153663976772666355[3] = 0;
   out_4153663976772666355[4] = 0;
   out_4153663976772666355[5] = 0;
   out_4153663976772666355[6] = 0;
   out_4153663976772666355[7] = 1;
   out_4153663976772666355[8] = 0;
}
void h_27(double *state, double *unused, double *out_374512440129198165) {
   out_374512440129198165[0] = state[3];
}
void H_27(double *state, double *unused, double *out_2716262916842275112) {
   out_2716262916842275112[0] = 0;
   out_2716262916842275112[1] = 0;
   out_2716262916842275112[2] = 0;
   out_2716262916842275112[3] = 1;
   out_2716262916842275112[4] = 0;
   out_2716262916842275112[5] = 0;
   out_2716262916842275112[6] = 0;
   out_2716262916842275112[7] = 0;
   out_2716262916842275112[8] = 0;
}
void h_29(double *state, double *unused, double *out_649706502413704054) {
   out_649706502413704054[0] = state[1];
}
void H_29(double *state, double *unused, double *out_4429625643711826145) {
   out_4429625643711826145[0] = 0;
   out_4429625643711826145[1] = 1;
   out_4429625643711826145[2] = 0;
   out_4429625643711826145[3] = 0;
   out_4429625643711826145[4] = 0;
   out_4429625643711826145[5] = 0;
   out_4429625643711826145[6] = 0;
   out_4429625643711826145[7] = 0;
   out_4429625643711826145[8] = 0;
}
void h_28(double *state, double *unused, double *out_6477031875862392555) {
   out_6477031875862392555[0] = state[0];
}
void H_28(double *state, double *unused, double *out_8934719412928194897) {
   out_8934719412928194897[0] = 1;
   out_8934719412928194897[1] = 0;
   out_8934719412928194897[2] = 0;
   out_8934719412928194897[3] = 0;
   out_8934719412928194897[4] = 0;
   out_8934719412928194897[5] = 0;
   out_8934719412928194897[6] = 0;
   out_8934719412928194897[7] = 0;
   out_8934719412928194897[8] = 0;
}
void h_31(double *state, double *unused, double *out_8264610355785669830) {
   out_8264610355785669830[0] = state[8];
}
void H_31(double *state, double *unused, double *out_6620842706068676960) {
   out_6620842706068676960[0] = 0;
   out_6620842706068676960[1] = 0;
   out_6620842706068676960[2] = 0;
   out_6620842706068676960[3] = 0;
   out_6620842706068676960[4] = 0;
   out_6620842706068676960[5] = 0;
   out_6620842706068676960[6] = 0;
   out_6620842706068676960[7] = 0;
   out_6620842706068676960[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_5393650821986956166) {
  err_fun(nom_x, delta_x, out_5393650821986956166);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5325991830510519606) {
  inv_err_fun(nom_x, true_x, out_5325991830510519606);
}
void car_H_mod_fun(double *state, double *out_3506178930691006639) {
  H_mod_fun(state, out_3506178930691006639);
}
void car_f_fun(double *state, double dt, double *out_6450102111097075737) {
  f_fun(state,  dt, out_6450102111097075737);
}
void car_F_fun(double *state, double dt, double *out_4370076939728564587) {
  F_fun(state,  dt, out_4370076939728564587);
}
void car_h_25(double *state, double *unused, double *out_5268217430951758670) {
  h_25(state, unused, out_5268217430951758670);
}
void car_H_25(double *state, double *unused, double *out_7458189946533466956) {
  H_25(state, unused, out_7458189946533466956);
}
void car_h_24(double *state, double *unused, double *out_6906280353453016522) {
  h_24(state, unused, out_6906280353453016522);
}
void car_H_24(double *state, double *unused, double *out_8815904528170585094) {
  H_24(state, unused, out_8815904528170585094);
}
void car_h_30(double *state, double *unused, double *out_3254111823222401705) {
  h_30(state, unused, out_3254111823222401705);
}
void car_H_30(double *state, double *unused, double *out_4939856988026218329) {
  H_30(state, unused, out_4939856988026218329);
}
void car_h_26(double *state, double *unused, double *out_1406018148746596365) {
  h_26(state, unused, out_1406018148746596365);
}
void car_H_26(double *state, double *unused, double *out_4153663976772666355) {
  H_26(state, unused, out_4153663976772666355);
}
void car_h_27(double *state, double *unused, double *out_374512440129198165) {
  h_27(state, unused, out_374512440129198165);
}
void car_H_27(double *state, double *unused, double *out_2716262916842275112) {
  H_27(state, unused, out_2716262916842275112);
}
void car_h_29(double *state, double *unused, double *out_649706502413704054) {
  h_29(state, unused, out_649706502413704054);
}
void car_H_29(double *state, double *unused, double *out_4429625643711826145) {
  H_29(state, unused, out_4429625643711826145);
}
void car_h_28(double *state, double *unused, double *out_6477031875862392555) {
  h_28(state, unused, out_6477031875862392555);
}
void car_H_28(double *state, double *unused, double *out_8934719412928194897) {
  H_28(state, unused, out_8934719412928194897);
}
void car_h_31(double *state, double *unused, double *out_8264610355785669830) {
  h_31(state, unused, out_8264610355785669830);
}
void car_H_31(double *state, double *unused, double *out_6620842706068676960) {
  H_31(state, unused, out_6620842706068676960);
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
