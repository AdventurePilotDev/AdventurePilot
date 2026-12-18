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
void err_fun(double *nom_x, double *delta_x, double *out_3655580563655407408) {
   out_3655580563655407408[0] = delta_x[0] + nom_x[0];
   out_3655580563655407408[1] = delta_x[1] + nom_x[1];
   out_3655580563655407408[2] = delta_x[2] + nom_x[2];
   out_3655580563655407408[3] = delta_x[3] + nom_x[3];
   out_3655580563655407408[4] = delta_x[4] + nom_x[4];
   out_3655580563655407408[5] = delta_x[5] + nom_x[5];
   out_3655580563655407408[6] = delta_x[6] + nom_x[6];
   out_3655580563655407408[7] = delta_x[7] + nom_x[7];
   out_3655580563655407408[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6009145931012219320) {
   out_6009145931012219320[0] = -nom_x[0] + true_x[0];
   out_6009145931012219320[1] = -nom_x[1] + true_x[1];
   out_6009145931012219320[2] = -nom_x[2] + true_x[2];
   out_6009145931012219320[3] = -nom_x[3] + true_x[3];
   out_6009145931012219320[4] = -nom_x[4] + true_x[4];
   out_6009145931012219320[5] = -nom_x[5] + true_x[5];
   out_6009145931012219320[6] = -nom_x[6] + true_x[6];
   out_6009145931012219320[7] = -nom_x[7] + true_x[7];
   out_6009145931012219320[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_3308551508398075669) {
   out_3308551508398075669[0] = 1.0;
   out_3308551508398075669[1] = 0.0;
   out_3308551508398075669[2] = 0.0;
   out_3308551508398075669[3] = 0.0;
   out_3308551508398075669[4] = 0.0;
   out_3308551508398075669[5] = 0.0;
   out_3308551508398075669[6] = 0.0;
   out_3308551508398075669[7] = 0.0;
   out_3308551508398075669[8] = 0.0;
   out_3308551508398075669[9] = 0.0;
   out_3308551508398075669[10] = 1.0;
   out_3308551508398075669[11] = 0.0;
   out_3308551508398075669[12] = 0.0;
   out_3308551508398075669[13] = 0.0;
   out_3308551508398075669[14] = 0.0;
   out_3308551508398075669[15] = 0.0;
   out_3308551508398075669[16] = 0.0;
   out_3308551508398075669[17] = 0.0;
   out_3308551508398075669[18] = 0.0;
   out_3308551508398075669[19] = 0.0;
   out_3308551508398075669[20] = 1.0;
   out_3308551508398075669[21] = 0.0;
   out_3308551508398075669[22] = 0.0;
   out_3308551508398075669[23] = 0.0;
   out_3308551508398075669[24] = 0.0;
   out_3308551508398075669[25] = 0.0;
   out_3308551508398075669[26] = 0.0;
   out_3308551508398075669[27] = 0.0;
   out_3308551508398075669[28] = 0.0;
   out_3308551508398075669[29] = 0.0;
   out_3308551508398075669[30] = 1.0;
   out_3308551508398075669[31] = 0.0;
   out_3308551508398075669[32] = 0.0;
   out_3308551508398075669[33] = 0.0;
   out_3308551508398075669[34] = 0.0;
   out_3308551508398075669[35] = 0.0;
   out_3308551508398075669[36] = 0.0;
   out_3308551508398075669[37] = 0.0;
   out_3308551508398075669[38] = 0.0;
   out_3308551508398075669[39] = 0.0;
   out_3308551508398075669[40] = 1.0;
   out_3308551508398075669[41] = 0.0;
   out_3308551508398075669[42] = 0.0;
   out_3308551508398075669[43] = 0.0;
   out_3308551508398075669[44] = 0.0;
   out_3308551508398075669[45] = 0.0;
   out_3308551508398075669[46] = 0.0;
   out_3308551508398075669[47] = 0.0;
   out_3308551508398075669[48] = 0.0;
   out_3308551508398075669[49] = 0.0;
   out_3308551508398075669[50] = 1.0;
   out_3308551508398075669[51] = 0.0;
   out_3308551508398075669[52] = 0.0;
   out_3308551508398075669[53] = 0.0;
   out_3308551508398075669[54] = 0.0;
   out_3308551508398075669[55] = 0.0;
   out_3308551508398075669[56] = 0.0;
   out_3308551508398075669[57] = 0.0;
   out_3308551508398075669[58] = 0.0;
   out_3308551508398075669[59] = 0.0;
   out_3308551508398075669[60] = 1.0;
   out_3308551508398075669[61] = 0.0;
   out_3308551508398075669[62] = 0.0;
   out_3308551508398075669[63] = 0.0;
   out_3308551508398075669[64] = 0.0;
   out_3308551508398075669[65] = 0.0;
   out_3308551508398075669[66] = 0.0;
   out_3308551508398075669[67] = 0.0;
   out_3308551508398075669[68] = 0.0;
   out_3308551508398075669[69] = 0.0;
   out_3308551508398075669[70] = 1.0;
   out_3308551508398075669[71] = 0.0;
   out_3308551508398075669[72] = 0.0;
   out_3308551508398075669[73] = 0.0;
   out_3308551508398075669[74] = 0.0;
   out_3308551508398075669[75] = 0.0;
   out_3308551508398075669[76] = 0.0;
   out_3308551508398075669[77] = 0.0;
   out_3308551508398075669[78] = 0.0;
   out_3308551508398075669[79] = 0.0;
   out_3308551508398075669[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_6207238596919810383) {
   out_6207238596919810383[0] = state[0];
   out_6207238596919810383[1] = state[1];
   out_6207238596919810383[2] = state[2];
   out_6207238596919810383[3] = state[3];
   out_6207238596919810383[4] = state[4];
   out_6207238596919810383[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_6207238596919810383[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_6207238596919810383[7] = state[7];
   out_6207238596919810383[8] = state[8];
}
void F_fun(double *state, double dt, double *out_7411675638642458135) {
   out_7411675638642458135[0] = 1;
   out_7411675638642458135[1] = 0;
   out_7411675638642458135[2] = 0;
   out_7411675638642458135[3] = 0;
   out_7411675638642458135[4] = 0;
   out_7411675638642458135[5] = 0;
   out_7411675638642458135[6] = 0;
   out_7411675638642458135[7] = 0;
   out_7411675638642458135[8] = 0;
   out_7411675638642458135[9] = 0;
   out_7411675638642458135[10] = 1;
   out_7411675638642458135[11] = 0;
   out_7411675638642458135[12] = 0;
   out_7411675638642458135[13] = 0;
   out_7411675638642458135[14] = 0;
   out_7411675638642458135[15] = 0;
   out_7411675638642458135[16] = 0;
   out_7411675638642458135[17] = 0;
   out_7411675638642458135[18] = 0;
   out_7411675638642458135[19] = 0;
   out_7411675638642458135[20] = 1;
   out_7411675638642458135[21] = 0;
   out_7411675638642458135[22] = 0;
   out_7411675638642458135[23] = 0;
   out_7411675638642458135[24] = 0;
   out_7411675638642458135[25] = 0;
   out_7411675638642458135[26] = 0;
   out_7411675638642458135[27] = 0;
   out_7411675638642458135[28] = 0;
   out_7411675638642458135[29] = 0;
   out_7411675638642458135[30] = 1;
   out_7411675638642458135[31] = 0;
   out_7411675638642458135[32] = 0;
   out_7411675638642458135[33] = 0;
   out_7411675638642458135[34] = 0;
   out_7411675638642458135[35] = 0;
   out_7411675638642458135[36] = 0;
   out_7411675638642458135[37] = 0;
   out_7411675638642458135[38] = 0;
   out_7411675638642458135[39] = 0;
   out_7411675638642458135[40] = 1;
   out_7411675638642458135[41] = 0;
   out_7411675638642458135[42] = 0;
   out_7411675638642458135[43] = 0;
   out_7411675638642458135[44] = 0;
   out_7411675638642458135[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_7411675638642458135[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_7411675638642458135[47] = -dt*stiffness_front*state[0]/state[1];
   out_7411675638642458135[48] = -dt*stiffness_front*state[0]/state[1];
   out_7411675638642458135[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_7411675638642458135[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_7411675638642458135[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_7411675638642458135[52] = dt*stiffness_front*state[0]/state[1];
   out_7411675638642458135[53] = -9.8100000000000005*dt;
   out_7411675638642458135[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_7411675638642458135[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_7411675638642458135[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7411675638642458135[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7411675638642458135[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_7411675638642458135[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_7411675638642458135[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_7411675638642458135[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7411675638642458135[62] = 0;
   out_7411675638642458135[63] = 0;
   out_7411675638642458135[64] = 0;
   out_7411675638642458135[65] = 0;
   out_7411675638642458135[66] = 0;
   out_7411675638642458135[67] = 0;
   out_7411675638642458135[68] = 0;
   out_7411675638642458135[69] = 0;
   out_7411675638642458135[70] = 1;
   out_7411675638642458135[71] = 0;
   out_7411675638642458135[72] = 0;
   out_7411675638642458135[73] = 0;
   out_7411675638642458135[74] = 0;
   out_7411675638642458135[75] = 0;
   out_7411675638642458135[76] = 0;
   out_7411675638642458135[77] = 0;
   out_7411675638642458135[78] = 0;
   out_7411675638642458135[79] = 0;
   out_7411675638642458135[80] = 1;
}
void h_25(double *state, double *unused, double *out_5847530488082734964) {
   out_5847530488082734964[0] = state[6];
}
void H_25(double *state, double *unused, double *out_5945004339399238710) {
   out_5945004339399238710[0] = 0;
   out_5945004339399238710[1] = 0;
   out_5945004339399238710[2] = 0;
   out_5945004339399238710[3] = 0;
   out_5945004339399238710[4] = 0;
   out_5945004339399238710[5] = 0;
   out_5945004339399238710[6] = 1;
   out_5945004339399238710[7] = 0;
   out_5945004339399238710[8] = 0;
}
void h_24(double *state, double *unused, double *out_2806022998727379782) {
   out_2806022998727379782[0] = state[4];
   out_2806022998727379782[1] = state[5];
}
void H_24(double *state, double *unused, double *out_3772354740393739144) {
   out_3772354740393739144[0] = 0;
   out_3772354740393739144[1] = 0;
   out_3772354740393739144[2] = 0;
   out_3772354740393739144[3] = 0;
   out_3772354740393739144[4] = 1;
   out_3772354740393739144[5] = 0;
   out_3772354740393739144[6] = 0;
   out_3772354740393739144[7] = 0;
   out_3772354740393739144[8] = 0;
   out_3772354740393739144[9] = 0;
   out_3772354740393739144[10] = 0;
   out_3772354740393739144[11] = 0;
   out_3772354740393739144[12] = 0;
   out_3772354740393739144[13] = 0;
   out_3772354740393739144[14] = 1;
   out_3772354740393739144[15] = 0;
   out_3772354740393739144[16] = 0;
   out_3772354740393739144[17] = 0;
}
void h_30(double *state, double *unused, double *out_1173979042813860947) {
   out_1173979042813860947[0] = state[4];
}
void H_30(double *state, double *unused, double *out_8463337297906487337) {
   out_8463337297906487337[0] = 0;
   out_8463337297906487337[1] = 0;
   out_8463337297906487337[2] = 0;
   out_8463337297906487337[3] = 0;
   out_8463337297906487337[4] = 1;
   out_8463337297906487337[5] = 0;
   out_8463337297906487337[6] = 0;
   out_8463337297906487337[7] = 0;
   out_8463337297906487337[8] = 0;
}
void h_26(double *state, double *unused, double *out_230469189912198512) {
   out_230469189912198512[0] = state[7];
}
void H_26(double *state, double *unused, double *out_2203501020525182486) {
   out_2203501020525182486[0] = 0;
   out_2203501020525182486[1] = 0;
   out_2203501020525182486[2] = 0;
   out_2203501020525182486[3] = 0;
   out_2203501020525182486[4] = 0;
   out_2203501020525182486[5] = 0;
   out_2203501020525182486[6] = 0;
   out_2203501020525182486[7] = 1;
   out_2203501020525182486[8] = 0;
}
void h_27(double *state, double *unused, double *out_8451935808891432615) {
   out_8451935808891432615[0] = state[3];
}
void H_27(double *state, double *unused, double *out_6288573986106062426) {
   out_6288573986106062426[0] = 0;
   out_6288573986106062426[1] = 0;
   out_6288573986106062426[2] = 0;
   out_6288573986106062426[3] = 1;
   out_6288573986106062426[4] = 0;
   out_6288573986106062426[5] = 0;
   out_6288573986106062426[6] = 0;
   out_6288573986106062426[7] = 0;
   out_6288573986106062426[8] = 0;
}
void h_29(double *state, double *unused, double *out_8609122477242561760) {
   out_8609122477242561760[0] = state[1];
}
void H_29(double *state, double *unused, double *out_8973568642220879521) {
   out_8973568642220879521[0] = 0;
   out_8973568642220879521[1] = 1;
   out_8973568642220879521[2] = 0;
   out_8973568642220879521[3] = 0;
   out_8973568642220879521[4] = 0;
   out_8973568642220879521[5] = 0;
   out_8973568642220879521[6] = 0;
   out_8973568642220879521[7] = 0;
   out_8973568642220879521[8] = 0;
}
void h_28(double *state, double *unused, double *out_3450262541230586970) {
   out_3450262541230586970[0] = state[0];
}
void H_28(double *state, double *unused, double *out_3891169625151348947) {
   out_3891169625151348947[0] = 1;
   out_3891169625151348947[1] = 0;
   out_3891169625151348947[2] = 0;
   out_3891169625151348947[3] = 0;
   out_3891169625151348947[4] = 0;
   out_3891169625151348947[5] = 0;
   out_3891169625151348947[6] = 0;
   out_3891169625151348947[7] = 0;
   out_3891169625151348947[8] = 0;
}
void h_31(double *state, double *unused, double *out_6443766389786156523) {
   out_6443766389786156523[0] = state[8];
}
void H_31(double *state, double *unused, double *out_1577292918291831010) {
   out_1577292918291831010[0] = 0;
   out_1577292918291831010[1] = 0;
   out_1577292918291831010[2] = 0;
   out_1577292918291831010[3] = 0;
   out_1577292918291831010[4] = 0;
   out_1577292918291831010[5] = 0;
   out_1577292918291831010[6] = 0;
   out_1577292918291831010[7] = 0;
   out_1577292918291831010[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_3655580563655407408) {
  err_fun(nom_x, delta_x, out_3655580563655407408);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6009145931012219320) {
  inv_err_fun(nom_x, true_x, out_6009145931012219320);
}
void car_H_mod_fun(double *state, double *out_3308551508398075669) {
  H_mod_fun(state, out_3308551508398075669);
}
void car_f_fun(double *state, double dt, double *out_6207238596919810383) {
  f_fun(state,  dt, out_6207238596919810383);
}
void car_F_fun(double *state, double dt, double *out_7411675638642458135) {
  F_fun(state,  dt, out_7411675638642458135);
}
void car_h_25(double *state, double *unused, double *out_5847530488082734964) {
  h_25(state, unused, out_5847530488082734964);
}
void car_H_25(double *state, double *unused, double *out_5945004339399238710) {
  H_25(state, unused, out_5945004339399238710);
}
void car_h_24(double *state, double *unused, double *out_2806022998727379782) {
  h_24(state, unused, out_2806022998727379782);
}
void car_H_24(double *state, double *unused, double *out_3772354740393739144) {
  H_24(state, unused, out_3772354740393739144);
}
void car_h_30(double *state, double *unused, double *out_1173979042813860947) {
  h_30(state, unused, out_1173979042813860947);
}
void car_H_30(double *state, double *unused, double *out_8463337297906487337) {
  H_30(state, unused, out_8463337297906487337);
}
void car_h_26(double *state, double *unused, double *out_230469189912198512) {
  h_26(state, unused, out_230469189912198512);
}
void car_H_26(double *state, double *unused, double *out_2203501020525182486) {
  H_26(state, unused, out_2203501020525182486);
}
void car_h_27(double *state, double *unused, double *out_8451935808891432615) {
  h_27(state, unused, out_8451935808891432615);
}
void car_H_27(double *state, double *unused, double *out_6288573986106062426) {
  H_27(state, unused, out_6288573986106062426);
}
void car_h_29(double *state, double *unused, double *out_8609122477242561760) {
  h_29(state, unused, out_8609122477242561760);
}
void car_H_29(double *state, double *unused, double *out_8973568642220879521) {
  H_29(state, unused, out_8973568642220879521);
}
void car_h_28(double *state, double *unused, double *out_3450262541230586970) {
  h_28(state, unused, out_3450262541230586970);
}
void car_H_28(double *state, double *unused, double *out_3891169625151348947) {
  H_28(state, unused, out_3891169625151348947);
}
void car_h_31(double *state, double *unused, double *out_6443766389786156523) {
  h_31(state, unused, out_6443766389786156523);
}
void car_H_31(double *state, double *unused, double *out_1577292918291831010) {
  H_31(state, unused, out_1577292918291831010);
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
