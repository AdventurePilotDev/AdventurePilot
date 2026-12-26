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
void err_fun(double *nom_x, double *delta_x, double *out_2382033069419083305) {
   out_2382033069419083305[0] = delta_x[0] + nom_x[0];
   out_2382033069419083305[1] = delta_x[1] + nom_x[1];
   out_2382033069419083305[2] = delta_x[2] + nom_x[2];
   out_2382033069419083305[3] = delta_x[3] + nom_x[3];
   out_2382033069419083305[4] = delta_x[4] + nom_x[4];
   out_2382033069419083305[5] = delta_x[5] + nom_x[5];
   out_2382033069419083305[6] = delta_x[6] + nom_x[6];
   out_2382033069419083305[7] = delta_x[7] + nom_x[7];
   out_2382033069419083305[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4546055804386870662) {
   out_4546055804386870662[0] = -nom_x[0] + true_x[0];
   out_4546055804386870662[1] = -nom_x[1] + true_x[1];
   out_4546055804386870662[2] = -nom_x[2] + true_x[2];
   out_4546055804386870662[3] = -nom_x[3] + true_x[3];
   out_4546055804386870662[4] = -nom_x[4] + true_x[4];
   out_4546055804386870662[5] = -nom_x[5] + true_x[5];
   out_4546055804386870662[6] = -nom_x[6] + true_x[6];
   out_4546055804386870662[7] = -nom_x[7] + true_x[7];
   out_4546055804386870662[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_1606459616913179557) {
   out_1606459616913179557[0] = 1.0;
   out_1606459616913179557[1] = 0.0;
   out_1606459616913179557[2] = 0.0;
   out_1606459616913179557[3] = 0.0;
   out_1606459616913179557[4] = 0.0;
   out_1606459616913179557[5] = 0.0;
   out_1606459616913179557[6] = 0.0;
   out_1606459616913179557[7] = 0.0;
   out_1606459616913179557[8] = 0.0;
   out_1606459616913179557[9] = 0.0;
   out_1606459616913179557[10] = 1.0;
   out_1606459616913179557[11] = 0.0;
   out_1606459616913179557[12] = 0.0;
   out_1606459616913179557[13] = 0.0;
   out_1606459616913179557[14] = 0.0;
   out_1606459616913179557[15] = 0.0;
   out_1606459616913179557[16] = 0.0;
   out_1606459616913179557[17] = 0.0;
   out_1606459616913179557[18] = 0.0;
   out_1606459616913179557[19] = 0.0;
   out_1606459616913179557[20] = 1.0;
   out_1606459616913179557[21] = 0.0;
   out_1606459616913179557[22] = 0.0;
   out_1606459616913179557[23] = 0.0;
   out_1606459616913179557[24] = 0.0;
   out_1606459616913179557[25] = 0.0;
   out_1606459616913179557[26] = 0.0;
   out_1606459616913179557[27] = 0.0;
   out_1606459616913179557[28] = 0.0;
   out_1606459616913179557[29] = 0.0;
   out_1606459616913179557[30] = 1.0;
   out_1606459616913179557[31] = 0.0;
   out_1606459616913179557[32] = 0.0;
   out_1606459616913179557[33] = 0.0;
   out_1606459616913179557[34] = 0.0;
   out_1606459616913179557[35] = 0.0;
   out_1606459616913179557[36] = 0.0;
   out_1606459616913179557[37] = 0.0;
   out_1606459616913179557[38] = 0.0;
   out_1606459616913179557[39] = 0.0;
   out_1606459616913179557[40] = 1.0;
   out_1606459616913179557[41] = 0.0;
   out_1606459616913179557[42] = 0.0;
   out_1606459616913179557[43] = 0.0;
   out_1606459616913179557[44] = 0.0;
   out_1606459616913179557[45] = 0.0;
   out_1606459616913179557[46] = 0.0;
   out_1606459616913179557[47] = 0.0;
   out_1606459616913179557[48] = 0.0;
   out_1606459616913179557[49] = 0.0;
   out_1606459616913179557[50] = 1.0;
   out_1606459616913179557[51] = 0.0;
   out_1606459616913179557[52] = 0.0;
   out_1606459616913179557[53] = 0.0;
   out_1606459616913179557[54] = 0.0;
   out_1606459616913179557[55] = 0.0;
   out_1606459616913179557[56] = 0.0;
   out_1606459616913179557[57] = 0.0;
   out_1606459616913179557[58] = 0.0;
   out_1606459616913179557[59] = 0.0;
   out_1606459616913179557[60] = 1.0;
   out_1606459616913179557[61] = 0.0;
   out_1606459616913179557[62] = 0.0;
   out_1606459616913179557[63] = 0.0;
   out_1606459616913179557[64] = 0.0;
   out_1606459616913179557[65] = 0.0;
   out_1606459616913179557[66] = 0.0;
   out_1606459616913179557[67] = 0.0;
   out_1606459616913179557[68] = 0.0;
   out_1606459616913179557[69] = 0.0;
   out_1606459616913179557[70] = 1.0;
   out_1606459616913179557[71] = 0.0;
   out_1606459616913179557[72] = 0.0;
   out_1606459616913179557[73] = 0.0;
   out_1606459616913179557[74] = 0.0;
   out_1606459616913179557[75] = 0.0;
   out_1606459616913179557[76] = 0.0;
   out_1606459616913179557[77] = 0.0;
   out_1606459616913179557[78] = 0.0;
   out_1606459616913179557[79] = 0.0;
   out_1606459616913179557[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_2021951260679081628) {
   out_2021951260679081628[0] = state[0];
   out_2021951260679081628[1] = state[1];
   out_2021951260679081628[2] = state[2];
   out_2021951260679081628[3] = state[3];
   out_2021951260679081628[4] = state[4];
   out_2021951260679081628[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_2021951260679081628[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_2021951260679081628[7] = state[7];
   out_2021951260679081628[8] = state[8];
}
void F_fun(double *state, double dt, double *out_2401745017530780032) {
   out_2401745017530780032[0] = 1;
   out_2401745017530780032[1] = 0;
   out_2401745017530780032[2] = 0;
   out_2401745017530780032[3] = 0;
   out_2401745017530780032[4] = 0;
   out_2401745017530780032[5] = 0;
   out_2401745017530780032[6] = 0;
   out_2401745017530780032[7] = 0;
   out_2401745017530780032[8] = 0;
   out_2401745017530780032[9] = 0;
   out_2401745017530780032[10] = 1;
   out_2401745017530780032[11] = 0;
   out_2401745017530780032[12] = 0;
   out_2401745017530780032[13] = 0;
   out_2401745017530780032[14] = 0;
   out_2401745017530780032[15] = 0;
   out_2401745017530780032[16] = 0;
   out_2401745017530780032[17] = 0;
   out_2401745017530780032[18] = 0;
   out_2401745017530780032[19] = 0;
   out_2401745017530780032[20] = 1;
   out_2401745017530780032[21] = 0;
   out_2401745017530780032[22] = 0;
   out_2401745017530780032[23] = 0;
   out_2401745017530780032[24] = 0;
   out_2401745017530780032[25] = 0;
   out_2401745017530780032[26] = 0;
   out_2401745017530780032[27] = 0;
   out_2401745017530780032[28] = 0;
   out_2401745017530780032[29] = 0;
   out_2401745017530780032[30] = 1;
   out_2401745017530780032[31] = 0;
   out_2401745017530780032[32] = 0;
   out_2401745017530780032[33] = 0;
   out_2401745017530780032[34] = 0;
   out_2401745017530780032[35] = 0;
   out_2401745017530780032[36] = 0;
   out_2401745017530780032[37] = 0;
   out_2401745017530780032[38] = 0;
   out_2401745017530780032[39] = 0;
   out_2401745017530780032[40] = 1;
   out_2401745017530780032[41] = 0;
   out_2401745017530780032[42] = 0;
   out_2401745017530780032[43] = 0;
   out_2401745017530780032[44] = 0;
   out_2401745017530780032[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_2401745017530780032[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_2401745017530780032[47] = -dt*stiffness_front*state[0]/state[1];
   out_2401745017530780032[48] = -dt*stiffness_front*state[0]/state[1];
   out_2401745017530780032[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_2401745017530780032[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_2401745017530780032[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_2401745017530780032[52] = dt*stiffness_front*state[0]/state[1];
   out_2401745017530780032[53] = -9.8100000000000005*dt;
   out_2401745017530780032[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_2401745017530780032[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_2401745017530780032[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2401745017530780032[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2401745017530780032[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_2401745017530780032[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_2401745017530780032[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_2401745017530780032[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2401745017530780032[62] = 0;
   out_2401745017530780032[63] = 0;
   out_2401745017530780032[64] = 0;
   out_2401745017530780032[65] = 0;
   out_2401745017530780032[66] = 0;
   out_2401745017530780032[67] = 0;
   out_2401745017530780032[68] = 0;
   out_2401745017530780032[69] = 0;
   out_2401745017530780032[70] = 1;
   out_2401745017530780032[71] = 0;
   out_2401745017530780032[72] = 0;
   out_2401745017530780032[73] = 0;
   out_2401745017530780032[74] = 0;
   out_2401745017530780032[75] = 0;
   out_2401745017530780032[76] = 0;
   out_2401745017530780032[77] = 0;
   out_2401745017530780032[78] = 0;
   out_2401745017530780032[79] = 0;
   out_2401745017530780032[80] = 1;
}
void h_25(double *state, double *unused, double *out_2302226177726983265) {
   out_2302226177726983265[0] = state[6];
}
void H_25(double *state, double *unused, double *out_3297232208271485283) {
   out_3297232208271485283[0] = 0;
   out_3297232208271485283[1] = 0;
   out_3297232208271485283[2] = 0;
   out_3297232208271485283[3] = 0;
   out_3297232208271485283[4] = 0;
   out_3297232208271485283[5] = 0;
   out_3297232208271485283[6] = 1;
   out_3297232208271485283[7] = 0;
   out_3297232208271485283[8] = 0;
}
void h_24(double *state, double *unused, double *out_1285429757468014299) {
   out_1285429757468014299[0] = state[4];
   out_1285429757468014299[1] = state[5];
}
void H_24(double *state, double *unused, double *out_2826774726228146559) {
   out_2826774726228146559[0] = 0;
   out_2826774726228146559[1] = 0;
   out_2826774726228146559[2] = 0;
   out_2826774726228146559[3] = 0;
   out_2826774726228146559[4] = 1;
   out_2826774726228146559[5] = 0;
   out_2826774726228146559[6] = 0;
   out_2826774726228146559[7] = 0;
   out_2826774726228146559[8] = 0;
   out_2826774726228146559[9] = 0;
   out_2826774726228146559[10] = 0;
   out_2826774726228146559[11] = 0;
   out_2826774726228146559[12] = 0;
   out_2826774726228146559[13] = 0;
   out_2826774726228146559[14] = 1;
   out_2826774726228146559[15] = 0;
   out_2826774726228146559[16] = 0;
   out_2826774726228146559[17] = 0;
}
void h_30(double *state, double *unused, double *out_3448065206998519150) {
   out_3448065206998519150[0] = state[4];
}
void H_30(double *state, double *unused, double *out_3167893261128245213) {
   out_3167893261128245213[0] = 0;
   out_3167893261128245213[1] = 0;
   out_3167893261128245213[2] = 0;
   out_3167893261128245213[3] = 0;
   out_3167893261128245213[4] = 1;
   out_3167893261128245213[5] = 0;
   out_3167893261128245213[6] = 0;
   out_3167893261128245213[7] = 0;
   out_3167893261128245213[8] = 0;
}
void h_26(double *state, double *unused, double *out_4957591612645707503) {
   out_4957591612645707503[0] = state[7];
}
void H_26(double *state, double *unused, double *out_444271110602570941) {
   out_444271110602570941[0] = 0;
   out_444271110602570941[1] = 0;
   out_444271110602570941[2] = 0;
   out_444271110602570941[3] = 0;
   out_444271110602570941[4] = 0;
   out_444271110602570941[5] = 0;
   out_444271110602570941[6] = 0;
   out_444271110602570941[7] = 1;
   out_444271110602570941[8] = 0;
}
void h_27(double *state, double *unused, double *out_7944956048807940100) {
   out_7944956048807940100[0] = state[3];
}
void H_27(double *state, double *unused, double *out_993129949327820302) {
   out_993129949327820302[0] = 0;
   out_993129949327820302[1] = 0;
   out_993129949327820302[2] = 0;
   out_993129949327820302[3] = 1;
   out_993129949327820302[4] = 0;
   out_993129949327820302[5] = 0;
   out_993129949327820302[6] = 0;
   out_993129949327820302[7] = 0;
   out_993129949327820302[8] = 0;
}
void h_29(double *state, double *unused, double *out_2620515374147562331) {
   out_2620515374147562331[0] = state[1];
}
void H_29(double *state, double *unused, double *out_720232777541730731) {
   out_720232777541730731[0] = 0;
   out_720232777541730731[1] = 1;
   out_720232777541730731[2] = 0;
   out_720232777541730731[3] = 0;
   out_720232777541730731[4] = 0;
   out_720232777541730731[5] = 0;
   out_720232777541730731[6] = 0;
   out_720232777541730731[7] = 0;
   out_720232777541730731[8] = 0;
}
void h_28(double *state, double *unused, double *out_2982576051126646868) {
   out_2982576051126646868[0] = state[0];
}
void H_28(double *state, double *unused, double *out_1243397494023595520) {
   out_1243397494023595520[0] = 1;
   out_1243397494023595520[1] = 0;
   out_1243397494023595520[2] = 0;
   out_1243397494023595520[3] = 0;
   out_1243397494023595520[4] = 0;
   out_1243397494023595520[5] = 0;
   out_1243397494023595520[6] = 0;
   out_1243397494023595520[7] = 0;
   out_1243397494023595520[8] = 0;
}
void h_31(double *state, double *unused, double *out_4393914173775977622) {
   out_4393914173775977622[0] = state[8];
}
void H_31(double *state, double *unused, double *out_3327878170148445711) {
   out_3327878170148445711[0] = 0;
   out_3327878170148445711[1] = 0;
   out_3327878170148445711[2] = 0;
   out_3327878170148445711[3] = 0;
   out_3327878170148445711[4] = 0;
   out_3327878170148445711[5] = 0;
   out_3327878170148445711[6] = 0;
   out_3327878170148445711[7] = 0;
   out_3327878170148445711[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_2382033069419083305) {
  err_fun(nom_x, delta_x, out_2382033069419083305);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4546055804386870662) {
  inv_err_fun(nom_x, true_x, out_4546055804386870662);
}
void car_H_mod_fun(double *state, double *out_1606459616913179557) {
  H_mod_fun(state, out_1606459616913179557);
}
void car_f_fun(double *state, double dt, double *out_2021951260679081628) {
  f_fun(state,  dt, out_2021951260679081628);
}
void car_F_fun(double *state, double dt, double *out_2401745017530780032) {
  F_fun(state,  dt, out_2401745017530780032);
}
void car_h_25(double *state, double *unused, double *out_2302226177726983265) {
  h_25(state, unused, out_2302226177726983265);
}
void car_H_25(double *state, double *unused, double *out_3297232208271485283) {
  H_25(state, unused, out_3297232208271485283);
}
void car_h_24(double *state, double *unused, double *out_1285429757468014299) {
  h_24(state, unused, out_1285429757468014299);
}
void car_H_24(double *state, double *unused, double *out_2826774726228146559) {
  H_24(state, unused, out_2826774726228146559);
}
void car_h_30(double *state, double *unused, double *out_3448065206998519150) {
  h_30(state, unused, out_3448065206998519150);
}
void car_H_30(double *state, double *unused, double *out_3167893261128245213) {
  H_30(state, unused, out_3167893261128245213);
}
void car_h_26(double *state, double *unused, double *out_4957591612645707503) {
  h_26(state, unused, out_4957591612645707503);
}
void car_H_26(double *state, double *unused, double *out_444271110602570941) {
  H_26(state, unused, out_444271110602570941);
}
void car_h_27(double *state, double *unused, double *out_7944956048807940100) {
  h_27(state, unused, out_7944956048807940100);
}
void car_H_27(double *state, double *unused, double *out_993129949327820302) {
  H_27(state, unused, out_993129949327820302);
}
void car_h_29(double *state, double *unused, double *out_2620515374147562331) {
  h_29(state, unused, out_2620515374147562331);
}
void car_H_29(double *state, double *unused, double *out_720232777541730731) {
  H_29(state, unused, out_720232777541730731);
}
void car_h_28(double *state, double *unused, double *out_2982576051126646868) {
  h_28(state, unused, out_2982576051126646868);
}
void car_H_28(double *state, double *unused, double *out_1243397494023595520) {
  H_28(state, unused, out_1243397494023595520);
}
void car_h_31(double *state, double *unused, double *out_4393914173775977622) {
  h_31(state, unused, out_4393914173775977622);
}
void car_H_31(double *state, double *unused, double *out_3327878170148445711) {
  H_31(state, unused, out_3327878170148445711);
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
