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
void err_fun(double *nom_x, double *delta_x, double *out_5812428135636467598) {
   out_5812428135636467598[0] = delta_x[0] + nom_x[0];
   out_5812428135636467598[1] = delta_x[1] + nom_x[1];
   out_5812428135636467598[2] = delta_x[2] + nom_x[2];
   out_5812428135636467598[3] = delta_x[3] + nom_x[3];
   out_5812428135636467598[4] = delta_x[4] + nom_x[4];
   out_5812428135636467598[5] = delta_x[5] + nom_x[5];
   out_5812428135636467598[6] = delta_x[6] + nom_x[6];
   out_5812428135636467598[7] = delta_x[7] + nom_x[7];
   out_5812428135636467598[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6066668151243697326) {
   out_6066668151243697326[0] = -nom_x[0] + true_x[0];
   out_6066668151243697326[1] = -nom_x[1] + true_x[1];
   out_6066668151243697326[2] = -nom_x[2] + true_x[2];
   out_6066668151243697326[3] = -nom_x[3] + true_x[3];
   out_6066668151243697326[4] = -nom_x[4] + true_x[4];
   out_6066668151243697326[5] = -nom_x[5] + true_x[5];
   out_6066668151243697326[6] = -nom_x[6] + true_x[6];
   out_6066668151243697326[7] = -nom_x[7] + true_x[7];
   out_6066668151243697326[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_713961861382857565) {
   out_713961861382857565[0] = 1.0;
   out_713961861382857565[1] = 0.0;
   out_713961861382857565[2] = 0.0;
   out_713961861382857565[3] = 0.0;
   out_713961861382857565[4] = 0.0;
   out_713961861382857565[5] = 0.0;
   out_713961861382857565[6] = 0.0;
   out_713961861382857565[7] = 0.0;
   out_713961861382857565[8] = 0.0;
   out_713961861382857565[9] = 0.0;
   out_713961861382857565[10] = 1.0;
   out_713961861382857565[11] = 0.0;
   out_713961861382857565[12] = 0.0;
   out_713961861382857565[13] = 0.0;
   out_713961861382857565[14] = 0.0;
   out_713961861382857565[15] = 0.0;
   out_713961861382857565[16] = 0.0;
   out_713961861382857565[17] = 0.0;
   out_713961861382857565[18] = 0.0;
   out_713961861382857565[19] = 0.0;
   out_713961861382857565[20] = 1.0;
   out_713961861382857565[21] = 0.0;
   out_713961861382857565[22] = 0.0;
   out_713961861382857565[23] = 0.0;
   out_713961861382857565[24] = 0.0;
   out_713961861382857565[25] = 0.0;
   out_713961861382857565[26] = 0.0;
   out_713961861382857565[27] = 0.0;
   out_713961861382857565[28] = 0.0;
   out_713961861382857565[29] = 0.0;
   out_713961861382857565[30] = 1.0;
   out_713961861382857565[31] = 0.0;
   out_713961861382857565[32] = 0.0;
   out_713961861382857565[33] = 0.0;
   out_713961861382857565[34] = 0.0;
   out_713961861382857565[35] = 0.0;
   out_713961861382857565[36] = 0.0;
   out_713961861382857565[37] = 0.0;
   out_713961861382857565[38] = 0.0;
   out_713961861382857565[39] = 0.0;
   out_713961861382857565[40] = 1.0;
   out_713961861382857565[41] = 0.0;
   out_713961861382857565[42] = 0.0;
   out_713961861382857565[43] = 0.0;
   out_713961861382857565[44] = 0.0;
   out_713961861382857565[45] = 0.0;
   out_713961861382857565[46] = 0.0;
   out_713961861382857565[47] = 0.0;
   out_713961861382857565[48] = 0.0;
   out_713961861382857565[49] = 0.0;
   out_713961861382857565[50] = 1.0;
   out_713961861382857565[51] = 0.0;
   out_713961861382857565[52] = 0.0;
   out_713961861382857565[53] = 0.0;
   out_713961861382857565[54] = 0.0;
   out_713961861382857565[55] = 0.0;
   out_713961861382857565[56] = 0.0;
   out_713961861382857565[57] = 0.0;
   out_713961861382857565[58] = 0.0;
   out_713961861382857565[59] = 0.0;
   out_713961861382857565[60] = 1.0;
   out_713961861382857565[61] = 0.0;
   out_713961861382857565[62] = 0.0;
   out_713961861382857565[63] = 0.0;
   out_713961861382857565[64] = 0.0;
   out_713961861382857565[65] = 0.0;
   out_713961861382857565[66] = 0.0;
   out_713961861382857565[67] = 0.0;
   out_713961861382857565[68] = 0.0;
   out_713961861382857565[69] = 0.0;
   out_713961861382857565[70] = 1.0;
   out_713961861382857565[71] = 0.0;
   out_713961861382857565[72] = 0.0;
   out_713961861382857565[73] = 0.0;
   out_713961861382857565[74] = 0.0;
   out_713961861382857565[75] = 0.0;
   out_713961861382857565[76] = 0.0;
   out_713961861382857565[77] = 0.0;
   out_713961861382857565[78] = 0.0;
   out_713961861382857565[79] = 0.0;
   out_713961861382857565[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_7291596054435832998) {
   out_7291596054435832998[0] = state[0];
   out_7291596054435832998[1] = state[1];
   out_7291596054435832998[2] = state[2];
   out_7291596054435832998[3] = state[3];
   out_7291596054435832998[4] = state[4];
   out_7291596054435832998[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_7291596054435832998[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_7291596054435832998[7] = state[7];
   out_7291596054435832998[8] = state[8];
}
void F_fun(double *state, double dt, double *out_7251796592964755572) {
   out_7251796592964755572[0] = 1;
   out_7251796592964755572[1] = 0;
   out_7251796592964755572[2] = 0;
   out_7251796592964755572[3] = 0;
   out_7251796592964755572[4] = 0;
   out_7251796592964755572[5] = 0;
   out_7251796592964755572[6] = 0;
   out_7251796592964755572[7] = 0;
   out_7251796592964755572[8] = 0;
   out_7251796592964755572[9] = 0;
   out_7251796592964755572[10] = 1;
   out_7251796592964755572[11] = 0;
   out_7251796592964755572[12] = 0;
   out_7251796592964755572[13] = 0;
   out_7251796592964755572[14] = 0;
   out_7251796592964755572[15] = 0;
   out_7251796592964755572[16] = 0;
   out_7251796592964755572[17] = 0;
   out_7251796592964755572[18] = 0;
   out_7251796592964755572[19] = 0;
   out_7251796592964755572[20] = 1;
   out_7251796592964755572[21] = 0;
   out_7251796592964755572[22] = 0;
   out_7251796592964755572[23] = 0;
   out_7251796592964755572[24] = 0;
   out_7251796592964755572[25] = 0;
   out_7251796592964755572[26] = 0;
   out_7251796592964755572[27] = 0;
   out_7251796592964755572[28] = 0;
   out_7251796592964755572[29] = 0;
   out_7251796592964755572[30] = 1;
   out_7251796592964755572[31] = 0;
   out_7251796592964755572[32] = 0;
   out_7251796592964755572[33] = 0;
   out_7251796592964755572[34] = 0;
   out_7251796592964755572[35] = 0;
   out_7251796592964755572[36] = 0;
   out_7251796592964755572[37] = 0;
   out_7251796592964755572[38] = 0;
   out_7251796592964755572[39] = 0;
   out_7251796592964755572[40] = 1;
   out_7251796592964755572[41] = 0;
   out_7251796592964755572[42] = 0;
   out_7251796592964755572[43] = 0;
   out_7251796592964755572[44] = 0;
   out_7251796592964755572[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_7251796592964755572[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_7251796592964755572[47] = -dt*stiffness_front*state[0]/state[1];
   out_7251796592964755572[48] = -dt*stiffness_front*state[0]/state[1];
   out_7251796592964755572[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_7251796592964755572[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_7251796592964755572[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_7251796592964755572[52] = dt*stiffness_front*state[0]/state[1];
   out_7251796592964755572[53] = -9.8100000000000005*dt;
   out_7251796592964755572[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_7251796592964755572[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_7251796592964755572[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7251796592964755572[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7251796592964755572[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_7251796592964755572[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_7251796592964755572[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_7251796592964755572[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7251796592964755572[62] = 0;
   out_7251796592964755572[63] = 0;
   out_7251796592964755572[64] = 0;
   out_7251796592964755572[65] = 0;
   out_7251796592964755572[66] = 0;
   out_7251796592964755572[67] = 0;
   out_7251796592964755572[68] = 0;
   out_7251796592964755572[69] = 0;
   out_7251796592964755572[70] = 1;
   out_7251796592964755572[71] = 0;
   out_7251796592964755572[72] = 0;
   out_7251796592964755572[73] = 0;
   out_7251796592964755572[74] = 0;
   out_7251796592964755572[75] = 0;
   out_7251796592964755572[76] = 0;
   out_7251796592964755572[77] = 0;
   out_7251796592964755572[78] = 0;
   out_7251796592964755572[79] = 0;
   out_7251796592964755572[80] = 1;
}
void h_25(double *state, double *unused, double *out_4225580211842844343) {
   out_4225580211842844343[0] = state[6];
}
void H_25(double *state, double *unused, double *out_8479226364529379672) {
   out_8479226364529379672[0] = 0;
   out_8479226364529379672[1] = 0;
   out_8479226364529379672[2] = 0;
   out_8479226364529379672[3] = 0;
   out_8479226364529379672[4] = 0;
   out_8479226364529379672[5] = 0;
   out_8479226364529379672[6] = 1;
   out_8479226364529379672[7] = 0;
   out_8479226364529379672[8] = 0;
}
void h_24(double *state, double *unused, double *out_5926228015278378097) {
   out_5926228015278378097[0] = state[4];
   out_5926228015278378097[1] = state[5];
}
void H_24(double *state, double *unused, double *out_7794868110174672378) {
   out_7794868110174672378[0] = 0;
   out_7794868110174672378[1] = 0;
   out_7794868110174672378[2] = 0;
   out_7794868110174672378[3] = 0;
   out_7794868110174672378[4] = 1;
   out_7794868110174672378[5] = 0;
   out_7794868110174672378[6] = 0;
   out_7794868110174672378[7] = 0;
   out_7794868110174672378[8] = 0;
   out_7794868110174672378[9] = 0;
   out_7794868110174672378[10] = 0;
   out_7794868110174672378[11] = 0;
   out_7794868110174672378[12] = 0;
   out_7794868110174672378[13] = 0;
   out_7794868110174672378[14] = 1;
   out_7794868110174672378[15] = 0;
   out_7794868110174672378[16] = 0;
   out_7794868110174672378[17] = 0;
}
void h_30(double *state, double *unused, double *out_7826043702156906909) {
   out_7826043702156906909[0] = state[4];
}
void H_30(double *state, double *unused, double *out_5960893406022131045) {
   out_5960893406022131045[0] = 0;
   out_5960893406022131045[1] = 0;
   out_5960893406022131045[2] = 0;
   out_5960893406022131045[3] = 0;
   out_5960893406022131045[4] = 1;
   out_5960893406022131045[5] = 0;
   out_5960893406022131045[6] = 0;
   out_5960893406022131045[7] = 0;
   out_5960893406022131045[8] = 0;
}
void h_26(double *state, double *unused, double *out_8583893847317725719) {
   out_8583893847317725719[0] = state[7];
}
void H_26(double *state, double *unused, double *out_5174700394768579071) {
   out_5174700394768579071[0] = 0;
   out_5174700394768579071[1] = 0;
   out_5174700394768579071[2] = 0;
   out_5174700394768579071[3] = 0;
   out_5174700394768579071[4] = 0;
   out_5174700394768579071[5] = 0;
   out_5174700394768579071[6] = 0;
   out_5174700394768579071[7] = 1;
   out_5174700394768579071[8] = 0;
}
void h_27(double *state, double *unused, double *out_4671250256779197480) {
   out_4671250256779197480[0] = state[3];
}
void H_27(double *state, double *unused, double *out_3737299334838187828) {
   out_3737299334838187828[0] = 0;
   out_3737299334838187828[1] = 0;
   out_3737299334838187828[2] = 0;
   out_3737299334838187828[3] = 1;
   out_3737299334838187828[4] = 0;
   out_3737299334838187828[5] = 0;
   out_3737299334838187828[6] = 0;
   out_3737299334838187828[7] = 0;
   out_3737299334838187828[8] = 0;
}
void h_29(double *state, double *unused, double *out_4637776532246502954) {
   out_4637776532246502954[0] = state[1];
}
void H_29(double *state, double *unused, double *out_5450662061707738861) {
   out_5450662061707738861[0] = 0;
   out_5450662061707738861[1] = 1;
   out_5450662061707738861[2] = 0;
   out_5450662061707738861[3] = 0;
   out_5450662061707738861[4] = 0;
   out_5450662061707738861[5] = 0;
   out_5450662061707738861[6] = 0;
   out_5450662061707738861[7] = 0;
   out_5450662061707738861[8] = 0;
}
void h_28(double *state, double *unused, double *out_7708036308223530165) {
   out_7708036308223530165[0] = state[0];
}
void H_28(double *state, double *unused, double *out_7913682994932282181) {
   out_7913682994932282181[0] = 1;
   out_7913682994932282181[1] = 0;
   out_7913682994932282181[2] = 0;
   out_7913682994932282181[3] = 0;
   out_7913682994932282181[4] = 0;
   out_7913682994932282181[5] = 0;
   out_7913682994932282181[6] = 0;
   out_7913682994932282181[7] = 0;
   out_7913682994932282181[8] = 0;
}
void h_31(double *state, double *unused, double *out_4500774274127350232) {
   out_4500774274127350232[0] = state[8];
}
void H_31(double *state, double *unused, double *out_1402551114017562419) {
   out_1402551114017562419[0] = 0;
   out_1402551114017562419[1] = 0;
   out_1402551114017562419[2] = 0;
   out_1402551114017562419[3] = 0;
   out_1402551114017562419[4] = 0;
   out_1402551114017562419[5] = 0;
   out_1402551114017562419[6] = 0;
   out_1402551114017562419[7] = 0;
   out_1402551114017562419[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_5812428135636467598) {
  err_fun(nom_x, delta_x, out_5812428135636467598);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6066668151243697326) {
  inv_err_fun(nom_x, true_x, out_6066668151243697326);
}
void car_H_mod_fun(double *state, double *out_713961861382857565) {
  H_mod_fun(state, out_713961861382857565);
}
void car_f_fun(double *state, double dt, double *out_7291596054435832998) {
  f_fun(state,  dt, out_7291596054435832998);
}
void car_F_fun(double *state, double dt, double *out_7251796592964755572) {
  F_fun(state,  dt, out_7251796592964755572);
}
void car_h_25(double *state, double *unused, double *out_4225580211842844343) {
  h_25(state, unused, out_4225580211842844343);
}
void car_H_25(double *state, double *unused, double *out_8479226364529379672) {
  H_25(state, unused, out_8479226364529379672);
}
void car_h_24(double *state, double *unused, double *out_5926228015278378097) {
  h_24(state, unused, out_5926228015278378097);
}
void car_H_24(double *state, double *unused, double *out_7794868110174672378) {
  H_24(state, unused, out_7794868110174672378);
}
void car_h_30(double *state, double *unused, double *out_7826043702156906909) {
  h_30(state, unused, out_7826043702156906909);
}
void car_H_30(double *state, double *unused, double *out_5960893406022131045) {
  H_30(state, unused, out_5960893406022131045);
}
void car_h_26(double *state, double *unused, double *out_8583893847317725719) {
  h_26(state, unused, out_8583893847317725719);
}
void car_H_26(double *state, double *unused, double *out_5174700394768579071) {
  H_26(state, unused, out_5174700394768579071);
}
void car_h_27(double *state, double *unused, double *out_4671250256779197480) {
  h_27(state, unused, out_4671250256779197480);
}
void car_H_27(double *state, double *unused, double *out_3737299334838187828) {
  H_27(state, unused, out_3737299334838187828);
}
void car_h_29(double *state, double *unused, double *out_4637776532246502954) {
  h_29(state, unused, out_4637776532246502954);
}
void car_H_29(double *state, double *unused, double *out_5450662061707738861) {
  H_29(state, unused, out_5450662061707738861);
}
void car_h_28(double *state, double *unused, double *out_7708036308223530165) {
  h_28(state, unused, out_7708036308223530165);
}
void car_H_28(double *state, double *unused, double *out_7913682994932282181) {
  H_28(state, unused, out_7913682994932282181);
}
void car_h_31(double *state, double *unused, double *out_4500774274127350232) {
  h_31(state, unused, out_4500774274127350232);
}
void car_H_31(double *state, double *unused, double *out_1402551114017562419) {
  H_31(state, unused, out_1402551114017562419);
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
