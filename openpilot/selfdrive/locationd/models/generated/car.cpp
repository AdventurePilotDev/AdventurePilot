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
void err_fun(double *nom_x, double *delta_x, double *out_2197230473846784793) {
   out_2197230473846784793[0] = delta_x[0] + nom_x[0];
   out_2197230473846784793[1] = delta_x[1] + nom_x[1];
   out_2197230473846784793[2] = delta_x[2] + nom_x[2];
   out_2197230473846784793[3] = delta_x[3] + nom_x[3];
   out_2197230473846784793[4] = delta_x[4] + nom_x[4];
   out_2197230473846784793[5] = delta_x[5] + nom_x[5];
   out_2197230473846784793[6] = delta_x[6] + nom_x[6];
   out_2197230473846784793[7] = delta_x[7] + nom_x[7];
   out_2197230473846784793[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_347775141889206161) {
   out_347775141889206161[0] = -nom_x[0] + true_x[0];
   out_347775141889206161[1] = -nom_x[1] + true_x[1];
   out_347775141889206161[2] = -nom_x[2] + true_x[2];
   out_347775141889206161[3] = -nom_x[3] + true_x[3];
   out_347775141889206161[4] = -nom_x[4] + true_x[4];
   out_347775141889206161[5] = -nom_x[5] + true_x[5];
   out_347775141889206161[6] = -nom_x[6] + true_x[6];
   out_347775141889206161[7] = -nom_x[7] + true_x[7];
   out_347775141889206161[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_3973688940910729122) {
   out_3973688940910729122[0] = 1.0;
   out_3973688940910729122[1] = 0.0;
   out_3973688940910729122[2] = 0.0;
   out_3973688940910729122[3] = 0.0;
   out_3973688940910729122[4] = 0.0;
   out_3973688940910729122[5] = 0.0;
   out_3973688940910729122[6] = 0.0;
   out_3973688940910729122[7] = 0.0;
   out_3973688940910729122[8] = 0.0;
   out_3973688940910729122[9] = 0.0;
   out_3973688940910729122[10] = 1.0;
   out_3973688940910729122[11] = 0.0;
   out_3973688940910729122[12] = 0.0;
   out_3973688940910729122[13] = 0.0;
   out_3973688940910729122[14] = 0.0;
   out_3973688940910729122[15] = 0.0;
   out_3973688940910729122[16] = 0.0;
   out_3973688940910729122[17] = 0.0;
   out_3973688940910729122[18] = 0.0;
   out_3973688940910729122[19] = 0.0;
   out_3973688940910729122[20] = 1.0;
   out_3973688940910729122[21] = 0.0;
   out_3973688940910729122[22] = 0.0;
   out_3973688940910729122[23] = 0.0;
   out_3973688940910729122[24] = 0.0;
   out_3973688940910729122[25] = 0.0;
   out_3973688940910729122[26] = 0.0;
   out_3973688940910729122[27] = 0.0;
   out_3973688940910729122[28] = 0.0;
   out_3973688940910729122[29] = 0.0;
   out_3973688940910729122[30] = 1.0;
   out_3973688940910729122[31] = 0.0;
   out_3973688940910729122[32] = 0.0;
   out_3973688940910729122[33] = 0.0;
   out_3973688940910729122[34] = 0.0;
   out_3973688940910729122[35] = 0.0;
   out_3973688940910729122[36] = 0.0;
   out_3973688940910729122[37] = 0.0;
   out_3973688940910729122[38] = 0.0;
   out_3973688940910729122[39] = 0.0;
   out_3973688940910729122[40] = 1.0;
   out_3973688940910729122[41] = 0.0;
   out_3973688940910729122[42] = 0.0;
   out_3973688940910729122[43] = 0.0;
   out_3973688940910729122[44] = 0.0;
   out_3973688940910729122[45] = 0.0;
   out_3973688940910729122[46] = 0.0;
   out_3973688940910729122[47] = 0.0;
   out_3973688940910729122[48] = 0.0;
   out_3973688940910729122[49] = 0.0;
   out_3973688940910729122[50] = 1.0;
   out_3973688940910729122[51] = 0.0;
   out_3973688940910729122[52] = 0.0;
   out_3973688940910729122[53] = 0.0;
   out_3973688940910729122[54] = 0.0;
   out_3973688940910729122[55] = 0.0;
   out_3973688940910729122[56] = 0.0;
   out_3973688940910729122[57] = 0.0;
   out_3973688940910729122[58] = 0.0;
   out_3973688940910729122[59] = 0.0;
   out_3973688940910729122[60] = 1.0;
   out_3973688940910729122[61] = 0.0;
   out_3973688940910729122[62] = 0.0;
   out_3973688940910729122[63] = 0.0;
   out_3973688940910729122[64] = 0.0;
   out_3973688940910729122[65] = 0.0;
   out_3973688940910729122[66] = 0.0;
   out_3973688940910729122[67] = 0.0;
   out_3973688940910729122[68] = 0.0;
   out_3973688940910729122[69] = 0.0;
   out_3973688940910729122[70] = 1.0;
   out_3973688940910729122[71] = 0.0;
   out_3973688940910729122[72] = 0.0;
   out_3973688940910729122[73] = 0.0;
   out_3973688940910729122[74] = 0.0;
   out_3973688940910729122[75] = 0.0;
   out_3973688940910729122[76] = 0.0;
   out_3973688940910729122[77] = 0.0;
   out_3973688940910729122[78] = 0.0;
   out_3973688940910729122[79] = 0.0;
   out_3973688940910729122[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_2579330907005017584) {
   out_2579330907005017584[0] = state[0];
   out_2579330907005017584[1] = state[1];
   out_2579330907005017584[2] = state[2];
   out_2579330907005017584[3] = state[3];
   out_2579330907005017584[4] = state[4];
   out_2579330907005017584[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_2579330907005017584[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_2579330907005017584[7] = state[7];
   out_2579330907005017584[8] = state[8];
}
void F_fun(double *state, double dt, double *out_3719574390354124002) {
   out_3719574390354124002[0] = 1;
   out_3719574390354124002[1] = 0;
   out_3719574390354124002[2] = 0;
   out_3719574390354124002[3] = 0;
   out_3719574390354124002[4] = 0;
   out_3719574390354124002[5] = 0;
   out_3719574390354124002[6] = 0;
   out_3719574390354124002[7] = 0;
   out_3719574390354124002[8] = 0;
   out_3719574390354124002[9] = 0;
   out_3719574390354124002[10] = 1;
   out_3719574390354124002[11] = 0;
   out_3719574390354124002[12] = 0;
   out_3719574390354124002[13] = 0;
   out_3719574390354124002[14] = 0;
   out_3719574390354124002[15] = 0;
   out_3719574390354124002[16] = 0;
   out_3719574390354124002[17] = 0;
   out_3719574390354124002[18] = 0;
   out_3719574390354124002[19] = 0;
   out_3719574390354124002[20] = 1;
   out_3719574390354124002[21] = 0;
   out_3719574390354124002[22] = 0;
   out_3719574390354124002[23] = 0;
   out_3719574390354124002[24] = 0;
   out_3719574390354124002[25] = 0;
   out_3719574390354124002[26] = 0;
   out_3719574390354124002[27] = 0;
   out_3719574390354124002[28] = 0;
   out_3719574390354124002[29] = 0;
   out_3719574390354124002[30] = 1;
   out_3719574390354124002[31] = 0;
   out_3719574390354124002[32] = 0;
   out_3719574390354124002[33] = 0;
   out_3719574390354124002[34] = 0;
   out_3719574390354124002[35] = 0;
   out_3719574390354124002[36] = 0;
   out_3719574390354124002[37] = 0;
   out_3719574390354124002[38] = 0;
   out_3719574390354124002[39] = 0;
   out_3719574390354124002[40] = 1;
   out_3719574390354124002[41] = 0;
   out_3719574390354124002[42] = 0;
   out_3719574390354124002[43] = 0;
   out_3719574390354124002[44] = 0;
   out_3719574390354124002[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_3719574390354124002[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_3719574390354124002[47] = -dt*stiffness_front*state[0]/state[1];
   out_3719574390354124002[48] = -dt*stiffness_front*state[0]/state[1];
   out_3719574390354124002[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_3719574390354124002[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_3719574390354124002[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_3719574390354124002[52] = dt*stiffness_front*state[0]/state[1];
   out_3719574390354124002[53] = -9.8100000000000005*dt;
   out_3719574390354124002[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_3719574390354124002[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_3719574390354124002[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3719574390354124002[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3719574390354124002[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_3719574390354124002[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_3719574390354124002[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_3719574390354124002[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3719574390354124002[62] = 0;
   out_3719574390354124002[63] = 0;
   out_3719574390354124002[64] = 0;
   out_3719574390354124002[65] = 0;
   out_3719574390354124002[66] = 0;
   out_3719574390354124002[67] = 0;
   out_3719574390354124002[68] = 0;
   out_3719574390354124002[69] = 0;
   out_3719574390354124002[70] = 1;
   out_3719574390354124002[71] = 0;
   out_3719574390354124002[72] = 0;
   out_3719574390354124002[73] = 0;
   out_3719574390354124002[74] = 0;
   out_3719574390354124002[75] = 0;
   out_3719574390354124002[76] = 0;
   out_3719574390354124002[77] = 0;
   out_3719574390354124002[78] = 0;
   out_3719574390354124002[79] = 0;
   out_3719574390354124002[80] = 1;
}
void h_25(double *state, double *unused, double *out_4594095450432081360) {
   out_4594095450432081360[0] = state[6];
}
void H_25(double *state, double *unused, double *out_7496669590900220799) {
   out_7496669590900220799[0] = 0;
   out_7496669590900220799[1] = 0;
   out_7496669590900220799[2] = 0;
   out_7496669590900220799[3] = 0;
   out_7496669590900220799[4] = 0;
   out_7496669590900220799[5] = 0;
   out_7496669590900220799[6] = 1;
   out_7496669590900220799[7] = 0;
   out_7496669590900220799[8] = 0;
}
void h_24(double *state, double *unused, double *out_3995986378216651145) {
   out_3995986378216651145[0] = state[4];
   out_3995986378216651145[1] = state[5];
}
void H_24(double *state, double *unused, double *out_5138688851786553852) {
   out_5138688851786553852[0] = 0;
   out_5138688851786553852[1] = 0;
   out_5138688851786553852[2] = 0;
   out_5138688851786553852[3] = 0;
   out_5138688851786553852[4] = 1;
   out_5138688851786553852[5] = 0;
   out_5138688851786553852[6] = 0;
   out_5138688851786553852[7] = 0;
   out_5138688851786553852[8] = 0;
   out_5138688851786553852[9] = 0;
   out_5138688851786553852[10] = 0;
   out_5138688851786553852[11] = 0;
   out_5138688851786553852[12] = 0;
   out_5138688851786553852[13] = 0;
   out_5138688851786553852[14] = 1;
   out_5138688851786553852[15] = 0;
   out_5138688851786553852[16] = 0;
   out_5138688851786553852[17] = 0;
}
void h_30(double *state, double *unused, double *out_732411974003579708) {
   out_732411974003579708[0] = state[4];
}
void H_30(double *state, double *unused, double *out_4033384141317714062) {
   out_4033384141317714062[0] = 0;
   out_4033384141317714062[1] = 0;
   out_4033384141317714062[2] = 0;
   out_4033384141317714062[3] = 0;
   out_4033384141317714062[4] = 1;
   out_4033384141317714062[5] = 0;
   out_4033384141317714062[6] = 0;
   out_4033384141317714062[7] = 0;
   out_4033384141317714062[8] = 0;
}
void h_26(double *state, double *unused, double *out_8996495179837279582) {
   out_8996495179837279582[0] = state[7];
}
void H_26(double *state, double *unused, double *out_3755166272026164575) {
   out_3755166272026164575[0] = 0;
   out_3755166272026164575[1] = 0;
   out_3755166272026164575[2] = 0;
   out_3755166272026164575[3] = 0;
   out_3755166272026164575[4] = 0;
   out_3755166272026164575[5] = 0;
   out_3755166272026164575[6] = 0;
   out_3755166272026164575[7] = 1;
   out_3755166272026164575[8] = 0;
}
void h_27(double *state, double *unused, double *out_3994067231372760048) {
   out_3994067231372760048[0] = state[3];
}
void H_27(double *state, double *unused, double *out_6208147453118138973) {
   out_6208147453118138973[0] = 0;
   out_6208147453118138973[1] = 0;
   out_6208147453118138973[2] = 0;
   out_6208147453118138973[3] = 1;
   out_6208147453118138973[4] = 0;
   out_6208147453118138973[5] = 0;
   out_6208147453118138973[6] = 0;
   out_6208147453118138973[7] = 0;
   out_6208147453118138973[8] = 0;
}
void h_29(double *state, double *unused, double *out_4269261293657265937) {
   out_4269261293657265937[0] = state[1];
}
void H_29(double *state, double *unused, double *out_3523152797003321878) {
   out_3523152797003321878[0] = 0;
   out_3523152797003321878[1] = 1;
   out_3523152797003321878[2] = 0;
   out_3523152797003321878[3] = 0;
   out_3523152797003321878[4] = 0;
   out_3523152797003321878[5] = 0;
   out_3523152797003321878[6] = 0;
   out_3523152797003321878[7] = 0;
   out_3523152797003321878[8] = 0;
}
void h_28(double *state, double *unused, double *out_8574391354778076480) {
   out_8574391354778076480[0] = state[0];
}
void H_28(double *state, double *unused, double *out_8605551814072852452) {
   out_8605551814072852452[0] = 1;
   out_8605551814072852452[1] = 0;
   out_8605551814072852452[2] = 0;
   out_8605551814072852452[3] = 0;
   out_8605551814072852452[4] = 0;
   out_8605551814072852452[5] = 0;
   out_8605551814072852452[6] = 0;
   out_8605551814072852452[7] = 0;
   out_8605551814072852452[8] = 0;
}
void h_31(double *state, double *unused, double *out_4645055564542107947) {
   out_4645055564542107947[0] = state[8];
}
void H_31(double *state, double *unused, double *out_7527315552777181227) {
   out_7527315552777181227[0] = 0;
   out_7527315552777181227[1] = 0;
   out_7527315552777181227[2] = 0;
   out_7527315552777181227[3] = 0;
   out_7527315552777181227[4] = 0;
   out_7527315552777181227[5] = 0;
   out_7527315552777181227[6] = 0;
   out_7527315552777181227[7] = 0;
   out_7527315552777181227[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_2197230473846784793) {
  err_fun(nom_x, delta_x, out_2197230473846784793);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_347775141889206161) {
  inv_err_fun(nom_x, true_x, out_347775141889206161);
}
void car_H_mod_fun(double *state, double *out_3973688940910729122) {
  H_mod_fun(state, out_3973688940910729122);
}
void car_f_fun(double *state, double dt, double *out_2579330907005017584) {
  f_fun(state,  dt, out_2579330907005017584);
}
void car_F_fun(double *state, double dt, double *out_3719574390354124002) {
  F_fun(state,  dt, out_3719574390354124002);
}
void car_h_25(double *state, double *unused, double *out_4594095450432081360) {
  h_25(state, unused, out_4594095450432081360);
}
void car_H_25(double *state, double *unused, double *out_7496669590900220799) {
  H_25(state, unused, out_7496669590900220799);
}
void car_h_24(double *state, double *unused, double *out_3995986378216651145) {
  h_24(state, unused, out_3995986378216651145);
}
void car_H_24(double *state, double *unused, double *out_5138688851786553852) {
  H_24(state, unused, out_5138688851786553852);
}
void car_h_30(double *state, double *unused, double *out_732411974003579708) {
  h_30(state, unused, out_732411974003579708);
}
void car_H_30(double *state, double *unused, double *out_4033384141317714062) {
  H_30(state, unused, out_4033384141317714062);
}
void car_h_26(double *state, double *unused, double *out_8996495179837279582) {
  h_26(state, unused, out_8996495179837279582);
}
void car_H_26(double *state, double *unused, double *out_3755166272026164575) {
  H_26(state, unused, out_3755166272026164575);
}
void car_h_27(double *state, double *unused, double *out_3994067231372760048) {
  h_27(state, unused, out_3994067231372760048);
}
void car_H_27(double *state, double *unused, double *out_6208147453118138973) {
  H_27(state, unused, out_6208147453118138973);
}
void car_h_29(double *state, double *unused, double *out_4269261293657265937) {
  h_29(state, unused, out_4269261293657265937);
}
void car_H_29(double *state, double *unused, double *out_3523152797003321878) {
  H_29(state, unused, out_3523152797003321878);
}
void car_h_28(double *state, double *unused, double *out_8574391354778076480) {
  h_28(state, unused, out_8574391354778076480);
}
void car_H_28(double *state, double *unused, double *out_8605551814072852452) {
  H_28(state, unused, out_8605551814072852452);
}
void car_h_31(double *state, double *unused, double *out_4645055564542107947) {
  h_31(state, unused, out_4645055564542107947);
}
void car_H_31(double *state, double *unused, double *out_7527315552777181227) {
  H_31(state, unused, out_7527315552777181227);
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
