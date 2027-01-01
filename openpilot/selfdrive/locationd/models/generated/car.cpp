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
void err_fun(double *nom_x, double *delta_x, double *out_7839115540077041400) {
   out_7839115540077041400[0] = delta_x[0] + nom_x[0];
   out_7839115540077041400[1] = delta_x[1] + nom_x[1];
   out_7839115540077041400[2] = delta_x[2] + nom_x[2];
   out_7839115540077041400[3] = delta_x[3] + nom_x[3];
   out_7839115540077041400[4] = delta_x[4] + nom_x[4];
   out_7839115540077041400[5] = delta_x[5] + nom_x[5];
   out_7839115540077041400[6] = delta_x[6] + nom_x[6];
   out_7839115540077041400[7] = delta_x[7] + nom_x[7];
   out_7839115540077041400[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8789360280664216925) {
   out_8789360280664216925[0] = -nom_x[0] + true_x[0];
   out_8789360280664216925[1] = -nom_x[1] + true_x[1];
   out_8789360280664216925[2] = -nom_x[2] + true_x[2];
   out_8789360280664216925[3] = -nom_x[3] + true_x[3];
   out_8789360280664216925[4] = -nom_x[4] + true_x[4];
   out_8789360280664216925[5] = -nom_x[5] + true_x[5];
   out_8789360280664216925[6] = -nom_x[6] + true_x[6];
   out_8789360280664216925[7] = -nom_x[7] + true_x[7];
   out_8789360280664216925[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_3857074257850587658) {
   out_3857074257850587658[0] = 1.0;
   out_3857074257850587658[1] = 0.0;
   out_3857074257850587658[2] = 0.0;
   out_3857074257850587658[3] = 0.0;
   out_3857074257850587658[4] = 0.0;
   out_3857074257850587658[5] = 0.0;
   out_3857074257850587658[6] = 0.0;
   out_3857074257850587658[7] = 0.0;
   out_3857074257850587658[8] = 0.0;
   out_3857074257850587658[9] = 0.0;
   out_3857074257850587658[10] = 1.0;
   out_3857074257850587658[11] = 0.0;
   out_3857074257850587658[12] = 0.0;
   out_3857074257850587658[13] = 0.0;
   out_3857074257850587658[14] = 0.0;
   out_3857074257850587658[15] = 0.0;
   out_3857074257850587658[16] = 0.0;
   out_3857074257850587658[17] = 0.0;
   out_3857074257850587658[18] = 0.0;
   out_3857074257850587658[19] = 0.0;
   out_3857074257850587658[20] = 1.0;
   out_3857074257850587658[21] = 0.0;
   out_3857074257850587658[22] = 0.0;
   out_3857074257850587658[23] = 0.0;
   out_3857074257850587658[24] = 0.0;
   out_3857074257850587658[25] = 0.0;
   out_3857074257850587658[26] = 0.0;
   out_3857074257850587658[27] = 0.0;
   out_3857074257850587658[28] = 0.0;
   out_3857074257850587658[29] = 0.0;
   out_3857074257850587658[30] = 1.0;
   out_3857074257850587658[31] = 0.0;
   out_3857074257850587658[32] = 0.0;
   out_3857074257850587658[33] = 0.0;
   out_3857074257850587658[34] = 0.0;
   out_3857074257850587658[35] = 0.0;
   out_3857074257850587658[36] = 0.0;
   out_3857074257850587658[37] = 0.0;
   out_3857074257850587658[38] = 0.0;
   out_3857074257850587658[39] = 0.0;
   out_3857074257850587658[40] = 1.0;
   out_3857074257850587658[41] = 0.0;
   out_3857074257850587658[42] = 0.0;
   out_3857074257850587658[43] = 0.0;
   out_3857074257850587658[44] = 0.0;
   out_3857074257850587658[45] = 0.0;
   out_3857074257850587658[46] = 0.0;
   out_3857074257850587658[47] = 0.0;
   out_3857074257850587658[48] = 0.0;
   out_3857074257850587658[49] = 0.0;
   out_3857074257850587658[50] = 1.0;
   out_3857074257850587658[51] = 0.0;
   out_3857074257850587658[52] = 0.0;
   out_3857074257850587658[53] = 0.0;
   out_3857074257850587658[54] = 0.0;
   out_3857074257850587658[55] = 0.0;
   out_3857074257850587658[56] = 0.0;
   out_3857074257850587658[57] = 0.0;
   out_3857074257850587658[58] = 0.0;
   out_3857074257850587658[59] = 0.0;
   out_3857074257850587658[60] = 1.0;
   out_3857074257850587658[61] = 0.0;
   out_3857074257850587658[62] = 0.0;
   out_3857074257850587658[63] = 0.0;
   out_3857074257850587658[64] = 0.0;
   out_3857074257850587658[65] = 0.0;
   out_3857074257850587658[66] = 0.0;
   out_3857074257850587658[67] = 0.0;
   out_3857074257850587658[68] = 0.0;
   out_3857074257850587658[69] = 0.0;
   out_3857074257850587658[70] = 1.0;
   out_3857074257850587658[71] = 0.0;
   out_3857074257850587658[72] = 0.0;
   out_3857074257850587658[73] = 0.0;
   out_3857074257850587658[74] = 0.0;
   out_3857074257850587658[75] = 0.0;
   out_3857074257850587658[76] = 0.0;
   out_3857074257850587658[77] = 0.0;
   out_3857074257850587658[78] = 0.0;
   out_3857074257850587658[79] = 0.0;
   out_3857074257850587658[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_1451554595595577147) {
   out_1451554595595577147[0] = state[0];
   out_1451554595595577147[1] = state[1];
   out_1451554595595577147[2] = state[2];
   out_1451554595595577147[3] = state[3];
   out_1451554595595577147[4] = state[4];
   out_1451554595595577147[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_1451554595595577147[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_1451554595595577147[7] = state[7];
   out_1451554595595577147[8] = state[8];
}
void F_fun(double *state, double dt, double *out_4915036388253828548) {
   out_4915036388253828548[0] = 1;
   out_4915036388253828548[1] = 0;
   out_4915036388253828548[2] = 0;
   out_4915036388253828548[3] = 0;
   out_4915036388253828548[4] = 0;
   out_4915036388253828548[5] = 0;
   out_4915036388253828548[6] = 0;
   out_4915036388253828548[7] = 0;
   out_4915036388253828548[8] = 0;
   out_4915036388253828548[9] = 0;
   out_4915036388253828548[10] = 1;
   out_4915036388253828548[11] = 0;
   out_4915036388253828548[12] = 0;
   out_4915036388253828548[13] = 0;
   out_4915036388253828548[14] = 0;
   out_4915036388253828548[15] = 0;
   out_4915036388253828548[16] = 0;
   out_4915036388253828548[17] = 0;
   out_4915036388253828548[18] = 0;
   out_4915036388253828548[19] = 0;
   out_4915036388253828548[20] = 1;
   out_4915036388253828548[21] = 0;
   out_4915036388253828548[22] = 0;
   out_4915036388253828548[23] = 0;
   out_4915036388253828548[24] = 0;
   out_4915036388253828548[25] = 0;
   out_4915036388253828548[26] = 0;
   out_4915036388253828548[27] = 0;
   out_4915036388253828548[28] = 0;
   out_4915036388253828548[29] = 0;
   out_4915036388253828548[30] = 1;
   out_4915036388253828548[31] = 0;
   out_4915036388253828548[32] = 0;
   out_4915036388253828548[33] = 0;
   out_4915036388253828548[34] = 0;
   out_4915036388253828548[35] = 0;
   out_4915036388253828548[36] = 0;
   out_4915036388253828548[37] = 0;
   out_4915036388253828548[38] = 0;
   out_4915036388253828548[39] = 0;
   out_4915036388253828548[40] = 1;
   out_4915036388253828548[41] = 0;
   out_4915036388253828548[42] = 0;
   out_4915036388253828548[43] = 0;
   out_4915036388253828548[44] = 0;
   out_4915036388253828548[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_4915036388253828548[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_4915036388253828548[47] = -dt*stiffness_front*state[0]/state[1];
   out_4915036388253828548[48] = -dt*stiffness_front*state[0]/state[1];
   out_4915036388253828548[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_4915036388253828548[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_4915036388253828548[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_4915036388253828548[52] = dt*stiffness_front*state[0]/state[1];
   out_4915036388253828548[53] = -9.8100000000000005*dt;
   out_4915036388253828548[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_4915036388253828548[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_4915036388253828548[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4915036388253828548[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4915036388253828548[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_4915036388253828548[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_4915036388253828548[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_4915036388253828548[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4915036388253828548[62] = 0;
   out_4915036388253828548[63] = 0;
   out_4915036388253828548[64] = 0;
   out_4915036388253828548[65] = 0;
   out_4915036388253828548[66] = 0;
   out_4915036388253828548[67] = 0;
   out_4915036388253828548[68] = 0;
   out_4915036388253828548[69] = 0;
   out_4915036388253828548[70] = 1;
   out_4915036388253828548[71] = 0;
   out_4915036388253828548[72] = 0;
   out_4915036388253828548[73] = 0;
   out_4915036388253828548[74] = 0;
   out_4915036388253828548[75] = 0;
   out_4915036388253828548[76] = 0;
   out_4915036388253828548[77] = 0;
   out_4915036388253828548[78] = 0;
   out_4915036388253828548[79] = 0;
   out_4915036388253828548[80] = 1;
}
void h_25(double *state, double *unused, double *out_3265242826196283503) {
   out_3265242826196283503[0] = state[6];
}
void H_25(double *state, double *unused, double *out_5336113968061649579) {
   out_5336113968061649579[0] = 0;
   out_5336113968061649579[1] = 0;
   out_5336113968061649579[2] = 0;
   out_5336113968061649579[3] = 0;
   out_5336113968061649579[4] = 0;
   out_5336113968061649579[5] = 0;
   out_5336113968061649579[6] = 1;
   out_5336113968061649579[7] = 0;
   out_5336113968061649579[8] = 0;
}
void h_24(double *state, double *unused, double *out_6166359686736355014) {
   out_6166359686736355014[0] = state[4];
   out_6166359686736355014[1] = state[5];
}
void H_24(double *state, double *unused, double *out_7508763567067149145) {
   out_7508763567067149145[0] = 0;
   out_7508763567067149145[1] = 0;
   out_7508763567067149145[2] = 0;
   out_7508763567067149145[3] = 0;
   out_7508763567067149145[4] = 1;
   out_7508763567067149145[5] = 0;
   out_7508763567067149145[6] = 0;
   out_7508763567067149145[7] = 0;
   out_7508763567067149145[8] = 0;
   out_7508763567067149145[9] = 0;
   out_7508763567067149145[10] = 0;
   out_7508763567067149145[11] = 0;
   out_7508763567067149145[12] = 0;
   out_7508763567067149145[13] = 0;
   out_7508763567067149145[14] = 1;
   out_7508763567067149145[15] = 0;
   out_7508763567067149145[16] = 0;
   out_7508763567067149145[17] = 0;
}
void h_30(double *state, double *unused, double *out_7720942483264379788) {
   out_7720942483264379788[0] = state[4];
}
void H_30(double *state, double *unused, double *out_2817781009554400952) {
   out_2817781009554400952[0] = 0;
   out_2817781009554400952[1] = 0;
   out_2817781009554400952[2] = 0;
   out_2817781009554400952[3] = 0;
   out_2817781009554400952[4] = 1;
   out_2817781009554400952[5] = 0;
   out_2817781009554400952[6] = 0;
   out_2817781009554400952[7] = 0;
   out_2817781009554400952[8] = 0;
}
void h_26(double *state, double *unused, double *out_8664452336166042223) {
   out_8664452336166042223[0] = state[7];
}
void H_26(double *state, double *unused, double *out_9077617286935705803) {
   out_9077617286935705803[0] = 0;
   out_9077617286935705803[1] = 0;
   out_9077617286935705803[2] = 0;
   out_9077617286935705803[3] = 0;
   out_9077617286935705803[4] = 0;
   out_9077617286935705803[5] = 0;
   out_9077617286935705803[6] = 0;
   out_9077617286935705803[7] = 1;
   out_9077617286935705803[8] = 0;
}
void h_27(double *state, double *unused, double *out_1736430441464562142) {
   out_1736430441464562142[0] = state[3];
}
void H_27(double *state, double *unused, double *out_4992544321354825863) {
   out_4992544321354825863[0] = 0;
   out_4992544321354825863[1] = 0;
   out_4992544321354825863[2] = 0;
   out_4992544321354825863[3] = 1;
   out_4992544321354825863[4] = 0;
   out_4992544321354825863[5] = 0;
   out_4992544321354825863[6] = 0;
   out_4992544321354825863[7] = 0;
   out_4992544321354825863[8] = 0;
}
void h_29(double *state, double *unused, double *out_5724128322784326183) {
   out_5724128322784326183[0] = state[1];
}
void H_29(double *state, double *unused, double *out_2307549665240008768) {
   out_2307549665240008768[0] = 0;
   out_2307549665240008768[1] = 1;
   out_2307549665240008768[2] = 0;
   out_2307549665240008768[3] = 0;
   out_2307549665240008768[4] = 0;
   out_2307549665240008768[5] = 0;
   out_2307549665240008768[6] = 0;
   out_2307549665240008768[7] = 0;
   out_2307549665240008768[8] = 0;
}
void h_28(double *state, double *unused, double *out_867974879344135509) {
   out_867974879344135509[0] = state[0];
}
void H_28(double *state, double *unused, double *out_7389948682309539342) {
   out_7389948682309539342[0] = 1;
   out_7389948682309539342[1] = 0;
   out_7389948682309539342[2] = 0;
   out_7389948682309539342[3] = 0;
   out_7389948682309539342[4] = 0;
   out_7389948682309539342[5] = 0;
   out_7389948682309539342[6] = 0;
   out_7389948682309539342[7] = 0;
   out_7389948682309539342[8] = 0;
}
void h_31(double *state, double *unused, double *out_3108056157845154358) {
   out_3108056157845154358[0] = state[8];
}
void H_31(double *state, double *unused, double *out_8742918684540494337) {
   out_8742918684540494337[0] = 0;
   out_8742918684540494337[1] = 0;
   out_8742918684540494337[2] = 0;
   out_8742918684540494337[3] = 0;
   out_8742918684540494337[4] = 0;
   out_8742918684540494337[5] = 0;
   out_8742918684540494337[6] = 0;
   out_8742918684540494337[7] = 0;
   out_8742918684540494337[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_7839115540077041400) {
  err_fun(nom_x, delta_x, out_7839115540077041400);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8789360280664216925) {
  inv_err_fun(nom_x, true_x, out_8789360280664216925);
}
void car_H_mod_fun(double *state, double *out_3857074257850587658) {
  H_mod_fun(state, out_3857074257850587658);
}
void car_f_fun(double *state, double dt, double *out_1451554595595577147) {
  f_fun(state,  dt, out_1451554595595577147);
}
void car_F_fun(double *state, double dt, double *out_4915036388253828548) {
  F_fun(state,  dt, out_4915036388253828548);
}
void car_h_25(double *state, double *unused, double *out_3265242826196283503) {
  h_25(state, unused, out_3265242826196283503);
}
void car_H_25(double *state, double *unused, double *out_5336113968061649579) {
  H_25(state, unused, out_5336113968061649579);
}
void car_h_24(double *state, double *unused, double *out_6166359686736355014) {
  h_24(state, unused, out_6166359686736355014);
}
void car_H_24(double *state, double *unused, double *out_7508763567067149145) {
  H_24(state, unused, out_7508763567067149145);
}
void car_h_30(double *state, double *unused, double *out_7720942483264379788) {
  h_30(state, unused, out_7720942483264379788);
}
void car_H_30(double *state, double *unused, double *out_2817781009554400952) {
  H_30(state, unused, out_2817781009554400952);
}
void car_h_26(double *state, double *unused, double *out_8664452336166042223) {
  h_26(state, unused, out_8664452336166042223);
}
void car_H_26(double *state, double *unused, double *out_9077617286935705803) {
  H_26(state, unused, out_9077617286935705803);
}
void car_h_27(double *state, double *unused, double *out_1736430441464562142) {
  h_27(state, unused, out_1736430441464562142);
}
void car_H_27(double *state, double *unused, double *out_4992544321354825863) {
  H_27(state, unused, out_4992544321354825863);
}
void car_h_29(double *state, double *unused, double *out_5724128322784326183) {
  h_29(state, unused, out_5724128322784326183);
}
void car_H_29(double *state, double *unused, double *out_2307549665240008768) {
  H_29(state, unused, out_2307549665240008768);
}
void car_h_28(double *state, double *unused, double *out_867974879344135509) {
  h_28(state, unused, out_867974879344135509);
}
void car_H_28(double *state, double *unused, double *out_7389948682309539342) {
  H_28(state, unused, out_7389948682309539342);
}
void car_h_31(double *state, double *unused, double *out_3108056157845154358) {
  h_31(state, unused, out_3108056157845154358);
}
void car_H_31(double *state, double *unused, double *out_8742918684540494337) {
  H_31(state, unused, out_8742918684540494337);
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
