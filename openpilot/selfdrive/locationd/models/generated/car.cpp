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
void err_fun(double *nom_x, double *delta_x, double *out_7779346626114611385) {
   out_7779346626114611385[0] = delta_x[0] + nom_x[0];
   out_7779346626114611385[1] = delta_x[1] + nom_x[1];
   out_7779346626114611385[2] = delta_x[2] + nom_x[2];
   out_7779346626114611385[3] = delta_x[3] + nom_x[3];
   out_7779346626114611385[4] = delta_x[4] + nom_x[4];
   out_7779346626114611385[5] = delta_x[5] + nom_x[5];
   out_7779346626114611385[6] = delta_x[6] + nom_x[6];
   out_7779346626114611385[7] = delta_x[7] + nom_x[7];
   out_7779346626114611385[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_2816837581369761396) {
   out_2816837581369761396[0] = -nom_x[0] + true_x[0];
   out_2816837581369761396[1] = -nom_x[1] + true_x[1];
   out_2816837581369761396[2] = -nom_x[2] + true_x[2];
   out_2816837581369761396[3] = -nom_x[3] + true_x[3];
   out_2816837581369761396[4] = -nom_x[4] + true_x[4];
   out_2816837581369761396[5] = -nom_x[5] + true_x[5];
   out_2816837581369761396[6] = -nom_x[6] + true_x[6];
   out_2816837581369761396[7] = -nom_x[7] + true_x[7];
   out_2816837581369761396[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_8020848912958740588) {
   out_8020848912958740588[0] = 1.0;
   out_8020848912958740588[1] = 0.0;
   out_8020848912958740588[2] = 0.0;
   out_8020848912958740588[3] = 0.0;
   out_8020848912958740588[4] = 0.0;
   out_8020848912958740588[5] = 0.0;
   out_8020848912958740588[6] = 0.0;
   out_8020848912958740588[7] = 0.0;
   out_8020848912958740588[8] = 0.0;
   out_8020848912958740588[9] = 0.0;
   out_8020848912958740588[10] = 1.0;
   out_8020848912958740588[11] = 0.0;
   out_8020848912958740588[12] = 0.0;
   out_8020848912958740588[13] = 0.0;
   out_8020848912958740588[14] = 0.0;
   out_8020848912958740588[15] = 0.0;
   out_8020848912958740588[16] = 0.0;
   out_8020848912958740588[17] = 0.0;
   out_8020848912958740588[18] = 0.0;
   out_8020848912958740588[19] = 0.0;
   out_8020848912958740588[20] = 1.0;
   out_8020848912958740588[21] = 0.0;
   out_8020848912958740588[22] = 0.0;
   out_8020848912958740588[23] = 0.0;
   out_8020848912958740588[24] = 0.0;
   out_8020848912958740588[25] = 0.0;
   out_8020848912958740588[26] = 0.0;
   out_8020848912958740588[27] = 0.0;
   out_8020848912958740588[28] = 0.0;
   out_8020848912958740588[29] = 0.0;
   out_8020848912958740588[30] = 1.0;
   out_8020848912958740588[31] = 0.0;
   out_8020848912958740588[32] = 0.0;
   out_8020848912958740588[33] = 0.0;
   out_8020848912958740588[34] = 0.0;
   out_8020848912958740588[35] = 0.0;
   out_8020848912958740588[36] = 0.0;
   out_8020848912958740588[37] = 0.0;
   out_8020848912958740588[38] = 0.0;
   out_8020848912958740588[39] = 0.0;
   out_8020848912958740588[40] = 1.0;
   out_8020848912958740588[41] = 0.0;
   out_8020848912958740588[42] = 0.0;
   out_8020848912958740588[43] = 0.0;
   out_8020848912958740588[44] = 0.0;
   out_8020848912958740588[45] = 0.0;
   out_8020848912958740588[46] = 0.0;
   out_8020848912958740588[47] = 0.0;
   out_8020848912958740588[48] = 0.0;
   out_8020848912958740588[49] = 0.0;
   out_8020848912958740588[50] = 1.0;
   out_8020848912958740588[51] = 0.0;
   out_8020848912958740588[52] = 0.0;
   out_8020848912958740588[53] = 0.0;
   out_8020848912958740588[54] = 0.0;
   out_8020848912958740588[55] = 0.0;
   out_8020848912958740588[56] = 0.0;
   out_8020848912958740588[57] = 0.0;
   out_8020848912958740588[58] = 0.0;
   out_8020848912958740588[59] = 0.0;
   out_8020848912958740588[60] = 1.0;
   out_8020848912958740588[61] = 0.0;
   out_8020848912958740588[62] = 0.0;
   out_8020848912958740588[63] = 0.0;
   out_8020848912958740588[64] = 0.0;
   out_8020848912958740588[65] = 0.0;
   out_8020848912958740588[66] = 0.0;
   out_8020848912958740588[67] = 0.0;
   out_8020848912958740588[68] = 0.0;
   out_8020848912958740588[69] = 0.0;
   out_8020848912958740588[70] = 1.0;
   out_8020848912958740588[71] = 0.0;
   out_8020848912958740588[72] = 0.0;
   out_8020848912958740588[73] = 0.0;
   out_8020848912958740588[74] = 0.0;
   out_8020848912958740588[75] = 0.0;
   out_8020848912958740588[76] = 0.0;
   out_8020848912958740588[77] = 0.0;
   out_8020848912958740588[78] = 0.0;
   out_8020848912958740588[79] = 0.0;
   out_8020848912958740588[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_7241568490625769396) {
   out_7241568490625769396[0] = state[0];
   out_7241568490625769396[1] = state[1];
   out_7241568490625769396[2] = state[2];
   out_7241568490625769396[3] = state[3];
   out_7241568490625769396[4] = state[4];
   out_7241568490625769396[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_7241568490625769396[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_7241568490625769396[7] = state[7];
   out_7241568490625769396[8] = state[8];
}
void F_fun(double *state, double dt, double *out_803198778182456057) {
   out_803198778182456057[0] = 1;
   out_803198778182456057[1] = 0;
   out_803198778182456057[2] = 0;
   out_803198778182456057[3] = 0;
   out_803198778182456057[4] = 0;
   out_803198778182456057[5] = 0;
   out_803198778182456057[6] = 0;
   out_803198778182456057[7] = 0;
   out_803198778182456057[8] = 0;
   out_803198778182456057[9] = 0;
   out_803198778182456057[10] = 1;
   out_803198778182456057[11] = 0;
   out_803198778182456057[12] = 0;
   out_803198778182456057[13] = 0;
   out_803198778182456057[14] = 0;
   out_803198778182456057[15] = 0;
   out_803198778182456057[16] = 0;
   out_803198778182456057[17] = 0;
   out_803198778182456057[18] = 0;
   out_803198778182456057[19] = 0;
   out_803198778182456057[20] = 1;
   out_803198778182456057[21] = 0;
   out_803198778182456057[22] = 0;
   out_803198778182456057[23] = 0;
   out_803198778182456057[24] = 0;
   out_803198778182456057[25] = 0;
   out_803198778182456057[26] = 0;
   out_803198778182456057[27] = 0;
   out_803198778182456057[28] = 0;
   out_803198778182456057[29] = 0;
   out_803198778182456057[30] = 1;
   out_803198778182456057[31] = 0;
   out_803198778182456057[32] = 0;
   out_803198778182456057[33] = 0;
   out_803198778182456057[34] = 0;
   out_803198778182456057[35] = 0;
   out_803198778182456057[36] = 0;
   out_803198778182456057[37] = 0;
   out_803198778182456057[38] = 0;
   out_803198778182456057[39] = 0;
   out_803198778182456057[40] = 1;
   out_803198778182456057[41] = 0;
   out_803198778182456057[42] = 0;
   out_803198778182456057[43] = 0;
   out_803198778182456057[44] = 0;
   out_803198778182456057[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_803198778182456057[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_803198778182456057[47] = -dt*stiffness_front*state[0]/state[1];
   out_803198778182456057[48] = -dt*stiffness_front*state[0]/state[1];
   out_803198778182456057[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_803198778182456057[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_803198778182456057[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_803198778182456057[52] = dt*stiffness_front*state[0]/state[1];
   out_803198778182456057[53] = -9.8100000000000005*dt;
   out_803198778182456057[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_803198778182456057[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_803198778182456057[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_803198778182456057[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_803198778182456057[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_803198778182456057[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_803198778182456057[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_803198778182456057[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_803198778182456057[62] = 0;
   out_803198778182456057[63] = 0;
   out_803198778182456057[64] = 0;
   out_803198778182456057[65] = 0;
   out_803198778182456057[66] = 0;
   out_803198778182456057[67] = 0;
   out_803198778182456057[68] = 0;
   out_803198778182456057[69] = 0;
   out_803198778182456057[70] = 1;
   out_803198778182456057[71] = 0;
   out_803198778182456057[72] = 0;
   out_803198778182456057[73] = 0;
   out_803198778182456057[74] = 0;
   out_803198778182456057[75] = 0;
   out_803198778182456057[76] = 0;
   out_803198778182456057[77] = 0;
   out_803198778182456057[78] = 0;
   out_803198778182456057[79] = 0;
   out_803198778182456057[80] = 1;
}
void h_25(double *state, double *unused, double *out_5857631353763802806) {
   out_5857631353763802806[0] = state[6];
}
void H_25(double *state, double *unused, double *out_3117157087774075748) {
   out_3117157087774075748[0] = 0;
   out_3117157087774075748[1] = 0;
   out_3117157087774075748[2] = 0;
   out_3117157087774075748[3] = 0;
   out_3117157087774075748[4] = 0;
   out_3117157087774075748[5] = 0;
   out_3117157087774075748[6] = 1;
   out_3117157087774075748[7] = 0;
   out_3117157087774075748[8] = 0;
}
void h_24(double *state, double *unused, double *out_169594617656825722) {
   out_169594617656825722[0] = state[4];
   out_169594617656825722[1] = state[5];
}
void H_24(double *state, double *unused, double *out_3458414718817442353) {
   out_3458414718817442353[0] = 0;
   out_3458414718817442353[1] = 0;
   out_3458414718817442353[2] = 0;
   out_3458414718817442353[3] = 0;
   out_3458414718817442353[4] = 1;
   out_3458414718817442353[5] = 0;
   out_3458414718817442353[6] = 0;
   out_3458414718817442353[7] = 0;
   out_3458414718817442353[8] = 0;
   out_3458414718817442353[9] = 0;
   out_3458414718817442353[10] = 0;
   out_3458414718817442353[11] = 0;
   out_3458414718817442353[12] = 0;
   out_3458414718817442353[13] = 0;
   out_3458414718817442353[14] = 1;
   out_3458414718817442353[15] = 0;
   out_3458414718817442353[16] = 0;
   out_3458414718817442353[17] = 0;
}
void h_30(double *state, double *unused, double *out_5700444685412673661) {
   out_5700444685412673661[0] = state[4];
}
void H_30(double *state, double *unused, double *out_598824129266827121) {
   out_598824129266827121[0] = 0;
   out_598824129266827121[1] = 0;
   out_598824129266827121[2] = 0;
   out_598824129266827121[3] = 0;
   out_598824129266827121[4] = 1;
   out_598824129266827121[5] = 0;
   out_598824129266827121[6] = 0;
   out_598824129266827121[7] = 0;
   out_598824129266827121[8] = 0;
}
void h_26(double *state, double *unused, double *out_698771417751828016) {
   out_698771417751828016[0] = state[7];
}
void H_26(double *state, double *unused, double *out_6858660406648131972) {
   out_6858660406648131972[0] = 0;
   out_6858660406648131972[1] = 0;
   out_6858660406648131972[2] = 0;
   out_6858660406648131972[3] = 0;
   out_6858660406648131972[4] = 0;
   out_6858660406648131972[5] = 0;
   out_6858660406648131972[6] = 0;
   out_6858660406648131972[7] = 1;
   out_6858660406648131972[8] = 0;
}
void h_27(double *state, double *unused, double *out_2820845302319470121) {
   out_2820845302319470121[0] = state[3];
}
void H_27(double *state, double *unused, double *out_5421259346717740729) {
   out_5421259346717740729[0] = 0;
   out_5421259346717740729[1] = 0;
   out_5421259346717740729[2] = 0;
   out_5421259346717740729[3] = 1;
   out_5421259346717740729[4] = 0;
   out_5421259346717740729[5] = 0;
   out_5421259346717740729[6] = 0;
   out_5421259346717740729[7] = 0;
   out_5421259346717740729[8] = 0;
}
void h_29(double *state, double *unused, double *out_3096039364603976010) {
   out_3096039364603976010[0] = state[1];
}
void H_29(double *state, double *unused, double *out_7134622073587291762) {
   out_7134622073587291762[0] = 0;
   out_7134622073587291762[1] = 1;
   out_7134622073587291762[2] = 0;
   out_7134622073587291762[3] = 0;
   out_7134622073587291762[4] = 0;
   out_7134622073587291762[5] = 0;
   out_7134622073587291762[6] = 0;
   out_7134622073587291762[7] = 0;
   out_7134622073587291762[8] = 0;
}
void h_28(double *state, double *unused, double *out_7976553598078747153) {
   out_7976553598078747153[0] = state[0];
}
void H_28(double *state, double *unused, double *out_5170991802021965511) {
   out_5170991802021965511[0] = 1;
   out_5170991802021965511[1] = 0;
   out_5170991802021965511[2] = 0;
   out_5170991802021965511[3] = 0;
   out_5170991802021965511[4] = 0;
   out_5170991802021965511[5] = 0;
   out_5170991802021965511[6] = 0;
   out_5170991802021965511[7] = 0;
   out_5170991802021965511[8] = 0;
}
void h_31(double *state, double *unused, double *out_5818277493595397874) {
   out_5818277493595397874[0] = state[8];
}
void H_31(double *state, double *unused, double *out_3086511125897115320) {
   out_3086511125897115320[0] = 0;
   out_3086511125897115320[1] = 0;
   out_3086511125897115320[2] = 0;
   out_3086511125897115320[3] = 0;
   out_3086511125897115320[4] = 0;
   out_3086511125897115320[5] = 0;
   out_3086511125897115320[6] = 0;
   out_3086511125897115320[7] = 0;
   out_3086511125897115320[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_7779346626114611385) {
  err_fun(nom_x, delta_x, out_7779346626114611385);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_2816837581369761396) {
  inv_err_fun(nom_x, true_x, out_2816837581369761396);
}
void car_H_mod_fun(double *state, double *out_8020848912958740588) {
  H_mod_fun(state, out_8020848912958740588);
}
void car_f_fun(double *state, double dt, double *out_7241568490625769396) {
  f_fun(state,  dt, out_7241568490625769396);
}
void car_F_fun(double *state, double dt, double *out_803198778182456057) {
  F_fun(state,  dt, out_803198778182456057);
}
void car_h_25(double *state, double *unused, double *out_5857631353763802806) {
  h_25(state, unused, out_5857631353763802806);
}
void car_H_25(double *state, double *unused, double *out_3117157087774075748) {
  H_25(state, unused, out_3117157087774075748);
}
void car_h_24(double *state, double *unused, double *out_169594617656825722) {
  h_24(state, unused, out_169594617656825722);
}
void car_H_24(double *state, double *unused, double *out_3458414718817442353) {
  H_24(state, unused, out_3458414718817442353);
}
void car_h_30(double *state, double *unused, double *out_5700444685412673661) {
  h_30(state, unused, out_5700444685412673661);
}
void car_H_30(double *state, double *unused, double *out_598824129266827121) {
  H_30(state, unused, out_598824129266827121);
}
void car_h_26(double *state, double *unused, double *out_698771417751828016) {
  h_26(state, unused, out_698771417751828016);
}
void car_H_26(double *state, double *unused, double *out_6858660406648131972) {
  H_26(state, unused, out_6858660406648131972);
}
void car_h_27(double *state, double *unused, double *out_2820845302319470121) {
  h_27(state, unused, out_2820845302319470121);
}
void car_H_27(double *state, double *unused, double *out_5421259346717740729) {
  H_27(state, unused, out_5421259346717740729);
}
void car_h_29(double *state, double *unused, double *out_3096039364603976010) {
  h_29(state, unused, out_3096039364603976010);
}
void car_H_29(double *state, double *unused, double *out_7134622073587291762) {
  H_29(state, unused, out_7134622073587291762);
}
void car_h_28(double *state, double *unused, double *out_7976553598078747153) {
  h_28(state, unused, out_7976553598078747153);
}
void car_H_28(double *state, double *unused, double *out_5170991802021965511) {
  H_28(state, unused, out_5170991802021965511);
}
void car_h_31(double *state, double *unused, double *out_5818277493595397874) {
  h_31(state, unused, out_5818277493595397874);
}
void car_H_31(double *state, double *unused, double *out_3086511125897115320) {
  H_31(state, unused, out_3086511125897115320);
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
