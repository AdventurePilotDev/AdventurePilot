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
void err_fun(double *nom_x, double *delta_x, double *out_1951423252632501931) {
   out_1951423252632501931[0] = delta_x[0] + nom_x[0];
   out_1951423252632501931[1] = delta_x[1] + nom_x[1];
   out_1951423252632501931[2] = delta_x[2] + nom_x[2];
   out_1951423252632501931[3] = delta_x[3] + nom_x[3];
   out_1951423252632501931[4] = delta_x[4] + nom_x[4];
   out_1951423252632501931[5] = delta_x[5] + nom_x[5];
   out_1951423252632501931[6] = delta_x[6] + nom_x[6];
   out_1951423252632501931[7] = delta_x[7] + nom_x[7];
   out_1951423252632501931[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5779203601204619333) {
   out_5779203601204619333[0] = -nom_x[0] + true_x[0];
   out_5779203601204619333[1] = -nom_x[1] + true_x[1];
   out_5779203601204619333[2] = -nom_x[2] + true_x[2];
   out_5779203601204619333[3] = -nom_x[3] + true_x[3];
   out_5779203601204619333[4] = -nom_x[4] + true_x[4];
   out_5779203601204619333[5] = -nom_x[5] + true_x[5];
   out_5779203601204619333[6] = -nom_x[6] + true_x[6];
   out_5779203601204619333[7] = -nom_x[7] + true_x[7];
   out_5779203601204619333[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_4053411361303648882) {
   out_4053411361303648882[0] = 1.0;
   out_4053411361303648882[1] = 0.0;
   out_4053411361303648882[2] = 0.0;
   out_4053411361303648882[3] = 0.0;
   out_4053411361303648882[4] = 0.0;
   out_4053411361303648882[5] = 0.0;
   out_4053411361303648882[6] = 0.0;
   out_4053411361303648882[7] = 0.0;
   out_4053411361303648882[8] = 0.0;
   out_4053411361303648882[9] = 0.0;
   out_4053411361303648882[10] = 1.0;
   out_4053411361303648882[11] = 0.0;
   out_4053411361303648882[12] = 0.0;
   out_4053411361303648882[13] = 0.0;
   out_4053411361303648882[14] = 0.0;
   out_4053411361303648882[15] = 0.0;
   out_4053411361303648882[16] = 0.0;
   out_4053411361303648882[17] = 0.0;
   out_4053411361303648882[18] = 0.0;
   out_4053411361303648882[19] = 0.0;
   out_4053411361303648882[20] = 1.0;
   out_4053411361303648882[21] = 0.0;
   out_4053411361303648882[22] = 0.0;
   out_4053411361303648882[23] = 0.0;
   out_4053411361303648882[24] = 0.0;
   out_4053411361303648882[25] = 0.0;
   out_4053411361303648882[26] = 0.0;
   out_4053411361303648882[27] = 0.0;
   out_4053411361303648882[28] = 0.0;
   out_4053411361303648882[29] = 0.0;
   out_4053411361303648882[30] = 1.0;
   out_4053411361303648882[31] = 0.0;
   out_4053411361303648882[32] = 0.0;
   out_4053411361303648882[33] = 0.0;
   out_4053411361303648882[34] = 0.0;
   out_4053411361303648882[35] = 0.0;
   out_4053411361303648882[36] = 0.0;
   out_4053411361303648882[37] = 0.0;
   out_4053411361303648882[38] = 0.0;
   out_4053411361303648882[39] = 0.0;
   out_4053411361303648882[40] = 1.0;
   out_4053411361303648882[41] = 0.0;
   out_4053411361303648882[42] = 0.0;
   out_4053411361303648882[43] = 0.0;
   out_4053411361303648882[44] = 0.0;
   out_4053411361303648882[45] = 0.0;
   out_4053411361303648882[46] = 0.0;
   out_4053411361303648882[47] = 0.0;
   out_4053411361303648882[48] = 0.0;
   out_4053411361303648882[49] = 0.0;
   out_4053411361303648882[50] = 1.0;
   out_4053411361303648882[51] = 0.0;
   out_4053411361303648882[52] = 0.0;
   out_4053411361303648882[53] = 0.0;
   out_4053411361303648882[54] = 0.0;
   out_4053411361303648882[55] = 0.0;
   out_4053411361303648882[56] = 0.0;
   out_4053411361303648882[57] = 0.0;
   out_4053411361303648882[58] = 0.0;
   out_4053411361303648882[59] = 0.0;
   out_4053411361303648882[60] = 1.0;
   out_4053411361303648882[61] = 0.0;
   out_4053411361303648882[62] = 0.0;
   out_4053411361303648882[63] = 0.0;
   out_4053411361303648882[64] = 0.0;
   out_4053411361303648882[65] = 0.0;
   out_4053411361303648882[66] = 0.0;
   out_4053411361303648882[67] = 0.0;
   out_4053411361303648882[68] = 0.0;
   out_4053411361303648882[69] = 0.0;
   out_4053411361303648882[70] = 1.0;
   out_4053411361303648882[71] = 0.0;
   out_4053411361303648882[72] = 0.0;
   out_4053411361303648882[73] = 0.0;
   out_4053411361303648882[74] = 0.0;
   out_4053411361303648882[75] = 0.0;
   out_4053411361303648882[76] = 0.0;
   out_4053411361303648882[77] = 0.0;
   out_4053411361303648882[78] = 0.0;
   out_4053411361303648882[79] = 0.0;
   out_4053411361303648882[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_2509616977742622075) {
   out_2509616977742622075[0] = state[0];
   out_2509616977742622075[1] = state[1];
   out_2509616977742622075[2] = state[2];
   out_2509616977742622075[3] = state[3];
   out_2509616977742622075[4] = state[4];
   out_2509616977742622075[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_2509616977742622075[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_2509616977742622075[7] = state[7];
   out_2509616977742622075[8] = state[8];
}
void F_fun(double *state, double dt, double *out_7317762252412780951) {
   out_7317762252412780951[0] = 1;
   out_7317762252412780951[1] = 0;
   out_7317762252412780951[2] = 0;
   out_7317762252412780951[3] = 0;
   out_7317762252412780951[4] = 0;
   out_7317762252412780951[5] = 0;
   out_7317762252412780951[6] = 0;
   out_7317762252412780951[7] = 0;
   out_7317762252412780951[8] = 0;
   out_7317762252412780951[9] = 0;
   out_7317762252412780951[10] = 1;
   out_7317762252412780951[11] = 0;
   out_7317762252412780951[12] = 0;
   out_7317762252412780951[13] = 0;
   out_7317762252412780951[14] = 0;
   out_7317762252412780951[15] = 0;
   out_7317762252412780951[16] = 0;
   out_7317762252412780951[17] = 0;
   out_7317762252412780951[18] = 0;
   out_7317762252412780951[19] = 0;
   out_7317762252412780951[20] = 1;
   out_7317762252412780951[21] = 0;
   out_7317762252412780951[22] = 0;
   out_7317762252412780951[23] = 0;
   out_7317762252412780951[24] = 0;
   out_7317762252412780951[25] = 0;
   out_7317762252412780951[26] = 0;
   out_7317762252412780951[27] = 0;
   out_7317762252412780951[28] = 0;
   out_7317762252412780951[29] = 0;
   out_7317762252412780951[30] = 1;
   out_7317762252412780951[31] = 0;
   out_7317762252412780951[32] = 0;
   out_7317762252412780951[33] = 0;
   out_7317762252412780951[34] = 0;
   out_7317762252412780951[35] = 0;
   out_7317762252412780951[36] = 0;
   out_7317762252412780951[37] = 0;
   out_7317762252412780951[38] = 0;
   out_7317762252412780951[39] = 0;
   out_7317762252412780951[40] = 1;
   out_7317762252412780951[41] = 0;
   out_7317762252412780951[42] = 0;
   out_7317762252412780951[43] = 0;
   out_7317762252412780951[44] = 0;
   out_7317762252412780951[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_7317762252412780951[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_7317762252412780951[47] = -dt*stiffness_front*state[0]/state[1];
   out_7317762252412780951[48] = -dt*stiffness_front*state[0]/state[1];
   out_7317762252412780951[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_7317762252412780951[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_7317762252412780951[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_7317762252412780951[52] = dt*stiffness_front*state[0]/state[1];
   out_7317762252412780951[53] = -9.8100000000000005*dt;
   out_7317762252412780951[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_7317762252412780951[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_7317762252412780951[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7317762252412780951[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7317762252412780951[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_7317762252412780951[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_7317762252412780951[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_7317762252412780951[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7317762252412780951[62] = 0;
   out_7317762252412780951[63] = 0;
   out_7317762252412780951[64] = 0;
   out_7317762252412780951[65] = 0;
   out_7317762252412780951[66] = 0;
   out_7317762252412780951[67] = 0;
   out_7317762252412780951[68] = 0;
   out_7317762252412780951[69] = 0;
   out_7317762252412780951[70] = 1;
   out_7317762252412780951[71] = 0;
   out_7317762252412780951[72] = 0;
   out_7317762252412780951[73] = 0;
   out_7317762252412780951[74] = 0;
   out_7317762252412780951[75] = 0;
   out_7317762252412780951[76] = 0;
   out_7317762252412780951[77] = 0;
   out_7317762252412780951[78] = 0;
   out_7317762252412780951[79] = 0;
   out_7317762252412780951[80] = 1;
}
void h_25(double *state, double *unused, double *out_2080769211664111805) {
   out_2080769211664111805[0] = state[6];
}
void H_25(double *state, double *unused, double *out_3104290439275166673) {
   out_3104290439275166673[0] = 0;
   out_3104290439275166673[1] = 0;
   out_3104290439275166673[2] = 0;
   out_3104290439275166673[3] = 0;
   out_3104290439275166673[4] = 0;
   out_3104290439275166673[5] = 0;
   out_3104290439275166673[6] = 1;
   out_3104290439275166673[7] = 0;
   out_3104290439275166673[8] = 0;
}
void h_24(double *state, double *unused, double *out_5678082269051493922) {
   out_5678082269051493922[0] = state[4];
   out_5678082269051493922[1] = state[5];
}
void H_24(double *state, double *unused, double *out_5276940038280666239) {
   out_5276940038280666239[0] = 0;
   out_5276940038280666239[1] = 0;
   out_5276940038280666239[2] = 0;
   out_5276940038280666239[3] = 0;
   out_5276940038280666239[4] = 1;
   out_5276940038280666239[5] = 0;
   out_5276940038280666239[6] = 0;
   out_5276940038280666239[7] = 0;
   out_5276940038280666239[8] = 0;
   out_5276940038280666239[9] = 0;
   out_5276940038280666239[10] = 0;
   out_5276940038280666239[11] = 0;
   out_5276940038280666239[12] = 0;
   out_5276940038280666239[13] = 0;
   out_5276940038280666239[14] = 1;
   out_5276940038280666239[15] = 0;
   out_5276940038280666239[16] = 0;
   out_5276940038280666239[17] = 0;
}
void h_30(double *state, double *unused, double *out_7606826648215134918) {
   out_7606826648215134918[0] = state[4];
}
void H_30(double *state, double *unused, double *out_585957480767918046) {
   out_585957480767918046[0] = 0;
   out_585957480767918046[1] = 0;
   out_585957480767918046[2] = 0;
   out_585957480767918046[3] = 0;
   out_585957480767918046[4] = 1;
   out_585957480767918046[5] = 0;
   out_585957480767918046[6] = 0;
   out_585957480767918046[7] = 0;
   out_585957480767918046[8] = 0;
}
void h_26(double *state, double *unused, double *out_6663316795313472483) {
   out_6663316795313472483[0] = state[7];
}
void H_26(double *state, double *unused, double *out_6845793758149222897) {
   out_6845793758149222897[0] = 0;
   out_6845793758149222897[1] = 0;
   out_6845793758149222897[2] = 0;
   out_6845793758149222897[3] = 0;
   out_6845793758149222897[4] = 0;
   out_6845793758149222897[5] = 0;
   out_6845793758149222897[6] = 0;
   out_6845793758149222897[7] = 1;
   out_6845793758149222897[8] = 0;
}
void h_27(double *state, double *unused, double *out_232675537188306465) {
   out_232675537188306465[0] = state[3];
}
void H_27(double *state, double *unused, double *out_1637636590416025171) {
   out_1637636590416025171[0] = 0;
   out_1637636590416025171[1] = 0;
   out_1637636590416025171[2] = 0;
   out_1637636590416025171[3] = 1;
   out_1637636590416025171[4] = 0;
   out_1637636590416025171[5] = 0;
   out_1637636590416025171[6] = 0;
   out_1637636590416025171[7] = 0;
   out_1637636590416025171[8] = 0;
}
void h_29(double *state, double *unused, double *out_4842361200823938601) {
   out_4842361200823938601[0] = state[1];
}
void H_29(double *state, double *unused, double *out_75726136453525862) {
   out_75726136453525862[0] = 0;
   out_75726136453525862[1] = 1;
   out_75726136453525862[2] = 0;
   out_75726136453525862[3] = 0;
   out_75726136453525862[4] = 0;
   out_75726136453525862[5] = 0;
   out_75726136453525862[6] = 0;
   out_75726136453525862[7] = 0;
   out_75726136453525862[8] = 0;
}
void h_28(double *state, double *unused, double *out_4514239378431966973) {
   out_4514239378431966973[0] = state[0];
}
void H_28(double *state, double *unused, double *out_5158125153523056436) {
   out_5158125153523056436[0] = 1;
   out_5158125153523056436[1] = 0;
   out_5158125153523056436[2] = 0;
   out_5158125153523056436[3] = 0;
   out_5158125153523056436[4] = 0;
   out_5158125153523056436[5] = 0;
   out_5158125153523056436[6] = 0;
   out_5158125153523056436[7] = 0;
   out_5158125153523056436[8] = 0;
}
void h_31(double *state, double *unused, double *out_7056948073019739377) {
   out_7056948073019739377[0] = state[8];
}
void H_31(double *state, double *unused, double *out_7472001860382574373) {
   out_7472001860382574373[0] = 0;
   out_7472001860382574373[1] = 0;
   out_7472001860382574373[2] = 0;
   out_7472001860382574373[3] = 0;
   out_7472001860382574373[4] = 0;
   out_7472001860382574373[5] = 0;
   out_7472001860382574373[6] = 0;
   out_7472001860382574373[7] = 0;
   out_7472001860382574373[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_1951423252632501931) {
  err_fun(nom_x, delta_x, out_1951423252632501931);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5779203601204619333) {
  inv_err_fun(nom_x, true_x, out_5779203601204619333);
}
void car_H_mod_fun(double *state, double *out_4053411361303648882) {
  H_mod_fun(state, out_4053411361303648882);
}
void car_f_fun(double *state, double dt, double *out_2509616977742622075) {
  f_fun(state,  dt, out_2509616977742622075);
}
void car_F_fun(double *state, double dt, double *out_7317762252412780951) {
  F_fun(state,  dt, out_7317762252412780951);
}
void car_h_25(double *state, double *unused, double *out_2080769211664111805) {
  h_25(state, unused, out_2080769211664111805);
}
void car_H_25(double *state, double *unused, double *out_3104290439275166673) {
  H_25(state, unused, out_3104290439275166673);
}
void car_h_24(double *state, double *unused, double *out_5678082269051493922) {
  h_24(state, unused, out_5678082269051493922);
}
void car_H_24(double *state, double *unused, double *out_5276940038280666239) {
  H_24(state, unused, out_5276940038280666239);
}
void car_h_30(double *state, double *unused, double *out_7606826648215134918) {
  h_30(state, unused, out_7606826648215134918);
}
void car_H_30(double *state, double *unused, double *out_585957480767918046) {
  H_30(state, unused, out_585957480767918046);
}
void car_h_26(double *state, double *unused, double *out_6663316795313472483) {
  h_26(state, unused, out_6663316795313472483);
}
void car_H_26(double *state, double *unused, double *out_6845793758149222897) {
  H_26(state, unused, out_6845793758149222897);
}
void car_h_27(double *state, double *unused, double *out_232675537188306465) {
  h_27(state, unused, out_232675537188306465);
}
void car_H_27(double *state, double *unused, double *out_1637636590416025171) {
  H_27(state, unused, out_1637636590416025171);
}
void car_h_29(double *state, double *unused, double *out_4842361200823938601) {
  h_29(state, unused, out_4842361200823938601);
}
void car_H_29(double *state, double *unused, double *out_75726136453525862) {
  H_29(state, unused, out_75726136453525862);
}
void car_h_28(double *state, double *unused, double *out_4514239378431966973) {
  h_28(state, unused, out_4514239378431966973);
}
void car_H_28(double *state, double *unused, double *out_5158125153523056436) {
  H_28(state, unused, out_5158125153523056436);
}
void car_h_31(double *state, double *unused, double *out_7056948073019739377) {
  h_31(state, unused, out_7056948073019739377);
}
void car_H_31(double *state, double *unused, double *out_7472001860382574373) {
  H_31(state, unused, out_7472001860382574373);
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
