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
void err_fun(double *nom_x, double *delta_x, double *out_6864550144418509613) {
   out_6864550144418509613[0] = delta_x[0] + nom_x[0];
   out_6864550144418509613[1] = delta_x[1] + nom_x[1];
   out_6864550144418509613[2] = delta_x[2] + nom_x[2];
   out_6864550144418509613[3] = delta_x[3] + nom_x[3];
   out_6864550144418509613[4] = delta_x[4] + nom_x[4];
   out_6864550144418509613[5] = delta_x[5] + nom_x[5];
   out_6864550144418509613[6] = delta_x[6] + nom_x[6];
   out_6864550144418509613[7] = delta_x[7] + nom_x[7];
   out_6864550144418509613[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_9012697735416410549) {
   out_9012697735416410549[0] = -nom_x[0] + true_x[0];
   out_9012697735416410549[1] = -nom_x[1] + true_x[1];
   out_9012697735416410549[2] = -nom_x[2] + true_x[2];
   out_9012697735416410549[3] = -nom_x[3] + true_x[3];
   out_9012697735416410549[4] = -nom_x[4] + true_x[4];
   out_9012697735416410549[5] = -nom_x[5] + true_x[5];
   out_9012697735416410549[6] = -nom_x[6] + true_x[6];
   out_9012697735416410549[7] = -nom_x[7] + true_x[7];
   out_9012697735416410549[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_2709509298452385251) {
   out_2709509298452385251[0] = 1.0;
   out_2709509298452385251[1] = 0.0;
   out_2709509298452385251[2] = 0.0;
   out_2709509298452385251[3] = 0.0;
   out_2709509298452385251[4] = 0.0;
   out_2709509298452385251[5] = 0.0;
   out_2709509298452385251[6] = 0.0;
   out_2709509298452385251[7] = 0.0;
   out_2709509298452385251[8] = 0.0;
   out_2709509298452385251[9] = 0.0;
   out_2709509298452385251[10] = 1.0;
   out_2709509298452385251[11] = 0.0;
   out_2709509298452385251[12] = 0.0;
   out_2709509298452385251[13] = 0.0;
   out_2709509298452385251[14] = 0.0;
   out_2709509298452385251[15] = 0.0;
   out_2709509298452385251[16] = 0.0;
   out_2709509298452385251[17] = 0.0;
   out_2709509298452385251[18] = 0.0;
   out_2709509298452385251[19] = 0.0;
   out_2709509298452385251[20] = 1.0;
   out_2709509298452385251[21] = 0.0;
   out_2709509298452385251[22] = 0.0;
   out_2709509298452385251[23] = 0.0;
   out_2709509298452385251[24] = 0.0;
   out_2709509298452385251[25] = 0.0;
   out_2709509298452385251[26] = 0.0;
   out_2709509298452385251[27] = 0.0;
   out_2709509298452385251[28] = 0.0;
   out_2709509298452385251[29] = 0.0;
   out_2709509298452385251[30] = 1.0;
   out_2709509298452385251[31] = 0.0;
   out_2709509298452385251[32] = 0.0;
   out_2709509298452385251[33] = 0.0;
   out_2709509298452385251[34] = 0.0;
   out_2709509298452385251[35] = 0.0;
   out_2709509298452385251[36] = 0.0;
   out_2709509298452385251[37] = 0.0;
   out_2709509298452385251[38] = 0.0;
   out_2709509298452385251[39] = 0.0;
   out_2709509298452385251[40] = 1.0;
   out_2709509298452385251[41] = 0.0;
   out_2709509298452385251[42] = 0.0;
   out_2709509298452385251[43] = 0.0;
   out_2709509298452385251[44] = 0.0;
   out_2709509298452385251[45] = 0.0;
   out_2709509298452385251[46] = 0.0;
   out_2709509298452385251[47] = 0.0;
   out_2709509298452385251[48] = 0.0;
   out_2709509298452385251[49] = 0.0;
   out_2709509298452385251[50] = 1.0;
   out_2709509298452385251[51] = 0.0;
   out_2709509298452385251[52] = 0.0;
   out_2709509298452385251[53] = 0.0;
   out_2709509298452385251[54] = 0.0;
   out_2709509298452385251[55] = 0.0;
   out_2709509298452385251[56] = 0.0;
   out_2709509298452385251[57] = 0.0;
   out_2709509298452385251[58] = 0.0;
   out_2709509298452385251[59] = 0.0;
   out_2709509298452385251[60] = 1.0;
   out_2709509298452385251[61] = 0.0;
   out_2709509298452385251[62] = 0.0;
   out_2709509298452385251[63] = 0.0;
   out_2709509298452385251[64] = 0.0;
   out_2709509298452385251[65] = 0.0;
   out_2709509298452385251[66] = 0.0;
   out_2709509298452385251[67] = 0.0;
   out_2709509298452385251[68] = 0.0;
   out_2709509298452385251[69] = 0.0;
   out_2709509298452385251[70] = 1.0;
   out_2709509298452385251[71] = 0.0;
   out_2709509298452385251[72] = 0.0;
   out_2709509298452385251[73] = 0.0;
   out_2709509298452385251[74] = 0.0;
   out_2709509298452385251[75] = 0.0;
   out_2709509298452385251[76] = 0.0;
   out_2709509298452385251[77] = 0.0;
   out_2709509298452385251[78] = 0.0;
   out_2709509298452385251[79] = 0.0;
   out_2709509298452385251[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_6120923288198188579) {
   out_6120923288198188579[0] = state[0];
   out_6120923288198188579[1] = state[1];
   out_6120923288198188579[2] = state[2];
   out_6120923288198188579[3] = state[3];
   out_6120923288198188579[4] = state[4];
   out_6120923288198188579[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_6120923288198188579[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_6120923288198188579[7] = state[7];
   out_6120923288198188579[8] = state[8];
}
void F_fun(double *state, double dt, double *out_6379677040371248811) {
   out_6379677040371248811[0] = 1;
   out_6379677040371248811[1] = 0;
   out_6379677040371248811[2] = 0;
   out_6379677040371248811[3] = 0;
   out_6379677040371248811[4] = 0;
   out_6379677040371248811[5] = 0;
   out_6379677040371248811[6] = 0;
   out_6379677040371248811[7] = 0;
   out_6379677040371248811[8] = 0;
   out_6379677040371248811[9] = 0;
   out_6379677040371248811[10] = 1;
   out_6379677040371248811[11] = 0;
   out_6379677040371248811[12] = 0;
   out_6379677040371248811[13] = 0;
   out_6379677040371248811[14] = 0;
   out_6379677040371248811[15] = 0;
   out_6379677040371248811[16] = 0;
   out_6379677040371248811[17] = 0;
   out_6379677040371248811[18] = 0;
   out_6379677040371248811[19] = 0;
   out_6379677040371248811[20] = 1;
   out_6379677040371248811[21] = 0;
   out_6379677040371248811[22] = 0;
   out_6379677040371248811[23] = 0;
   out_6379677040371248811[24] = 0;
   out_6379677040371248811[25] = 0;
   out_6379677040371248811[26] = 0;
   out_6379677040371248811[27] = 0;
   out_6379677040371248811[28] = 0;
   out_6379677040371248811[29] = 0;
   out_6379677040371248811[30] = 1;
   out_6379677040371248811[31] = 0;
   out_6379677040371248811[32] = 0;
   out_6379677040371248811[33] = 0;
   out_6379677040371248811[34] = 0;
   out_6379677040371248811[35] = 0;
   out_6379677040371248811[36] = 0;
   out_6379677040371248811[37] = 0;
   out_6379677040371248811[38] = 0;
   out_6379677040371248811[39] = 0;
   out_6379677040371248811[40] = 1;
   out_6379677040371248811[41] = 0;
   out_6379677040371248811[42] = 0;
   out_6379677040371248811[43] = 0;
   out_6379677040371248811[44] = 0;
   out_6379677040371248811[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_6379677040371248811[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_6379677040371248811[47] = -dt*stiffness_front*state[0]/state[1];
   out_6379677040371248811[48] = -dt*stiffness_front*state[0]/state[1];
   out_6379677040371248811[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_6379677040371248811[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_6379677040371248811[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_6379677040371248811[52] = dt*stiffness_front*state[0]/state[1];
   out_6379677040371248811[53] = -9.8100000000000005*dt;
   out_6379677040371248811[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_6379677040371248811[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_6379677040371248811[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6379677040371248811[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6379677040371248811[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_6379677040371248811[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_6379677040371248811[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_6379677040371248811[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6379677040371248811[62] = 0;
   out_6379677040371248811[63] = 0;
   out_6379677040371248811[64] = 0;
   out_6379677040371248811[65] = 0;
   out_6379677040371248811[66] = 0;
   out_6379677040371248811[67] = 0;
   out_6379677040371248811[68] = 0;
   out_6379677040371248811[69] = 0;
   out_6379677040371248811[70] = 1;
   out_6379677040371248811[71] = 0;
   out_6379677040371248811[72] = 0;
   out_6379677040371248811[73] = 0;
   out_6379677040371248811[74] = 0;
   out_6379677040371248811[75] = 0;
   out_6379677040371248811[76] = 0;
   out_6379677040371248811[77] = 0;
   out_6379677040371248811[78] = 0;
   out_6379677040371248811[79] = 0;
   out_6379677040371248811[80] = 1;
}
void h_25(double *state, double *unused, double *out_3955892916017713805) {
   out_3955892916017713805[0] = state[6];
}
void H_25(double *state, double *unused, double *out_2194182526732279589) {
   out_2194182526732279589[0] = 0;
   out_2194182526732279589[1] = 0;
   out_2194182526732279589[2] = 0;
   out_2194182526732279589[3] = 0;
   out_2194182526732279589[4] = 0;
   out_2194182526732279589[5] = 0;
   out_2194182526732279589[6] = 1;
   out_2194182526732279589[7] = 0;
   out_2194182526732279589[8] = 0;
}
void h_24(double *state, double *unused, double *out_8962665436701423911) {
   out_8962665436701423911[0] = state[4];
   out_8962665436701423911[1] = state[5];
}
void H_24(double *state, double *unused, double *out_4371396950339429562) {
   out_4371396950339429562[0] = 0;
   out_4371396950339429562[1] = 0;
   out_4371396950339429562[2] = 0;
   out_4371396950339429562[3] = 0;
   out_4371396950339429562[4] = 1;
   out_4371396950339429562[5] = 0;
   out_4371396950339429562[6] = 0;
   out_4371396950339429562[7] = 0;
   out_4371396950339429562[8] = 0;
   out_4371396950339429562[9] = 0;
   out_4371396950339429562[10] = 0;
   out_4371396950339429562[11] = 0;
   out_4371396950339429562[12] = 0;
   out_4371396950339429562[13] = 0;
   out_4371396950339429562[14] = 1;
   out_4371396950339429562[15] = 0;
   out_4371396950339429562[16] = 0;
   out_4371396950339429562[17] = 0;
}
void h_30(double *state, double *unused, double *out_1570164520533309308) {
   out_1570164520533309308[0] = state[4];
}
void H_30(double *state, double *unused, double *out_4712515485239528216) {
   out_4712515485239528216[0] = 0;
   out_4712515485239528216[1] = 0;
   out_4712515485239528216[2] = 0;
   out_4712515485239528216[3] = 0;
   out_4712515485239528216[4] = 1;
   out_4712515485239528216[5] = 0;
   out_4712515485239528216[6] = 0;
   out_4712515485239528216[7] = 0;
   out_4712515485239528216[8] = 0;
}
void h_26(double *state, double *unused, double *out_3418258195009114648) {
   out_3418258195009114648[0] = state[7];
}
void H_26(double *state, double *unused, double *out_1547320792141776635) {
   out_1547320792141776635[0] = 0;
   out_1547320792141776635[1] = 0;
   out_1547320792141776635[2] = 0;
   out_1547320792141776635[3] = 0;
   out_1547320792141776635[4] = 0;
   out_1547320792141776635[5] = 0;
   out_1547320792141776635[6] = 0;
   out_1547320792141776635[7] = 1;
   out_1547320792141776635[8] = 0;
}
void h_27(double *state, double *unused, double *out_3012383063116051370) {
   out_3012383063116051370[0] = state[3];
}
void H_27(double *state, double *unused, double *out_2537752173439103305) {
   out_2537752173439103305[0] = 0;
   out_2537752173439103305[1] = 0;
   out_2537752173439103305[2] = 0;
   out_2537752173439103305[3] = 1;
   out_2537752173439103305[4] = 0;
   out_2537752173439103305[5] = 0;
   out_2537752173439103305[6] = 0;
   out_2537752173439103305[7] = 0;
   out_2537752173439103305[8] = 0;
}
void h_29(double *state, double *unused, double *out_6649832591370073720) {
   out_6649832591370073720[0] = state[1];
}
void H_29(double *state, double *unused, double *out_5222746829553920400) {
   out_5222746829553920400[0] = 0;
   out_5222746829553920400[1] = 1;
   out_5222746829553920400[2] = 0;
   out_5222746829553920400[3] = 0;
   out_5222746829553920400[4] = 0;
   out_5222746829553920400[5] = 0;
   out_5222746829553920400[6] = 0;
   out_5222746829553920400[7] = 0;
   out_5222746829553920400[8] = 0;
}
void h_28(double *state, double *unused, double *out_2342479070005218931) {
   out_2342479070005218931[0] = state[0];
}
void H_28(double *state, double *unused, double *out_140347812484389826) {
   out_140347812484389826[0] = 1;
   out_140347812484389826[1] = 0;
   out_140347812484389826[2] = 0;
   out_140347812484389826[3] = 0;
   out_140347812484389826[4] = 0;
   out_140347812484389826[5] = 0;
   out_140347812484389826[6] = 0;
   out_140347812484389826[7] = 0;
   out_140347812484389826[8] = 0;
}
void h_31(double *state, double *unused, double *out_538658811915911108) {
   out_538658811915911108[0] = state[8];
}
void H_31(double *state, double *unused, double *out_2173528894375128111) {
   out_2173528894375128111[0] = 0;
   out_2173528894375128111[1] = 0;
   out_2173528894375128111[2] = 0;
   out_2173528894375128111[3] = 0;
   out_2173528894375128111[4] = 0;
   out_2173528894375128111[5] = 0;
   out_2173528894375128111[6] = 0;
   out_2173528894375128111[7] = 0;
   out_2173528894375128111[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_6864550144418509613) {
  err_fun(nom_x, delta_x, out_6864550144418509613);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_9012697735416410549) {
  inv_err_fun(nom_x, true_x, out_9012697735416410549);
}
void car_H_mod_fun(double *state, double *out_2709509298452385251) {
  H_mod_fun(state, out_2709509298452385251);
}
void car_f_fun(double *state, double dt, double *out_6120923288198188579) {
  f_fun(state,  dt, out_6120923288198188579);
}
void car_F_fun(double *state, double dt, double *out_6379677040371248811) {
  F_fun(state,  dt, out_6379677040371248811);
}
void car_h_25(double *state, double *unused, double *out_3955892916017713805) {
  h_25(state, unused, out_3955892916017713805);
}
void car_H_25(double *state, double *unused, double *out_2194182526732279589) {
  H_25(state, unused, out_2194182526732279589);
}
void car_h_24(double *state, double *unused, double *out_8962665436701423911) {
  h_24(state, unused, out_8962665436701423911);
}
void car_H_24(double *state, double *unused, double *out_4371396950339429562) {
  H_24(state, unused, out_4371396950339429562);
}
void car_h_30(double *state, double *unused, double *out_1570164520533309308) {
  h_30(state, unused, out_1570164520533309308);
}
void car_H_30(double *state, double *unused, double *out_4712515485239528216) {
  H_30(state, unused, out_4712515485239528216);
}
void car_h_26(double *state, double *unused, double *out_3418258195009114648) {
  h_26(state, unused, out_3418258195009114648);
}
void car_H_26(double *state, double *unused, double *out_1547320792141776635) {
  H_26(state, unused, out_1547320792141776635);
}
void car_h_27(double *state, double *unused, double *out_3012383063116051370) {
  h_27(state, unused, out_3012383063116051370);
}
void car_H_27(double *state, double *unused, double *out_2537752173439103305) {
  H_27(state, unused, out_2537752173439103305);
}
void car_h_29(double *state, double *unused, double *out_6649832591370073720) {
  h_29(state, unused, out_6649832591370073720);
}
void car_H_29(double *state, double *unused, double *out_5222746829553920400) {
  H_29(state, unused, out_5222746829553920400);
}
void car_h_28(double *state, double *unused, double *out_2342479070005218931) {
  h_28(state, unused, out_2342479070005218931);
}
void car_H_28(double *state, double *unused, double *out_140347812484389826) {
  H_28(state, unused, out_140347812484389826);
}
void car_h_31(double *state, double *unused, double *out_538658811915911108) {
  h_31(state, unused, out_538658811915911108);
}
void car_H_31(double *state, double *unused, double *out_2173528894375128111) {
  H_31(state, unused, out_2173528894375128111);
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
