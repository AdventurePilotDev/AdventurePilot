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
void err_fun(double *nom_x, double *delta_x, double *out_4109978953798501281) {
   out_4109978953798501281[0] = delta_x[0] + nom_x[0];
   out_4109978953798501281[1] = delta_x[1] + nom_x[1];
   out_4109978953798501281[2] = delta_x[2] + nom_x[2];
   out_4109978953798501281[3] = delta_x[3] + nom_x[3];
   out_4109978953798501281[4] = delta_x[4] + nom_x[4];
   out_4109978953798501281[5] = delta_x[5] + nom_x[5];
   out_4109978953798501281[6] = delta_x[6] + nom_x[6];
   out_4109978953798501281[7] = delta_x[7] + nom_x[7];
   out_4109978953798501281[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4381320712474257344) {
   out_4381320712474257344[0] = -nom_x[0] + true_x[0];
   out_4381320712474257344[1] = -nom_x[1] + true_x[1];
   out_4381320712474257344[2] = -nom_x[2] + true_x[2];
   out_4381320712474257344[3] = -nom_x[3] + true_x[3];
   out_4381320712474257344[4] = -nom_x[4] + true_x[4];
   out_4381320712474257344[5] = -nom_x[5] + true_x[5];
   out_4381320712474257344[6] = -nom_x[6] + true_x[6];
   out_4381320712474257344[7] = -nom_x[7] + true_x[7];
   out_4381320712474257344[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_7026339722482094294) {
   out_7026339722482094294[0] = 1.0;
   out_7026339722482094294[1] = 0.0;
   out_7026339722482094294[2] = 0.0;
   out_7026339722482094294[3] = 0.0;
   out_7026339722482094294[4] = 0.0;
   out_7026339722482094294[5] = 0.0;
   out_7026339722482094294[6] = 0.0;
   out_7026339722482094294[7] = 0.0;
   out_7026339722482094294[8] = 0.0;
   out_7026339722482094294[9] = 0.0;
   out_7026339722482094294[10] = 1.0;
   out_7026339722482094294[11] = 0.0;
   out_7026339722482094294[12] = 0.0;
   out_7026339722482094294[13] = 0.0;
   out_7026339722482094294[14] = 0.0;
   out_7026339722482094294[15] = 0.0;
   out_7026339722482094294[16] = 0.0;
   out_7026339722482094294[17] = 0.0;
   out_7026339722482094294[18] = 0.0;
   out_7026339722482094294[19] = 0.0;
   out_7026339722482094294[20] = 1.0;
   out_7026339722482094294[21] = 0.0;
   out_7026339722482094294[22] = 0.0;
   out_7026339722482094294[23] = 0.0;
   out_7026339722482094294[24] = 0.0;
   out_7026339722482094294[25] = 0.0;
   out_7026339722482094294[26] = 0.0;
   out_7026339722482094294[27] = 0.0;
   out_7026339722482094294[28] = 0.0;
   out_7026339722482094294[29] = 0.0;
   out_7026339722482094294[30] = 1.0;
   out_7026339722482094294[31] = 0.0;
   out_7026339722482094294[32] = 0.0;
   out_7026339722482094294[33] = 0.0;
   out_7026339722482094294[34] = 0.0;
   out_7026339722482094294[35] = 0.0;
   out_7026339722482094294[36] = 0.0;
   out_7026339722482094294[37] = 0.0;
   out_7026339722482094294[38] = 0.0;
   out_7026339722482094294[39] = 0.0;
   out_7026339722482094294[40] = 1.0;
   out_7026339722482094294[41] = 0.0;
   out_7026339722482094294[42] = 0.0;
   out_7026339722482094294[43] = 0.0;
   out_7026339722482094294[44] = 0.0;
   out_7026339722482094294[45] = 0.0;
   out_7026339722482094294[46] = 0.0;
   out_7026339722482094294[47] = 0.0;
   out_7026339722482094294[48] = 0.0;
   out_7026339722482094294[49] = 0.0;
   out_7026339722482094294[50] = 1.0;
   out_7026339722482094294[51] = 0.0;
   out_7026339722482094294[52] = 0.0;
   out_7026339722482094294[53] = 0.0;
   out_7026339722482094294[54] = 0.0;
   out_7026339722482094294[55] = 0.0;
   out_7026339722482094294[56] = 0.0;
   out_7026339722482094294[57] = 0.0;
   out_7026339722482094294[58] = 0.0;
   out_7026339722482094294[59] = 0.0;
   out_7026339722482094294[60] = 1.0;
   out_7026339722482094294[61] = 0.0;
   out_7026339722482094294[62] = 0.0;
   out_7026339722482094294[63] = 0.0;
   out_7026339722482094294[64] = 0.0;
   out_7026339722482094294[65] = 0.0;
   out_7026339722482094294[66] = 0.0;
   out_7026339722482094294[67] = 0.0;
   out_7026339722482094294[68] = 0.0;
   out_7026339722482094294[69] = 0.0;
   out_7026339722482094294[70] = 1.0;
   out_7026339722482094294[71] = 0.0;
   out_7026339722482094294[72] = 0.0;
   out_7026339722482094294[73] = 0.0;
   out_7026339722482094294[74] = 0.0;
   out_7026339722482094294[75] = 0.0;
   out_7026339722482094294[76] = 0.0;
   out_7026339722482094294[77] = 0.0;
   out_7026339722482094294[78] = 0.0;
   out_7026339722482094294[79] = 0.0;
   out_7026339722482094294[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_5225835444106455626) {
   out_5225835444106455626[0] = state[0];
   out_5225835444106455626[1] = state[1];
   out_5225835444106455626[2] = state[2];
   out_5225835444106455626[3] = state[3];
   out_5225835444106455626[4] = state[4];
   out_5225835444106455626[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_5225835444106455626[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_5225835444106455626[7] = state[7];
   out_5225835444106455626[8] = state[8];
}
void F_fun(double *state, double dt, double *out_7028774038986557247) {
   out_7028774038986557247[0] = 1;
   out_7028774038986557247[1] = 0;
   out_7028774038986557247[2] = 0;
   out_7028774038986557247[3] = 0;
   out_7028774038986557247[4] = 0;
   out_7028774038986557247[5] = 0;
   out_7028774038986557247[6] = 0;
   out_7028774038986557247[7] = 0;
   out_7028774038986557247[8] = 0;
   out_7028774038986557247[9] = 0;
   out_7028774038986557247[10] = 1;
   out_7028774038986557247[11] = 0;
   out_7028774038986557247[12] = 0;
   out_7028774038986557247[13] = 0;
   out_7028774038986557247[14] = 0;
   out_7028774038986557247[15] = 0;
   out_7028774038986557247[16] = 0;
   out_7028774038986557247[17] = 0;
   out_7028774038986557247[18] = 0;
   out_7028774038986557247[19] = 0;
   out_7028774038986557247[20] = 1;
   out_7028774038986557247[21] = 0;
   out_7028774038986557247[22] = 0;
   out_7028774038986557247[23] = 0;
   out_7028774038986557247[24] = 0;
   out_7028774038986557247[25] = 0;
   out_7028774038986557247[26] = 0;
   out_7028774038986557247[27] = 0;
   out_7028774038986557247[28] = 0;
   out_7028774038986557247[29] = 0;
   out_7028774038986557247[30] = 1;
   out_7028774038986557247[31] = 0;
   out_7028774038986557247[32] = 0;
   out_7028774038986557247[33] = 0;
   out_7028774038986557247[34] = 0;
   out_7028774038986557247[35] = 0;
   out_7028774038986557247[36] = 0;
   out_7028774038986557247[37] = 0;
   out_7028774038986557247[38] = 0;
   out_7028774038986557247[39] = 0;
   out_7028774038986557247[40] = 1;
   out_7028774038986557247[41] = 0;
   out_7028774038986557247[42] = 0;
   out_7028774038986557247[43] = 0;
   out_7028774038986557247[44] = 0;
   out_7028774038986557247[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_7028774038986557247[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_7028774038986557247[47] = -dt*stiffness_front*state[0]/state[1];
   out_7028774038986557247[48] = -dt*stiffness_front*state[0]/state[1];
   out_7028774038986557247[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_7028774038986557247[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_7028774038986557247[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_7028774038986557247[52] = dt*stiffness_front*state[0]/state[1];
   out_7028774038986557247[53] = -9.8100000000000005*dt;
   out_7028774038986557247[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_7028774038986557247[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_7028774038986557247[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7028774038986557247[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7028774038986557247[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_7028774038986557247[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_7028774038986557247[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_7028774038986557247[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7028774038986557247[62] = 0;
   out_7028774038986557247[63] = 0;
   out_7028774038986557247[64] = 0;
   out_7028774038986557247[65] = 0;
   out_7028774038986557247[66] = 0;
   out_7028774038986557247[67] = 0;
   out_7028774038986557247[68] = 0;
   out_7028774038986557247[69] = 0;
   out_7028774038986557247[70] = 1;
   out_7028774038986557247[71] = 0;
   out_7028774038986557247[72] = 0;
   out_7028774038986557247[73] = 0;
   out_7028774038986557247[74] = 0;
   out_7028774038986557247[75] = 0;
   out_7028774038986557247[76] = 0;
   out_7028774038986557247[77] = 0;
   out_7028774038986557247[78] = 0;
   out_7028774038986557247[79] = 0;
   out_7028774038986557247[80] = 1;
}
void h_25(double *state, double *unused, double *out_845703739853696741) {
   out_845703739853696741[0] = state[6];
}
void H_25(double *state, double *unused, double *out_2122647897297429454) {
   out_2122647897297429454[0] = 0;
   out_2122647897297429454[1] = 0;
   out_2122647897297429454[2] = 0;
   out_2122647897297429454[3] = 0;
   out_2122647897297429454[4] = 0;
   out_2122647897297429454[5] = 0;
   out_2122647897297429454[6] = 1;
   out_2122647897297429454[7] = 0;
   out_2122647897297429454[8] = 0;
}
void h_24(double *state, double *unused, double *out_8474421187277338056) {
   out_8474421187277338056[0] = state[4];
   out_8474421187277338056[1] = state[5];
}
void H_24(double *state, double *unused, double *out_4452923909294088647) {
   out_4452923909294088647[0] = 0;
   out_4452923909294088647[1] = 0;
   out_4452923909294088647[2] = 0;
   out_4452923909294088647[3] = 0;
   out_4452923909294088647[4] = 1;
   out_4452923909294088647[5] = 0;
   out_4452923909294088647[6] = 0;
   out_4452923909294088647[7] = 0;
   out_4452923909294088647[8] = 0;
   out_4452923909294088647[9] = 0;
   out_4452923909294088647[10] = 0;
   out_4452923909294088647[11] = 0;
   out_4452923909294088647[12] = 0;
   out_4452923909294088647[13] = 0;
   out_4452923909294088647[14] = 1;
   out_4452923909294088647[15] = 0;
   out_4452923909294088647[16] = 0;
   out_4452923909294088647[17] = 0;
}
void h_30(double *state, double *unused, double *out_2150689184980214419) {
   out_2150689184980214419[0] = state[4];
}
void H_30(double *state, double *unused, double *out_395685061209819173) {
   out_395685061209819173[0] = 0;
   out_395685061209819173[1] = 0;
   out_395685061209819173[2] = 0;
   out_395685061209819173[3] = 0;
   out_395685061209819173[4] = 1;
   out_395685061209819173[5] = 0;
   out_395685061209819173[6] = 0;
   out_395685061209819173[7] = 0;
   out_395685061209819173[8] = 0;
}
void h_26(double *state, double *unused, double *out_2274671730318017114) {
   out_2274671730318017114[0] = state[7];
}
void H_26(double *state, double *unused, double *out_5864151216171485678) {
   out_5864151216171485678[0] = 0;
   out_5864151216171485678[1] = 0;
   out_5864151216171485678[2] = 0;
   out_5864151216171485678[3] = 0;
   out_5864151216171485678[4] = 0;
   out_5864151216171485678[5] = 0;
   out_5864151216171485678[6] = 0;
   out_5864151216171485678[7] = 1;
   out_5864151216171485678[8] = 0;
}
void h_27(double *state, double *unused, double *out_4155969527807148904) {
   out_4155969527807148904[0] = state[3];
}
void H_27(double *state, double *unused, double *out_2619279132393762390) {
   out_2619279132393762390[0] = 0;
   out_2619279132393762390[1] = 0;
   out_2619279132393762390[2] = 0;
   out_2619279132393762390[3] = 1;
   out_2619279132393762390[4] = 0;
   out_2619279132393762390[5] = 0;
   out_2619279132393762390[6] = 0;
   out_2619279132393762390[7] = 0;
   out_2619279132393762390[8] = 0;
}
void h_29(double *state, double *unused, double *out_7793419056061171254) {
   out_7793419056061171254[0] = state[1];
}
void H_29(double *state, double *unused, double *out_905916405524211357) {
   out_905916405524211357[0] = 0;
   out_905916405524211357[1] = 1;
   out_905916405524211357[2] = 0;
   out_905916405524211357[3] = 0;
   out_905916405524211357[4] = 0;
   out_905916405524211357[5] = 0;
   out_905916405524211357[6] = 0;
   out_905916405524211357[7] = 0;
   out_905916405524211357[8] = 0;
}
void h_28(double *state, double *unused, double *out_1119183476362816219) {
   out_1119183476362816219[0] = state[0];
}
void H_28(double *state, double *unused, double *out_4176482611545319217) {
   out_4176482611545319217[0] = 1;
   out_4176482611545319217[1] = 0;
   out_4176482611545319217[2] = 0;
   out_4176482611545319217[3] = 0;
   out_4176482611545319217[4] = 0;
   out_4176482611545319217[5] = 0;
   out_4176482611545319217[6] = 0;
   out_4176482611545319217[7] = 0;
   out_4176482611545319217[8] = 0;
}
void h_31(double *state, double *unused, double *out_8678309456129319727) {
   out_8678309456129319727[0] = state[8];
}
void H_31(double *state, double *unused, double *out_2092001935420469026) {
   out_2092001935420469026[0] = 0;
   out_2092001935420469026[1] = 0;
   out_2092001935420469026[2] = 0;
   out_2092001935420469026[3] = 0;
   out_2092001935420469026[4] = 0;
   out_2092001935420469026[5] = 0;
   out_2092001935420469026[6] = 0;
   out_2092001935420469026[7] = 0;
   out_2092001935420469026[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_4109978953798501281) {
  err_fun(nom_x, delta_x, out_4109978953798501281);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4381320712474257344) {
  inv_err_fun(nom_x, true_x, out_4381320712474257344);
}
void car_H_mod_fun(double *state, double *out_7026339722482094294) {
  H_mod_fun(state, out_7026339722482094294);
}
void car_f_fun(double *state, double dt, double *out_5225835444106455626) {
  f_fun(state,  dt, out_5225835444106455626);
}
void car_F_fun(double *state, double dt, double *out_7028774038986557247) {
  F_fun(state,  dt, out_7028774038986557247);
}
void car_h_25(double *state, double *unused, double *out_845703739853696741) {
  h_25(state, unused, out_845703739853696741);
}
void car_H_25(double *state, double *unused, double *out_2122647897297429454) {
  H_25(state, unused, out_2122647897297429454);
}
void car_h_24(double *state, double *unused, double *out_8474421187277338056) {
  h_24(state, unused, out_8474421187277338056);
}
void car_H_24(double *state, double *unused, double *out_4452923909294088647) {
  H_24(state, unused, out_4452923909294088647);
}
void car_h_30(double *state, double *unused, double *out_2150689184980214419) {
  h_30(state, unused, out_2150689184980214419);
}
void car_H_30(double *state, double *unused, double *out_395685061209819173) {
  H_30(state, unused, out_395685061209819173);
}
void car_h_26(double *state, double *unused, double *out_2274671730318017114) {
  h_26(state, unused, out_2274671730318017114);
}
void car_H_26(double *state, double *unused, double *out_5864151216171485678) {
  H_26(state, unused, out_5864151216171485678);
}
void car_h_27(double *state, double *unused, double *out_4155969527807148904) {
  h_27(state, unused, out_4155969527807148904);
}
void car_H_27(double *state, double *unused, double *out_2619279132393762390) {
  H_27(state, unused, out_2619279132393762390);
}
void car_h_29(double *state, double *unused, double *out_7793419056061171254) {
  h_29(state, unused, out_7793419056061171254);
}
void car_H_29(double *state, double *unused, double *out_905916405524211357) {
  H_29(state, unused, out_905916405524211357);
}
void car_h_28(double *state, double *unused, double *out_1119183476362816219) {
  h_28(state, unused, out_1119183476362816219);
}
void car_H_28(double *state, double *unused, double *out_4176482611545319217) {
  H_28(state, unused, out_4176482611545319217);
}
void car_h_31(double *state, double *unused, double *out_8678309456129319727) {
  h_31(state, unused, out_8678309456129319727);
}
void car_H_31(double *state, double *unused, double *out_2092001935420469026) {
  H_31(state, unused, out_2092001935420469026);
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
