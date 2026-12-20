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
void err_fun(double *nom_x, double *delta_x, double *out_4087997684610396640) {
   out_4087997684610396640[0] = delta_x[0] + nom_x[0];
   out_4087997684610396640[1] = delta_x[1] + nom_x[1];
   out_4087997684610396640[2] = delta_x[2] + nom_x[2];
   out_4087997684610396640[3] = delta_x[3] + nom_x[3];
   out_4087997684610396640[4] = delta_x[4] + nom_x[4];
   out_4087997684610396640[5] = delta_x[5] + nom_x[5];
   out_4087997684610396640[6] = delta_x[6] + nom_x[6];
   out_4087997684610396640[7] = delta_x[7] + nom_x[7];
   out_4087997684610396640[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3897571495215218989) {
   out_3897571495215218989[0] = -nom_x[0] + true_x[0];
   out_3897571495215218989[1] = -nom_x[1] + true_x[1];
   out_3897571495215218989[2] = -nom_x[2] + true_x[2];
   out_3897571495215218989[3] = -nom_x[3] + true_x[3];
   out_3897571495215218989[4] = -nom_x[4] + true_x[4];
   out_3897571495215218989[5] = -nom_x[5] + true_x[5];
   out_3897571495215218989[6] = -nom_x[6] + true_x[6];
   out_3897571495215218989[7] = -nom_x[7] + true_x[7];
   out_3897571495215218989[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_9167373065519376339) {
   out_9167373065519376339[0] = 1.0;
   out_9167373065519376339[1] = 0.0;
   out_9167373065519376339[2] = 0.0;
   out_9167373065519376339[3] = 0.0;
   out_9167373065519376339[4] = 0.0;
   out_9167373065519376339[5] = 0.0;
   out_9167373065519376339[6] = 0.0;
   out_9167373065519376339[7] = 0.0;
   out_9167373065519376339[8] = 0.0;
   out_9167373065519376339[9] = 0.0;
   out_9167373065519376339[10] = 1.0;
   out_9167373065519376339[11] = 0.0;
   out_9167373065519376339[12] = 0.0;
   out_9167373065519376339[13] = 0.0;
   out_9167373065519376339[14] = 0.0;
   out_9167373065519376339[15] = 0.0;
   out_9167373065519376339[16] = 0.0;
   out_9167373065519376339[17] = 0.0;
   out_9167373065519376339[18] = 0.0;
   out_9167373065519376339[19] = 0.0;
   out_9167373065519376339[20] = 1.0;
   out_9167373065519376339[21] = 0.0;
   out_9167373065519376339[22] = 0.0;
   out_9167373065519376339[23] = 0.0;
   out_9167373065519376339[24] = 0.0;
   out_9167373065519376339[25] = 0.0;
   out_9167373065519376339[26] = 0.0;
   out_9167373065519376339[27] = 0.0;
   out_9167373065519376339[28] = 0.0;
   out_9167373065519376339[29] = 0.0;
   out_9167373065519376339[30] = 1.0;
   out_9167373065519376339[31] = 0.0;
   out_9167373065519376339[32] = 0.0;
   out_9167373065519376339[33] = 0.0;
   out_9167373065519376339[34] = 0.0;
   out_9167373065519376339[35] = 0.0;
   out_9167373065519376339[36] = 0.0;
   out_9167373065519376339[37] = 0.0;
   out_9167373065519376339[38] = 0.0;
   out_9167373065519376339[39] = 0.0;
   out_9167373065519376339[40] = 1.0;
   out_9167373065519376339[41] = 0.0;
   out_9167373065519376339[42] = 0.0;
   out_9167373065519376339[43] = 0.0;
   out_9167373065519376339[44] = 0.0;
   out_9167373065519376339[45] = 0.0;
   out_9167373065519376339[46] = 0.0;
   out_9167373065519376339[47] = 0.0;
   out_9167373065519376339[48] = 0.0;
   out_9167373065519376339[49] = 0.0;
   out_9167373065519376339[50] = 1.0;
   out_9167373065519376339[51] = 0.0;
   out_9167373065519376339[52] = 0.0;
   out_9167373065519376339[53] = 0.0;
   out_9167373065519376339[54] = 0.0;
   out_9167373065519376339[55] = 0.0;
   out_9167373065519376339[56] = 0.0;
   out_9167373065519376339[57] = 0.0;
   out_9167373065519376339[58] = 0.0;
   out_9167373065519376339[59] = 0.0;
   out_9167373065519376339[60] = 1.0;
   out_9167373065519376339[61] = 0.0;
   out_9167373065519376339[62] = 0.0;
   out_9167373065519376339[63] = 0.0;
   out_9167373065519376339[64] = 0.0;
   out_9167373065519376339[65] = 0.0;
   out_9167373065519376339[66] = 0.0;
   out_9167373065519376339[67] = 0.0;
   out_9167373065519376339[68] = 0.0;
   out_9167373065519376339[69] = 0.0;
   out_9167373065519376339[70] = 1.0;
   out_9167373065519376339[71] = 0.0;
   out_9167373065519376339[72] = 0.0;
   out_9167373065519376339[73] = 0.0;
   out_9167373065519376339[74] = 0.0;
   out_9167373065519376339[75] = 0.0;
   out_9167373065519376339[76] = 0.0;
   out_9167373065519376339[77] = 0.0;
   out_9167373065519376339[78] = 0.0;
   out_9167373065519376339[79] = 0.0;
   out_9167373065519376339[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_6085217858131918703) {
   out_6085217858131918703[0] = state[0];
   out_6085217858131918703[1] = state[1];
   out_6085217858131918703[2] = state[2];
   out_6085217858131918703[3] = state[3];
   out_6085217858131918703[4] = state[4];
   out_6085217858131918703[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_6085217858131918703[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_6085217858131918703[7] = state[7];
   out_6085217858131918703[8] = state[8];
}
void F_fun(double *state, double dt, double *out_2935777416739098760) {
   out_2935777416739098760[0] = 1;
   out_2935777416739098760[1] = 0;
   out_2935777416739098760[2] = 0;
   out_2935777416739098760[3] = 0;
   out_2935777416739098760[4] = 0;
   out_2935777416739098760[5] = 0;
   out_2935777416739098760[6] = 0;
   out_2935777416739098760[7] = 0;
   out_2935777416739098760[8] = 0;
   out_2935777416739098760[9] = 0;
   out_2935777416739098760[10] = 1;
   out_2935777416739098760[11] = 0;
   out_2935777416739098760[12] = 0;
   out_2935777416739098760[13] = 0;
   out_2935777416739098760[14] = 0;
   out_2935777416739098760[15] = 0;
   out_2935777416739098760[16] = 0;
   out_2935777416739098760[17] = 0;
   out_2935777416739098760[18] = 0;
   out_2935777416739098760[19] = 0;
   out_2935777416739098760[20] = 1;
   out_2935777416739098760[21] = 0;
   out_2935777416739098760[22] = 0;
   out_2935777416739098760[23] = 0;
   out_2935777416739098760[24] = 0;
   out_2935777416739098760[25] = 0;
   out_2935777416739098760[26] = 0;
   out_2935777416739098760[27] = 0;
   out_2935777416739098760[28] = 0;
   out_2935777416739098760[29] = 0;
   out_2935777416739098760[30] = 1;
   out_2935777416739098760[31] = 0;
   out_2935777416739098760[32] = 0;
   out_2935777416739098760[33] = 0;
   out_2935777416739098760[34] = 0;
   out_2935777416739098760[35] = 0;
   out_2935777416739098760[36] = 0;
   out_2935777416739098760[37] = 0;
   out_2935777416739098760[38] = 0;
   out_2935777416739098760[39] = 0;
   out_2935777416739098760[40] = 1;
   out_2935777416739098760[41] = 0;
   out_2935777416739098760[42] = 0;
   out_2935777416739098760[43] = 0;
   out_2935777416739098760[44] = 0;
   out_2935777416739098760[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_2935777416739098760[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_2935777416739098760[47] = -dt*stiffness_front*state[0]/state[1];
   out_2935777416739098760[48] = -dt*stiffness_front*state[0]/state[1];
   out_2935777416739098760[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_2935777416739098760[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_2935777416739098760[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_2935777416739098760[52] = dt*stiffness_front*state[0]/state[1];
   out_2935777416739098760[53] = -9.8100000000000005*dt;
   out_2935777416739098760[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_2935777416739098760[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_2935777416739098760[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2935777416739098760[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2935777416739098760[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_2935777416739098760[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_2935777416739098760[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_2935777416739098760[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2935777416739098760[62] = 0;
   out_2935777416739098760[63] = 0;
   out_2935777416739098760[64] = 0;
   out_2935777416739098760[65] = 0;
   out_2935777416739098760[66] = 0;
   out_2935777416739098760[67] = 0;
   out_2935777416739098760[68] = 0;
   out_2935777416739098760[69] = 0;
   out_2935777416739098760[70] = 1;
   out_2935777416739098760[71] = 0;
   out_2935777416739098760[72] = 0;
   out_2935777416739098760[73] = 0;
   out_2935777416739098760[74] = 0;
   out_2935777416739098760[75] = 0;
   out_2935777416739098760[76] = 0;
   out_2935777416739098760[77] = 0;
   out_2935777416739098760[78] = 0;
   out_2935777416739098760[79] = 0;
   out_2935777416739098760[80] = 1;
}
void h_25(double *state, double *unused, double *out_1427024782948192071) {
   out_1427024782948192071[0] = state[6];
}
void H_25(double *state, double *unused, double *out_25815160392860898) {
   out_25815160392860898[0] = 0;
   out_25815160392860898[1] = 0;
   out_25815160392860898[2] = 0;
   out_25815160392860898[3] = 0;
   out_25815160392860898[4] = 0;
   out_25815160392860898[5] = 0;
   out_25815160392860898[6] = 1;
   out_25815160392860898[7] = 0;
   out_25815160392860898[8] = 0;
}
void h_24(double *state, double *unused, double *out_860815201921624844) {
   out_860815201921624844[0] = state[4];
   out_860815201921624844[1] = state[5];
}
void H_24(double *state, double *unused, double *out_2199892623586007664) {
   out_2199892623586007664[0] = 0;
   out_2199892623586007664[1] = 0;
   out_2199892623586007664[2] = 0;
   out_2199892623586007664[3] = 0;
   out_2199892623586007664[4] = 1;
   out_2199892623586007664[5] = 0;
   out_2199892623586007664[6] = 0;
   out_2199892623586007664[7] = 0;
   out_2199892623586007664[8] = 0;
   out_2199892623586007664[9] = 0;
   out_2199892623586007664[10] = 0;
   out_2199892623586007664[11] = 0;
   out_2199892623586007664[12] = 0;
   out_2199892623586007664[13] = 0;
   out_2199892623586007664[14] = 1;
   out_2199892623586007664[15] = 0;
   out_2199892623586007664[16] = 0;
   out_2199892623586007664[17] = 0;
}
void h_30(double *state, double *unused, double *out_3624594157411093763) {
   out_3624594157411093763[0] = state[4];
}
void H_30(double *state, double *unused, double *out_6890875181098755857) {
   out_6890875181098755857[0] = 0;
   out_6890875181098755857[1] = 0;
   out_6890875181098755857[2] = 0;
   out_6890875181098755857[3] = 0;
   out_6890875181098755857[4] = 1;
   out_6890875181098755857[5] = 0;
   out_6890875181098755857[6] = 0;
   out_6890875181098755857[7] = 0;
   out_6890875181098755857[8] = 0;
}
void h_26(double *state, double *unused, double *out_3378168546381972016) {
   out_3378168546381972016[0] = state[7];
}
void H_26(double *state, double *unused, double *out_3767318479266917122) {
   out_3767318479266917122[0] = 0;
   out_3767318479266917122[1] = 0;
   out_3767318479266917122[2] = 0;
   out_3767318479266917122[3] = 0;
   out_3767318479266917122[4] = 0;
   out_3767318479266917122[5] = 0;
   out_3767318479266917122[6] = 0;
   out_3767318479266917122[7] = 1;
   out_3767318479266917122[8] = 0;
}
void h_27(double *state, double *unused, double *out_4843298072597262087) {
   out_4843298072597262087[0] = state[3];
}
void H_27(double *state, double *unused, double *out_4716111869298330946) {
   out_4716111869298330946[0] = 0;
   out_4716111869298330946[1] = 0;
   out_4716111869298330946[2] = 0;
   out_4716111869298330946[3] = 1;
   out_4716111869298330946[4] = 0;
   out_4716111869298330946[5] = 0;
   out_4716111869298330946[6] = 0;
   out_4716111869298330946[7] = 0;
   out_4716111869298330946[8] = 0;
}
void h_29(double *state, double *unused, double *out_4568104010312756198) {
   out_4568104010312756198[0] = state[1];
}
void H_29(double *state, double *unused, double *out_7401106525413148041) {
   out_7401106525413148041[0] = 0;
   out_7401106525413148041[1] = 1;
   out_7401106525413148041[2] = 0;
   out_7401106525413148041[3] = 0;
   out_7401106525413148041[4] = 0;
   out_7401106525413148041[5] = 0;
   out_7401106525413148041[6] = 0;
   out_7401106525413148041[7] = 0;
   out_7401106525413148041[8] = 0;
}
void h_28(double *state, double *unused, double *out_158375195063583558) {
   out_158375195063583558[0] = state[0];
}
void H_28(double *state, double *unused, double *out_2318707508343617467) {
   out_2318707508343617467[0] = 1;
   out_2318707508343617467[1] = 0;
   out_2318707508343617467[2] = 0;
   out_2318707508343617467[3] = 0;
   out_2318707508343617467[4] = 0;
   out_2318707508343617467[5] = 0;
   out_2318707508343617467[6] = 0;
   out_2318707508343617467[7] = 0;
   out_2318707508343617467[8] = 0;
}
void h_31(double *state, double *unused, double *out_8394339947629224565) {
   out_8394339947629224565[0] = state[8];
}
void H_31(double *state, double *unused, double *out_4830801484099530) {
   out_4830801484099530[0] = 0;
   out_4830801484099530[1] = 0;
   out_4830801484099530[2] = 0;
   out_4830801484099530[3] = 0;
   out_4830801484099530[4] = 0;
   out_4830801484099530[5] = 0;
   out_4830801484099530[6] = 0;
   out_4830801484099530[7] = 0;
   out_4830801484099530[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_4087997684610396640) {
  err_fun(nom_x, delta_x, out_4087997684610396640);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3897571495215218989) {
  inv_err_fun(nom_x, true_x, out_3897571495215218989);
}
void car_H_mod_fun(double *state, double *out_9167373065519376339) {
  H_mod_fun(state, out_9167373065519376339);
}
void car_f_fun(double *state, double dt, double *out_6085217858131918703) {
  f_fun(state,  dt, out_6085217858131918703);
}
void car_F_fun(double *state, double dt, double *out_2935777416739098760) {
  F_fun(state,  dt, out_2935777416739098760);
}
void car_h_25(double *state, double *unused, double *out_1427024782948192071) {
  h_25(state, unused, out_1427024782948192071);
}
void car_H_25(double *state, double *unused, double *out_25815160392860898) {
  H_25(state, unused, out_25815160392860898);
}
void car_h_24(double *state, double *unused, double *out_860815201921624844) {
  h_24(state, unused, out_860815201921624844);
}
void car_H_24(double *state, double *unused, double *out_2199892623586007664) {
  H_24(state, unused, out_2199892623586007664);
}
void car_h_30(double *state, double *unused, double *out_3624594157411093763) {
  h_30(state, unused, out_3624594157411093763);
}
void car_H_30(double *state, double *unused, double *out_6890875181098755857) {
  H_30(state, unused, out_6890875181098755857);
}
void car_h_26(double *state, double *unused, double *out_3378168546381972016) {
  h_26(state, unused, out_3378168546381972016);
}
void car_H_26(double *state, double *unused, double *out_3767318479266917122) {
  H_26(state, unused, out_3767318479266917122);
}
void car_h_27(double *state, double *unused, double *out_4843298072597262087) {
  h_27(state, unused, out_4843298072597262087);
}
void car_H_27(double *state, double *unused, double *out_4716111869298330946) {
  H_27(state, unused, out_4716111869298330946);
}
void car_h_29(double *state, double *unused, double *out_4568104010312756198) {
  h_29(state, unused, out_4568104010312756198);
}
void car_H_29(double *state, double *unused, double *out_7401106525413148041) {
  H_29(state, unused, out_7401106525413148041);
}
void car_h_28(double *state, double *unused, double *out_158375195063583558) {
  h_28(state, unused, out_158375195063583558);
}
void car_H_28(double *state, double *unused, double *out_2318707508343617467) {
  H_28(state, unused, out_2318707508343617467);
}
void car_h_31(double *state, double *unused, double *out_8394339947629224565) {
  h_31(state, unused, out_8394339947629224565);
}
void car_H_31(double *state, double *unused, double *out_4830801484099530) {
  H_31(state, unused, out_4830801484099530);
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
