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
void err_fun(double *nom_x, double *delta_x, double *out_4308279432894735058) {
   out_4308279432894735058[0] = delta_x[0] + nom_x[0];
   out_4308279432894735058[1] = delta_x[1] + nom_x[1];
   out_4308279432894735058[2] = delta_x[2] + nom_x[2];
   out_4308279432894735058[3] = delta_x[3] + nom_x[3];
   out_4308279432894735058[4] = delta_x[4] + nom_x[4];
   out_4308279432894735058[5] = delta_x[5] + nom_x[5];
   out_4308279432894735058[6] = delta_x[6] + nom_x[6];
   out_4308279432894735058[7] = delta_x[7] + nom_x[7];
   out_4308279432894735058[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_2274927988878692135) {
   out_2274927988878692135[0] = -nom_x[0] + true_x[0];
   out_2274927988878692135[1] = -nom_x[1] + true_x[1];
   out_2274927988878692135[2] = -nom_x[2] + true_x[2];
   out_2274927988878692135[3] = -nom_x[3] + true_x[3];
   out_2274927988878692135[4] = -nom_x[4] + true_x[4];
   out_2274927988878692135[5] = -nom_x[5] + true_x[5];
   out_2274927988878692135[6] = -nom_x[6] + true_x[6];
   out_2274927988878692135[7] = -nom_x[7] + true_x[7];
   out_2274927988878692135[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_204917587465969071) {
   out_204917587465969071[0] = 1.0;
   out_204917587465969071[1] = 0.0;
   out_204917587465969071[2] = 0.0;
   out_204917587465969071[3] = 0.0;
   out_204917587465969071[4] = 0.0;
   out_204917587465969071[5] = 0.0;
   out_204917587465969071[6] = 0.0;
   out_204917587465969071[7] = 0.0;
   out_204917587465969071[8] = 0.0;
   out_204917587465969071[9] = 0.0;
   out_204917587465969071[10] = 1.0;
   out_204917587465969071[11] = 0.0;
   out_204917587465969071[12] = 0.0;
   out_204917587465969071[13] = 0.0;
   out_204917587465969071[14] = 0.0;
   out_204917587465969071[15] = 0.0;
   out_204917587465969071[16] = 0.0;
   out_204917587465969071[17] = 0.0;
   out_204917587465969071[18] = 0.0;
   out_204917587465969071[19] = 0.0;
   out_204917587465969071[20] = 1.0;
   out_204917587465969071[21] = 0.0;
   out_204917587465969071[22] = 0.0;
   out_204917587465969071[23] = 0.0;
   out_204917587465969071[24] = 0.0;
   out_204917587465969071[25] = 0.0;
   out_204917587465969071[26] = 0.0;
   out_204917587465969071[27] = 0.0;
   out_204917587465969071[28] = 0.0;
   out_204917587465969071[29] = 0.0;
   out_204917587465969071[30] = 1.0;
   out_204917587465969071[31] = 0.0;
   out_204917587465969071[32] = 0.0;
   out_204917587465969071[33] = 0.0;
   out_204917587465969071[34] = 0.0;
   out_204917587465969071[35] = 0.0;
   out_204917587465969071[36] = 0.0;
   out_204917587465969071[37] = 0.0;
   out_204917587465969071[38] = 0.0;
   out_204917587465969071[39] = 0.0;
   out_204917587465969071[40] = 1.0;
   out_204917587465969071[41] = 0.0;
   out_204917587465969071[42] = 0.0;
   out_204917587465969071[43] = 0.0;
   out_204917587465969071[44] = 0.0;
   out_204917587465969071[45] = 0.0;
   out_204917587465969071[46] = 0.0;
   out_204917587465969071[47] = 0.0;
   out_204917587465969071[48] = 0.0;
   out_204917587465969071[49] = 0.0;
   out_204917587465969071[50] = 1.0;
   out_204917587465969071[51] = 0.0;
   out_204917587465969071[52] = 0.0;
   out_204917587465969071[53] = 0.0;
   out_204917587465969071[54] = 0.0;
   out_204917587465969071[55] = 0.0;
   out_204917587465969071[56] = 0.0;
   out_204917587465969071[57] = 0.0;
   out_204917587465969071[58] = 0.0;
   out_204917587465969071[59] = 0.0;
   out_204917587465969071[60] = 1.0;
   out_204917587465969071[61] = 0.0;
   out_204917587465969071[62] = 0.0;
   out_204917587465969071[63] = 0.0;
   out_204917587465969071[64] = 0.0;
   out_204917587465969071[65] = 0.0;
   out_204917587465969071[66] = 0.0;
   out_204917587465969071[67] = 0.0;
   out_204917587465969071[68] = 0.0;
   out_204917587465969071[69] = 0.0;
   out_204917587465969071[70] = 1.0;
   out_204917587465969071[71] = 0.0;
   out_204917587465969071[72] = 0.0;
   out_204917587465969071[73] = 0.0;
   out_204917587465969071[74] = 0.0;
   out_204917587465969071[75] = 0.0;
   out_204917587465969071[76] = 0.0;
   out_204917587465969071[77] = 0.0;
   out_204917587465969071[78] = 0.0;
   out_204917587465969071[79] = 0.0;
   out_204917587465969071[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_3788500144283358583) {
   out_3788500144283358583[0] = state[0];
   out_3788500144283358583[1] = state[1];
   out_3788500144283358583[2] = state[2];
   out_3788500144283358583[3] = state[3];
   out_3788500144283358583[4] = state[4];
   out_3788500144283358583[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_3788500144283358583[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_3788500144283358583[7] = state[7];
   out_3788500144283358583[8] = state[8];
}
void F_fun(double *state, double dt, double *out_4125085490230478597) {
   out_4125085490230478597[0] = 1;
   out_4125085490230478597[1] = 0;
   out_4125085490230478597[2] = 0;
   out_4125085490230478597[3] = 0;
   out_4125085490230478597[4] = 0;
   out_4125085490230478597[5] = 0;
   out_4125085490230478597[6] = 0;
   out_4125085490230478597[7] = 0;
   out_4125085490230478597[8] = 0;
   out_4125085490230478597[9] = 0;
   out_4125085490230478597[10] = 1;
   out_4125085490230478597[11] = 0;
   out_4125085490230478597[12] = 0;
   out_4125085490230478597[13] = 0;
   out_4125085490230478597[14] = 0;
   out_4125085490230478597[15] = 0;
   out_4125085490230478597[16] = 0;
   out_4125085490230478597[17] = 0;
   out_4125085490230478597[18] = 0;
   out_4125085490230478597[19] = 0;
   out_4125085490230478597[20] = 1;
   out_4125085490230478597[21] = 0;
   out_4125085490230478597[22] = 0;
   out_4125085490230478597[23] = 0;
   out_4125085490230478597[24] = 0;
   out_4125085490230478597[25] = 0;
   out_4125085490230478597[26] = 0;
   out_4125085490230478597[27] = 0;
   out_4125085490230478597[28] = 0;
   out_4125085490230478597[29] = 0;
   out_4125085490230478597[30] = 1;
   out_4125085490230478597[31] = 0;
   out_4125085490230478597[32] = 0;
   out_4125085490230478597[33] = 0;
   out_4125085490230478597[34] = 0;
   out_4125085490230478597[35] = 0;
   out_4125085490230478597[36] = 0;
   out_4125085490230478597[37] = 0;
   out_4125085490230478597[38] = 0;
   out_4125085490230478597[39] = 0;
   out_4125085490230478597[40] = 1;
   out_4125085490230478597[41] = 0;
   out_4125085490230478597[42] = 0;
   out_4125085490230478597[43] = 0;
   out_4125085490230478597[44] = 0;
   out_4125085490230478597[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_4125085490230478597[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_4125085490230478597[47] = -dt*stiffness_front*state[0]/state[1];
   out_4125085490230478597[48] = -dt*stiffness_front*state[0]/state[1];
   out_4125085490230478597[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_4125085490230478597[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_4125085490230478597[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_4125085490230478597[52] = dt*stiffness_front*state[0]/state[1];
   out_4125085490230478597[53] = -9.8100000000000005*dt;
   out_4125085490230478597[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_4125085490230478597[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_4125085490230478597[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4125085490230478597[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4125085490230478597[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_4125085490230478597[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_4125085490230478597[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_4125085490230478597[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4125085490230478597[62] = 0;
   out_4125085490230478597[63] = 0;
   out_4125085490230478597[64] = 0;
   out_4125085490230478597[65] = 0;
   out_4125085490230478597[66] = 0;
   out_4125085490230478597[67] = 0;
   out_4125085490230478597[68] = 0;
   out_4125085490230478597[69] = 0;
   out_4125085490230478597[70] = 1;
   out_4125085490230478597[71] = 0;
   out_4125085490230478597[72] = 0;
   out_4125085490230478597[73] = 0;
   out_4125085490230478597[74] = 0;
   out_4125085490230478597[75] = 0;
   out_4125085490230478597[76] = 0;
   out_4125085490230478597[77] = 0;
   out_4125085490230478597[78] = 0;
   out_4125085490230478597[79] = 0;
   out_4125085490230478597[80] = 1;
}
void h_25(double *state, double *unused, double *out_6339515389544771065) {
   out_6339515389544771065[0] = state[6];
}
void H_25(double *state, double *unused, double *out_6474778532370335840) {
   out_6474778532370335840[0] = 0;
   out_6474778532370335840[1] = 0;
   out_6474778532370335840[2] = 0;
   out_6474778532370335840[3] = 0;
   out_6474778532370335840[4] = 0;
   out_6474778532370335840[5] = 0;
   out_6474778532370335840[6] = 1;
   out_6474778532370335840[7] = 0;
   out_6474778532370335840[8] = 0;
}
void h_24(double *state, double *unused, double *out_8321947460129199666) {
   out_8321947460129199666[0] = state[4];
   out_8321947460129199666[1] = state[5];
}
void H_24(double *state, double *unused, double *out_4302128933364836274) {
   out_4302128933364836274[0] = 0;
   out_4302128933364836274[1] = 0;
   out_4302128933364836274[2] = 0;
   out_4302128933364836274[3] = 0;
   out_4302128933364836274[4] = 1;
   out_4302128933364836274[5] = 0;
   out_4302128933364836274[6] = 0;
   out_4302128933364836274[7] = 0;
   out_4302128933364836274[8] = 0;
   out_4302128933364836274[9] = 0;
   out_4302128933364836274[10] = 0;
   out_4302128933364836274[11] = 0;
   out_4302128933364836274[12] = 0;
   out_4302128933364836274[13] = 0;
   out_4302128933364836274[14] = 1;
   out_4302128933364836274[15] = 0;
   out_4302128933364836274[16] = 0;
   out_4302128933364836274[17] = 0;
}
void h_30(double *state, double *unused, double *out_5336393457814429615) {
   out_5336393457814429615[0] = state[4];
}
void H_30(double *state, double *unused, double *out_8993111490877584467) {
   out_8993111490877584467[0] = 0;
   out_8993111490877584467[1] = 0;
   out_8993111490877584467[2] = 0;
   out_8993111490877584467[3] = 0;
   out_8993111490877584467[4] = 1;
   out_8993111490877584467[5] = 0;
   out_8993111490877584467[6] = 0;
   out_8993111490877584467[7] = 0;
   out_8993111490877584467[8] = 0;
}
void h_26(double *state, double *unused, double *out_6279903310716092050) {
   out_6279903310716092050[0] = state[7];
}
void H_26(double *state, double *unused, double *out_8667439571578415175) {
   out_8667439571578415175[0] = 0;
   out_8667439571578415175[1] = 0;
   out_8667439571578415175[2] = 0;
   out_8667439571578415175[3] = 0;
   out_8667439571578415175[4] = 0;
   out_8667439571578415175[5] = 0;
   out_8667439571578415175[6] = 0;
   out_8667439571578415175[7] = 1;
   out_8667439571578415175[8] = 0;
}
void h_27(double *state, double *unused, double *out_1337842121883925420) {
   out_1337842121883925420[0] = state[3];
}
void H_27(double *state, double *unused, double *out_7230038511648023932) {
   out_7230038511648023932[0] = 0;
   out_7230038511648023932[1] = 0;
   out_7230038511648023932[2] = 0;
   out_7230038511648023932[3] = 1;
   out_7230038511648023932[4] = 0;
   out_7230038511648023932[5] = 0;
   out_7230038511648023932[6] = 0;
   out_7230038511648023932[7] = 0;
   out_7230038511648023932[8] = 0;
}
void h_29(double *state, double *unused, double *out_2299607406370096930) {
   out_2299607406370096930[0] = state[1];
}
void H_29(double *state, double *unused, double *out_8943401238517574965) {
   out_8943401238517574965[0] = 0;
   out_8943401238517574965[1] = 1;
   out_8943401238517574965[2] = 0;
   out_8943401238517574965[3] = 0;
   out_8943401238517574965[4] = 0;
   out_8943401238517574965[5] = 0;
   out_8943401238517574965[6] = 0;
   out_8943401238517574965[7] = 0;
   out_8943401238517574965[8] = 0;
}
void h_28(double *state, double *unused, double *out_3942247442692623071) {
   out_3942247442692623071[0] = state[0];
}
void H_28(double *state, double *unused, double *out_4420943818122446077) {
   out_4420943818122446077[0] = 1;
   out_4420943818122446077[1] = 0;
   out_4420943818122446077[2] = 0;
   out_4420943818122446077[3] = 0;
   out_4420943818122446077[4] = 0;
   out_4420943818122446077[5] = 0;
   out_4420943818122446077[6] = 0;
   out_4420943818122446077[7] = 0;
   out_4420943818122446077[8] = 0;
}
void h_31(double *state, double *unused, double *out_4888883996915887898) {
   out_4888883996915887898[0] = state[8];
}
void H_31(double *state, double *unused, double *out_9153096399897784965) {
   out_9153096399897784965[0] = 0;
   out_9153096399897784965[1] = 0;
   out_9153096399897784965[2] = 0;
   out_9153096399897784965[3] = 0;
   out_9153096399897784965[4] = 0;
   out_9153096399897784965[5] = 0;
   out_9153096399897784965[6] = 0;
   out_9153096399897784965[7] = 0;
   out_9153096399897784965[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_4308279432894735058) {
  err_fun(nom_x, delta_x, out_4308279432894735058);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_2274927988878692135) {
  inv_err_fun(nom_x, true_x, out_2274927988878692135);
}
void car_H_mod_fun(double *state, double *out_204917587465969071) {
  H_mod_fun(state, out_204917587465969071);
}
void car_f_fun(double *state, double dt, double *out_3788500144283358583) {
  f_fun(state,  dt, out_3788500144283358583);
}
void car_F_fun(double *state, double dt, double *out_4125085490230478597) {
  F_fun(state,  dt, out_4125085490230478597);
}
void car_h_25(double *state, double *unused, double *out_6339515389544771065) {
  h_25(state, unused, out_6339515389544771065);
}
void car_H_25(double *state, double *unused, double *out_6474778532370335840) {
  H_25(state, unused, out_6474778532370335840);
}
void car_h_24(double *state, double *unused, double *out_8321947460129199666) {
  h_24(state, unused, out_8321947460129199666);
}
void car_H_24(double *state, double *unused, double *out_4302128933364836274) {
  H_24(state, unused, out_4302128933364836274);
}
void car_h_30(double *state, double *unused, double *out_5336393457814429615) {
  h_30(state, unused, out_5336393457814429615);
}
void car_H_30(double *state, double *unused, double *out_8993111490877584467) {
  H_30(state, unused, out_8993111490877584467);
}
void car_h_26(double *state, double *unused, double *out_6279903310716092050) {
  h_26(state, unused, out_6279903310716092050);
}
void car_H_26(double *state, double *unused, double *out_8667439571578415175) {
  H_26(state, unused, out_8667439571578415175);
}
void car_h_27(double *state, double *unused, double *out_1337842121883925420) {
  h_27(state, unused, out_1337842121883925420);
}
void car_H_27(double *state, double *unused, double *out_7230038511648023932) {
  H_27(state, unused, out_7230038511648023932);
}
void car_h_29(double *state, double *unused, double *out_2299607406370096930) {
  h_29(state, unused, out_2299607406370096930);
}
void car_H_29(double *state, double *unused, double *out_8943401238517574965) {
  H_29(state, unused, out_8943401238517574965);
}
void car_h_28(double *state, double *unused, double *out_3942247442692623071) {
  h_28(state, unused, out_3942247442692623071);
}
void car_H_28(double *state, double *unused, double *out_4420943818122446077) {
  H_28(state, unused, out_4420943818122446077);
}
void car_h_31(double *state, double *unused, double *out_4888883996915887898) {
  h_31(state, unused, out_4888883996915887898);
}
void car_H_31(double *state, double *unused, double *out_9153096399897784965) {
  H_31(state, unused, out_9153096399897784965);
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
