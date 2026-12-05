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
void err_fun(double *nom_x, double *delta_x, double *out_2651668506556195210) {
   out_2651668506556195210[0] = delta_x[0] + nom_x[0];
   out_2651668506556195210[1] = delta_x[1] + nom_x[1];
   out_2651668506556195210[2] = delta_x[2] + nom_x[2];
   out_2651668506556195210[3] = delta_x[3] + nom_x[3];
   out_2651668506556195210[4] = delta_x[4] + nom_x[4];
   out_2651668506556195210[5] = delta_x[5] + nom_x[5];
   out_2651668506556195210[6] = delta_x[6] + nom_x[6];
   out_2651668506556195210[7] = delta_x[7] + nom_x[7];
   out_2651668506556195210[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8168090055329672639) {
   out_8168090055329672639[0] = -nom_x[0] + true_x[0];
   out_8168090055329672639[1] = -nom_x[1] + true_x[1];
   out_8168090055329672639[2] = -nom_x[2] + true_x[2];
   out_8168090055329672639[3] = -nom_x[3] + true_x[3];
   out_8168090055329672639[4] = -nom_x[4] + true_x[4];
   out_8168090055329672639[5] = -nom_x[5] + true_x[5];
   out_8168090055329672639[6] = -nom_x[6] + true_x[6];
   out_8168090055329672639[7] = -nom_x[7] + true_x[7];
   out_8168090055329672639[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_6524150311134550548) {
   out_6524150311134550548[0] = 1.0;
   out_6524150311134550548[1] = 0.0;
   out_6524150311134550548[2] = 0.0;
   out_6524150311134550548[3] = 0.0;
   out_6524150311134550548[4] = 0.0;
   out_6524150311134550548[5] = 0.0;
   out_6524150311134550548[6] = 0.0;
   out_6524150311134550548[7] = 0.0;
   out_6524150311134550548[8] = 0.0;
   out_6524150311134550548[9] = 0.0;
   out_6524150311134550548[10] = 1.0;
   out_6524150311134550548[11] = 0.0;
   out_6524150311134550548[12] = 0.0;
   out_6524150311134550548[13] = 0.0;
   out_6524150311134550548[14] = 0.0;
   out_6524150311134550548[15] = 0.0;
   out_6524150311134550548[16] = 0.0;
   out_6524150311134550548[17] = 0.0;
   out_6524150311134550548[18] = 0.0;
   out_6524150311134550548[19] = 0.0;
   out_6524150311134550548[20] = 1.0;
   out_6524150311134550548[21] = 0.0;
   out_6524150311134550548[22] = 0.0;
   out_6524150311134550548[23] = 0.0;
   out_6524150311134550548[24] = 0.0;
   out_6524150311134550548[25] = 0.0;
   out_6524150311134550548[26] = 0.0;
   out_6524150311134550548[27] = 0.0;
   out_6524150311134550548[28] = 0.0;
   out_6524150311134550548[29] = 0.0;
   out_6524150311134550548[30] = 1.0;
   out_6524150311134550548[31] = 0.0;
   out_6524150311134550548[32] = 0.0;
   out_6524150311134550548[33] = 0.0;
   out_6524150311134550548[34] = 0.0;
   out_6524150311134550548[35] = 0.0;
   out_6524150311134550548[36] = 0.0;
   out_6524150311134550548[37] = 0.0;
   out_6524150311134550548[38] = 0.0;
   out_6524150311134550548[39] = 0.0;
   out_6524150311134550548[40] = 1.0;
   out_6524150311134550548[41] = 0.0;
   out_6524150311134550548[42] = 0.0;
   out_6524150311134550548[43] = 0.0;
   out_6524150311134550548[44] = 0.0;
   out_6524150311134550548[45] = 0.0;
   out_6524150311134550548[46] = 0.0;
   out_6524150311134550548[47] = 0.0;
   out_6524150311134550548[48] = 0.0;
   out_6524150311134550548[49] = 0.0;
   out_6524150311134550548[50] = 1.0;
   out_6524150311134550548[51] = 0.0;
   out_6524150311134550548[52] = 0.0;
   out_6524150311134550548[53] = 0.0;
   out_6524150311134550548[54] = 0.0;
   out_6524150311134550548[55] = 0.0;
   out_6524150311134550548[56] = 0.0;
   out_6524150311134550548[57] = 0.0;
   out_6524150311134550548[58] = 0.0;
   out_6524150311134550548[59] = 0.0;
   out_6524150311134550548[60] = 1.0;
   out_6524150311134550548[61] = 0.0;
   out_6524150311134550548[62] = 0.0;
   out_6524150311134550548[63] = 0.0;
   out_6524150311134550548[64] = 0.0;
   out_6524150311134550548[65] = 0.0;
   out_6524150311134550548[66] = 0.0;
   out_6524150311134550548[67] = 0.0;
   out_6524150311134550548[68] = 0.0;
   out_6524150311134550548[69] = 0.0;
   out_6524150311134550548[70] = 1.0;
   out_6524150311134550548[71] = 0.0;
   out_6524150311134550548[72] = 0.0;
   out_6524150311134550548[73] = 0.0;
   out_6524150311134550548[74] = 0.0;
   out_6524150311134550548[75] = 0.0;
   out_6524150311134550548[76] = 0.0;
   out_6524150311134550548[77] = 0.0;
   out_6524150311134550548[78] = 0.0;
   out_6524150311134550548[79] = 0.0;
   out_6524150311134550548[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_2184128035146957116) {
   out_2184128035146957116[0] = state[0];
   out_2184128035146957116[1] = state[1];
   out_2184128035146957116[2] = state[2];
   out_2184128035146957116[3] = state[3];
   out_2184128035146957116[4] = state[4];
   out_2184128035146957116[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_2184128035146957116[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_2184128035146957116[7] = state[7];
   out_2184128035146957116[8] = state[8];
}
void F_fun(double *state, double dt, double *out_1739312479125116560) {
   out_1739312479125116560[0] = 1;
   out_1739312479125116560[1] = 0;
   out_1739312479125116560[2] = 0;
   out_1739312479125116560[3] = 0;
   out_1739312479125116560[4] = 0;
   out_1739312479125116560[5] = 0;
   out_1739312479125116560[6] = 0;
   out_1739312479125116560[7] = 0;
   out_1739312479125116560[8] = 0;
   out_1739312479125116560[9] = 0;
   out_1739312479125116560[10] = 1;
   out_1739312479125116560[11] = 0;
   out_1739312479125116560[12] = 0;
   out_1739312479125116560[13] = 0;
   out_1739312479125116560[14] = 0;
   out_1739312479125116560[15] = 0;
   out_1739312479125116560[16] = 0;
   out_1739312479125116560[17] = 0;
   out_1739312479125116560[18] = 0;
   out_1739312479125116560[19] = 0;
   out_1739312479125116560[20] = 1;
   out_1739312479125116560[21] = 0;
   out_1739312479125116560[22] = 0;
   out_1739312479125116560[23] = 0;
   out_1739312479125116560[24] = 0;
   out_1739312479125116560[25] = 0;
   out_1739312479125116560[26] = 0;
   out_1739312479125116560[27] = 0;
   out_1739312479125116560[28] = 0;
   out_1739312479125116560[29] = 0;
   out_1739312479125116560[30] = 1;
   out_1739312479125116560[31] = 0;
   out_1739312479125116560[32] = 0;
   out_1739312479125116560[33] = 0;
   out_1739312479125116560[34] = 0;
   out_1739312479125116560[35] = 0;
   out_1739312479125116560[36] = 0;
   out_1739312479125116560[37] = 0;
   out_1739312479125116560[38] = 0;
   out_1739312479125116560[39] = 0;
   out_1739312479125116560[40] = 1;
   out_1739312479125116560[41] = 0;
   out_1739312479125116560[42] = 0;
   out_1739312479125116560[43] = 0;
   out_1739312479125116560[44] = 0;
   out_1739312479125116560[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_1739312479125116560[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_1739312479125116560[47] = -dt*stiffness_front*state[0]/state[1];
   out_1739312479125116560[48] = -dt*stiffness_front*state[0]/state[1];
   out_1739312479125116560[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_1739312479125116560[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_1739312479125116560[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_1739312479125116560[52] = dt*stiffness_front*state[0]/state[1];
   out_1739312479125116560[53] = -9.8100000000000005*dt;
   out_1739312479125116560[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_1739312479125116560[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_1739312479125116560[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1739312479125116560[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1739312479125116560[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_1739312479125116560[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_1739312479125116560[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_1739312479125116560[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1739312479125116560[62] = 0;
   out_1739312479125116560[63] = 0;
   out_1739312479125116560[64] = 0;
   out_1739312479125116560[65] = 0;
   out_1739312479125116560[66] = 0;
   out_1739312479125116560[67] = 0;
   out_1739312479125116560[68] = 0;
   out_1739312479125116560[69] = 0;
   out_1739312479125116560[70] = 1;
   out_1739312479125116560[71] = 0;
   out_1739312479125116560[72] = 0;
   out_1739312479125116560[73] = 0;
   out_1739312479125116560[74] = 0;
   out_1739312479125116560[75] = 0;
   out_1739312479125116560[76] = 0;
   out_1739312479125116560[77] = 0;
   out_1739312479125116560[78] = 0;
   out_1739312479125116560[79] = 0;
   out_1739312479125116560[80] = 1;
}
void h_25(double *state, double *unused, double *out_1885191979214384615) {
   out_1885191979214384615[0] = state[6];
}
void H_25(double *state, double *unused, double *out_2729405536662763831) {
   out_2729405536662763831[0] = 0;
   out_2729405536662763831[1] = 0;
   out_2729405536662763831[2] = 0;
   out_2729405536662763831[3] = 0;
   out_2729405536662763831[4] = 0;
   out_2729405536662763831[5] = 0;
   out_2729405536662763831[6] = 1;
   out_2729405536662763831[7] = 0;
   out_2729405536662763831[8] = 0;
}
void h_24(double *state, double *unused, double *out_9080726461361292924) {
   out_9080726461361292924[0] = state[4];
   out_9080726461361292924[1] = state[5];
}
void H_24(double *state, double *unused, double *out_2090915967993224432) {
   out_2090915967993224432[0] = 0;
   out_2090915967993224432[1] = 0;
   out_2090915967993224432[2] = 0;
   out_2090915967993224432[3] = 0;
   out_2090915967993224432[4] = 1;
   out_2090915967993224432[5] = 0;
   out_2090915967993224432[6] = 0;
   out_2090915967993224432[7] = 0;
   out_2090915967993224432[8] = 0;
   out_2090915967993224432[9] = 0;
   out_2090915967993224432[10] = 0;
   out_2090915967993224432[11] = 0;
   out_2090915967993224432[12] = 0;
   out_2090915967993224432[13] = 0;
   out_2090915967993224432[14] = 1;
   out_2090915967993224432[15] = 0;
   out_2090915967993224432[16] = 0;
   out_2090915967993224432[17] = 0;
}
void h_30(double *state, double *unused, double *out_8680279443741117816) {
   out_8680279443741117816[0] = state[4];
}
void H_30(double *state, double *unused, double *out_2600066589519523761) {
   out_2600066589519523761[0] = 0;
   out_2600066589519523761[1] = 0;
   out_2600066589519523761[2] = 0;
   out_2600066589519523761[3] = 0;
   out_2600066589519523761[4] = 1;
   out_2600066589519523761[5] = 0;
   out_2600066589519523761[6] = 0;
   out_2600066589519523761[7] = 0;
   out_2600066589519523761[8] = 0;
}
void h_26(double *state, double *unused, double *out_4540557414133108853) {
   out_4540557414133108853[0] = state[7];
}
void H_26(double *state, double *unused, double *out_1012097782211292393) {
   out_1012097782211292393[0] = 0;
   out_1012097782211292393[1] = 0;
   out_1012097782211292393[2] = 0;
   out_1012097782211292393[3] = 0;
   out_1012097782211292393[4] = 0;
   out_1012097782211292393[5] = 0;
   out_1012097782211292393[6] = 0;
   out_1012097782211292393[7] = 1;
   out_1012097782211292393[8] = 0;
}
void h_27(double *state, double *unused, double *out_6886865246875230260) {
   out_6886865246875230260[0] = state[3];
}
void H_27(double *state, double *unused, double *out_425303277719098850) {
   out_425303277719098850[0] = 0;
   out_425303277719098850[1] = 0;
   out_425303277719098850[2] = 0;
   out_425303277719098850[3] = 1;
   out_425303277719098850[4] = 0;
   out_425303277719098850[5] = 0;
   out_425303277719098850[6] = 0;
   out_425303277719098850[7] = 0;
   out_425303277719098850[8] = 0;
}
void h_29(double *state, double *unused, double *out_7922429298580299006) {
   out_7922429298580299006[0] = state[1];
}
void H_29(double *state, double *unused, double *out_3110297933833915945) {
   out_3110297933833915945[0] = 0;
   out_3110297933833915945[1] = 1;
   out_3110297933833915945[2] = 0;
   out_3110297933833915945[3] = 0;
   out_3110297933833915945[4] = 0;
   out_3110297933833915945[5] = 0;
   out_3110297933833915945[6] = 0;
   out_3110297933833915945[7] = 0;
   out_3110297933833915945[8] = 0;
}
void h_28(double *state, double *unused, double *out_6493461308115978633) {
   out_6493461308115978633[0] = state[0];
}
void H_28(double *state, double *unused, double *out_6370458466219982757) {
   out_6370458466219982757[0] = 1;
   out_6370458466219982757[1] = 0;
   out_6370458466219982757[2] = 0;
   out_6370458466219982757[3] = 0;
   out_6370458466219982757[4] = 0;
   out_6370458466219982757[5] = 0;
   out_6370458466219982757[6] = 0;
   out_6370458466219982757[7] = 0;
   out_6370458466219982757[8] = 0;
}
void h_31(double *state, double *unused, double *out_1062534011141100346) {
   out_1062534011141100346[0] = state[8];
}
void H_31(double *state, double *unused, double *out_2760051498539724259) {
   out_2760051498539724259[0] = 0;
   out_2760051498539724259[1] = 0;
   out_2760051498539724259[2] = 0;
   out_2760051498539724259[3] = 0;
   out_2760051498539724259[4] = 0;
   out_2760051498539724259[5] = 0;
   out_2760051498539724259[6] = 0;
   out_2760051498539724259[7] = 0;
   out_2760051498539724259[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_2651668506556195210) {
  err_fun(nom_x, delta_x, out_2651668506556195210);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8168090055329672639) {
  inv_err_fun(nom_x, true_x, out_8168090055329672639);
}
void car_H_mod_fun(double *state, double *out_6524150311134550548) {
  H_mod_fun(state, out_6524150311134550548);
}
void car_f_fun(double *state, double dt, double *out_2184128035146957116) {
  f_fun(state,  dt, out_2184128035146957116);
}
void car_F_fun(double *state, double dt, double *out_1739312479125116560) {
  F_fun(state,  dt, out_1739312479125116560);
}
void car_h_25(double *state, double *unused, double *out_1885191979214384615) {
  h_25(state, unused, out_1885191979214384615);
}
void car_H_25(double *state, double *unused, double *out_2729405536662763831) {
  H_25(state, unused, out_2729405536662763831);
}
void car_h_24(double *state, double *unused, double *out_9080726461361292924) {
  h_24(state, unused, out_9080726461361292924);
}
void car_H_24(double *state, double *unused, double *out_2090915967993224432) {
  H_24(state, unused, out_2090915967993224432);
}
void car_h_30(double *state, double *unused, double *out_8680279443741117816) {
  h_30(state, unused, out_8680279443741117816);
}
void car_H_30(double *state, double *unused, double *out_2600066589519523761) {
  H_30(state, unused, out_2600066589519523761);
}
void car_h_26(double *state, double *unused, double *out_4540557414133108853) {
  h_26(state, unused, out_4540557414133108853);
}
void car_H_26(double *state, double *unused, double *out_1012097782211292393) {
  H_26(state, unused, out_1012097782211292393);
}
void car_h_27(double *state, double *unused, double *out_6886865246875230260) {
  h_27(state, unused, out_6886865246875230260);
}
void car_H_27(double *state, double *unused, double *out_425303277719098850) {
  H_27(state, unused, out_425303277719098850);
}
void car_h_29(double *state, double *unused, double *out_7922429298580299006) {
  h_29(state, unused, out_7922429298580299006);
}
void car_H_29(double *state, double *unused, double *out_3110297933833915945) {
  H_29(state, unused, out_3110297933833915945);
}
void car_h_28(double *state, double *unused, double *out_6493461308115978633) {
  h_28(state, unused, out_6493461308115978633);
}
void car_H_28(double *state, double *unused, double *out_6370458466219982757) {
  H_28(state, unused, out_6370458466219982757);
}
void car_h_31(double *state, double *unused, double *out_1062534011141100346) {
  h_31(state, unused, out_1062534011141100346);
}
void car_H_31(double *state, double *unused, double *out_2760051498539724259) {
  H_31(state, unused, out_2760051498539724259);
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
