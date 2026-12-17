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
void err_fun(double *nom_x, double *delta_x, double *out_4617884145146792832) {
   out_4617884145146792832[0] = delta_x[0] + nom_x[0];
   out_4617884145146792832[1] = delta_x[1] + nom_x[1];
   out_4617884145146792832[2] = delta_x[2] + nom_x[2];
   out_4617884145146792832[3] = delta_x[3] + nom_x[3];
   out_4617884145146792832[4] = delta_x[4] + nom_x[4];
   out_4617884145146792832[5] = delta_x[5] + nom_x[5];
   out_4617884145146792832[6] = delta_x[6] + nom_x[6];
   out_4617884145146792832[7] = delta_x[7] + nom_x[7];
   out_4617884145146792832[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8637715434594711498) {
   out_8637715434594711498[0] = -nom_x[0] + true_x[0];
   out_8637715434594711498[1] = -nom_x[1] + true_x[1];
   out_8637715434594711498[2] = -nom_x[2] + true_x[2];
   out_8637715434594711498[3] = -nom_x[3] + true_x[3];
   out_8637715434594711498[4] = -nom_x[4] + true_x[4];
   out_8637715434594711498[5] = -nom_x[5] + true_x[5];
   out_8637715434594711498[6] = -nom_x[6] + true_x[6];
   out_8637715434594711498[7] = -nom_x[7] + true_x[7];
   out_8637715434594711498[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_1417506594869276310) {
   out_1417506594869276310[0] = 1.0;
   out_1417506594869276310[1] = 0.0;
   out_1417506594869276310[2] = 0.0;
   out_1417506594869276310[3] = 0.0;
   out_1417506594869276310[4] = 0.0;
   out_1417506594869276310[5] = 0.0;
   out_1417506594869276310[6] = 0.0;
   out_1417506594869276310[7] = 0.0;
   out_1417506594869276310[8] = 0.0;
   out_1417506594869276310[9] = 0.0;
   out_1417506594869276310[10] = 1.0;
   out_1417506594869276310[11] = 0.0;
   out_1417506594869276310[12] = 0.0;
   out_1417506594869276310[13] = 0.0;
   out_1417506594869276310[14] = 0.0;
   out_1417506594869276310[15] = 0.0;
   out_1417506594869276310[16] = 0.0;
   out_1417506594869276310[17] = 0.0;
   out_1417506594869276310[18] = 0.0;
   out_1417506594869276310[19] = 0.0;
   out_1417506594869276310[20] = 1.0;
   out_1417506594869276310[21] = 0.0;
   out_1417506594869276310[22] = 0.0;
   out_1417506594869276310[23] = 0.0;
   out_1417506594869276310[24] = 0.0;
   out_1417506594869276310[25] = 0.0;
   out_1417506594869276310[26] = 0.0;
   out_1417506594869276310[27] = 0.0;
   out_1417506594869276310[28] = 0.0;
   out_1417506594869276310[29] = 0.0;
   out_1417506594869276310[30] = 1.0;
   out_1417506594869276310[31] = 0.0;
   out_1417506594869276310[32] = 0.0;
   out_1417506594869276310[33] = 0.0;
   out_1417506594869276310[34] = 0.0;
   out_1417506594869276310[35] = 0.0;
   out_1417506594869276310[36] = 0.0;
   out_1417506594869276310[37] = 0.0;
   out_1417506594869276310[38] = 0.0;
   out_1417506594869276310[39] = 0.0;
   out_1417506594869276310[40] = 1.0;
   out_1417506594869276310[41] = 0.0;
   out_1417506594869276310[42] = 0.0;
   out_1417506594869276310[43] = 0.0;
   out_1417506594869276310[44] = 0.0;
   out_1417506594869276310[45] = 0.0;
   out_1417506594869276310[46] = 0.0;
   out_1417506594869276310[47] = 0.0;
   out_1417506594869276310[48] = 0.0;
   out_1417506594869276310[49] = 0.0;
   out_1417506594869276310[50] = 1.0;
   out_1417506594869276310[51] = 0.0;
   out_1417506594869276310[52] = 0.0;
   out_1417506594869276310[53] = 0.0;
   out_1417506594869276310[54] = 0.0;
   out_1417506594869276310[55] = 0.0;
   out_1417506594869276310[56] = 0.0;
   out_1417506594869276310[57] = 0.0;
   out_1417506594869276310[58] = 0.0;
   out_1417506594869276310[59] = 0.0;
   out_1417506594869276310[60] = 1.0;
   out_1417506594869276310[61] = 0.0;
   out_1417506594869276310[62] = 0.0;
   out_1417506594869276310[63] = 0.0;
   out_1417506594869276310[64] = 0.0;
   out_1417506594869276310[65] = 0.0;
   out_1417506594869276310[66] = 0.0;
   out_1417506594869276310[67] = 0.0;
   out_1417506594869276310[68] = 0.0;
   out_1417506594869276310[69] = 0.0;
   out_1417506594869276310[70] = 1.0;
   out_1417506594869276310[71] = 0.0;
   out_1417506594869276310[72] = 0.0;
   out_1417506594869276310[73] = 0.0;
   out_1417506594869276310[74] = 0.0;
   out_1417506594869276310[75] = 0.0;
   out_1417506594869276310[76] = 0.0;
   out_1417506594869276310[77] = 0.0;
   out_1417506594869276310[78] = 0.0;
   out_1417506594869276310[79] = 0.0;
   out_1417506594869276310[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_6102209997242601595) {
   out_6102209997242601595[0] = state[0];
   out_6102209997242601595[1] = state[1];
   out_6102209997242601595[2] = state[2];
   out_6102209997242601595[3] = state[3];
   out_6102209997242601595[4] = state[4];
   out_6102209997242601595[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_6102209997242601595[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_6102209997242601595[7] = state[7];
   out_6102209997242601595[8] = state[8];
}
void F_fun(double *state, double dt, double *out_481509398232963983) {
   out_481509398232963983[0] = 1;
   out_481509398232963983[1] = 0;
   out_481509398232963983[2] = 0;
   out_481509398232963983[3] = 0;
   out_481509398232963983[4] = 0;
   out_481509398232963983[5] = 0;
   out_481509398232963983[6] = 0;
   out_481509398232963983[7] = 0;
   out_481509398232963983[8] = 0;
   out_481509398232963983[9] = 0;
   out_481509398232963983[10] = 1;
   out_481509398232963983[11] = 0;
   out_481509398232963983[12] = 0;
   out_481509398232963983[13] = 0;
   out_481509398232963983[14] = 0;
   out_481509398232963983[15] = 0;
   out_481509398232963983[16] = 0;
   out_481509398232963983[17] = 0;
   out_481509398232963983[18] = 0;
   out_481509398232963983[19] = 0;
   out_481509398232963983[20] = 1;
   out_481509398232963983[21] = 0;
   out_481509398232963983[22] = 0;
   out_481509398232963983[23] = 0;
   out_481509398232963983[24] = 0;
   out_481509398232963983[25] = 0;
   out_481509398232963983[26] = 0;
   out_481509398232963983[27] = 0;
   out_481509398232963983[28] = 0;
   out_481509398232963983[29] = 0;
   out_481509398232963983[30] = 1;
   out_481509398232963983[31] = 0;
   out_481509398232963983[32] = 0;
   out_481509398232963983[33] = 0;
   out_481509398232963983[34] = 0;
   out_481509398232963983[35] = 0;
   out_481509398232963983[36] = 0;
   out_481509398232963983[37] = 0;
   out_481509398232963983[38] = 0;
   out_481509398232963983[39] = 0;
   out_481509398232963983[40] = 1;
   out_481509398232963983[41] = 0;
   out_481509398232963983[42] = 0;
   out_481509398232963983[43] = 0;
   out_481509398232963983[44] = 0;
   out_481509398232963983[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_481509398232963983[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_481509398232963983[47] = -dt*stiffness_front*state[0]/state[1];
   out_481509398232963983[48] = -dt*stiffness_front*state[0]/state[1];
   out_481509398232963983[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_481509398232963983[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_481509398232963983[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_481509398232963983[52] = dt*stiffness_front*state[0]/state[1];
   out_481509398232963983[53] = -9.8100000000000005*dt;
   out_481509398232963983[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_481509398232963983[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_481509398232963983[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_481509398232963983[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_481509398232963983[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_481509398232963983[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_481509398232963983[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_481509398232963983[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_481509398232963983[62] = 0;
   out_481509398232963983[63] = 0;
   out_481509398232963983[64] = 0;
   out_481509398232963983[65] = 0;
   out_481509398232963983[66] = 0;
   out_481509398232963983[67] = 0;
   out_481509398232963983[68] = 0;
   out_481509398232963983[69] = 0;
   out_481509398232963983[70] = 1;
   out_481509398232963983[71] = 0;
   out_481509398232963983[72] = 0;
   out_481509398232963983[73] = 0;
   out_481509398232963983[74] = 0;
   out_481509398232963983[75] = 0;
   out_481509398232963983[76] = 0;
   out_481509398232963983[77] = 0;
   out_481509398232963983[78] = 0;
   out_481509398232963983[79] = 0;
   out_481509398232963983[80] = 1;
}
void h_25(double *state, double *unused, double *out_9112432893976621426) {
   out_9112432893976621426[0] = state[6];
}
void H_25(double *state, double *unused, double *out_4402663885404877087) {
   out_4402663885404877087[0] = 0;
   out_4402663885404877087[1] = 0;
   out_4402663885404877087[2] = 0;
   out_4402663885404877087[3] = 0;
   out_4402663885404877087[4] = 0;
   out_4402663885404877087[5] = 0;
   out_4402663885404877087[6] = 1;
   out_4402663885404877087[7] = 0;
   out_4402663885404877087[8] = 0;
}
void h_24(double *state, double *unused, double *out_1389169605194493916) {
   out_1389169605194493916[0] = state[4];
   out_1389169605194493916[1] = state[5];
}
void H_24(double *state, double *unused, double *out_870830397508135507) {
   out_870830397508135507[0] = 0;
   out_870830397508135507[1] = 0;
   out_870830397508135507[2] = 0;
   out_870830397508135507[3] = 0;
   out_870830397508135507[4] = 1;
   out_870830397508135507[5] = 0;
   out_870830397508135507[6] = 0;
   out_870830397508135507[7] = 0;
   out_870830397508135507[8] = 0;
   out_870830397508135507[9] = 0;
   out_870830397508135507[10] = 0;
   out_870830397508135507[11] = 0;
   out_870830397508135507[12] = 0;
   out_870830397508135507[13] = 0;
   out_870830397508135507[14] = 1;
   out_870830397508135507[15] = 0;
   out_870830397508135507[16] = 0;
   out_870830397508135507[17] = 0;
}
void h_30(double *state, double *unused, double *out_9059117117448424301) {
   out_9059117117448424301[0] = state[4];
}
void H_30(double *state, double *unused, double *out_1884330926897628460) {
   out_1884330926897628460[0] = 0;
   out_1884330926897628460[1] = 0;
   out_1884330926897628460[2] = 0;
   out_1884330926897628460[3] = 0;
   out_1884330926897628460[4] = 1;
   out_1884330926897628460[5] = 0;
   out_1884330926897628460[6] = 0;
   out_1884330926897628460[7] = 0;
   out_1884330926897628460[8] = 0;
}
void h_26(double *state, double *unused, double *out_3285107520527932925) {
   out_3285107520527932925[0] = state[7];
}
void H_26(double *state, double *unused, double *out_8144167204278933311) {
   out_8144167204278933311[0] = 0;
   out_8144167204278933311[1] = 0;
   out_8144167204278933311[2] = 0;
   out_8144167204278933311[3] = 0;
   out_8144167204278933311[4] = 0;
   out_8144167204278933311[5] = 0;
   out_8144167204278933311[6] = 0;
   out_8144167204278933311[7] = 1;
   out_8144167204278933311[8] = 0;
}
void h_27(double *state, double *unused, double *out_4332637912072084545) {
   out_4332637912072084545[0] = state[3];
}
void H_27(double *state, double *unused, double *out_4059094238698053371) {
   out_4059094238698053371[0] = 0;
   out_4059094238698053371[1] = 0;
   out_4059094238698053371[2] = 0;
   out_4059094238698053371[3] = 1;
   out_4059094238698053371[4] = 0;
   out_4059094238698053371[5] = 0;
   out_4059094238698053371[6] = 0;
   out_4059094238698053371[7] = 0;
   out_4059094238698053371[8] = 0;
}
void h_29(double *state, double *unused, double *out_5093545766802430323) {
   out_5093545766802430323[0] = state[1];
}
void H_29(double *state, double *unused, double *out_1374099582583236276) {
   out_1374099582583236276[0] = 0;
   out_1374099582583236276[1] = 1;
   out_1374099582583236276[2] = 0;
   out_1374099582583236276[3] = 0;
   out_1374099582583236276[4] = 0;
   out_1374099582583236276[5] = 0;
   out_1374099582583236276[6] = 0;
   out_1374099582583236276[7] = 0;
   out_1374099582583236276[8] = 0;
}
void h_28(double *state, double *unused, double *out_3729322027395607028) {
   out_3729322027395607028[0] = state[0];
}
void H_28(double *state, double *unused, double *out_6456498599652766850) {
   out_6456498599652766850[0] = 1;
   out_6456498599652766850[1] = 0;
   out_6456498599652766850[2] = 0;
   out_6456498599652766850[3] = 0;
   out_6456498599652766850[4] = 0;
   out_6456498599652766850[5] = 0;
   out_6456498599652766850[6] = 0;
   out_6456498599652766850[7] = 0;
   out_6456498599652766850[8] = 0;
}
void h_31(double *state, double *unused, double *out_6164706903621136465) {
   out_6164706903621136465[0] = state[8];
}
void H_31(double *state, double *unused, double *out_8770375306512284787) {
   out_8770375306512284787[0] = 0;
   out_8770375306512284787[1] = 0;
   out_8770375306512284787[2] = 0;
   out_8770375306512284787[3] = 0;
   out_8770375306512284787[4] = 0;
   out_8770375306512284787[5] = 0;
   out_8770375306512284787[6] = 0;
   out_8770375306512284787[7] = 0;
   out_8770375306512284787[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_4617884145146792832) {
  err_fun(nom_x, delta_x, out_4617884145146792832);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8637715434594711498) {
  inv_err_fun(nom_x, true_x, out_8637715434594711498);
}
void car_H_mod_fun(double *state, double *out_1417506594869276310) {
  H_mod_fun(state, out_1417506594869276310);
}
void car_f_fun(double *state, double dt, double *out_6102209997242601595) {
  f_fun(state,  dt, out_6102209997242601595);
}
void car_F_fun(double *state, double dt, double *out_481509398232963983) {
  F_fun(state,  dt, out_481509398232963983);
}
void car_h_25(double *state, double *unused, double *out_9112432893976621426) {
  h_25(state, unused, out_9112432893976621426);
}
void car_H_25(double *state, double *unused, double *out_4402663885404877087) {
  H_25(state, unused, out_4402663885404877087);
}
void car_h_24(double *state, double *unused, double *out_1389169605194493916) {
  h_24(state, unused, out_1389169605194493916);
}
void car_H_24(double *state, double *unused, double *out_870830397508135507) {
  H_24(state, unused, out_870830397508135507);
}
void car_h_30(double *state, double *unused, double *out_9059117117448424301) {
  h_30(state, unused, out_9059117117448424301);
}
void car_H_30(double *state, double *unused, double *out_1884330926897628460) {
  H_30(state, unused, out_1884330926897628460);
}
void car_h_26(double *state, double *unused, double *out_3285107520527932925) {
  h_26(state, unused, out_3285107520527932925);
}
void car_H_26(double *state, double *unused, double *out_8144167204278933311) {
  H_26(state, unused, out_8144167204278933311);
}
void car_h_27(double *state, double *unused, double *out_4332637912072084545) {
  h_27(state, unused, out_4332637912072084545);
}
void car_H_27(double *state, double *unused, double *out_4059094238698053371) {
  H_27(state, unused, out_4059094238698053371);
}
void car_h_29(double *state, double *unused, double *out_5093545766802430323) {
  h_29(state, unused, out_5093545766802430323);
}
void car_H_29(double *state, double *unused, double *out_1374099582583236276) {
  H_29(state, unused, out_1374099582583236276);
}
void car_h_28(double *state, double *unused, double *out_3729322027395607028) {
  h_28(state, unused, out_3729322027395607028);
}
void car_H_28(double *state, double *unused, double *out_6456498599652766850) {
  H_28(state, unused, out_6456498599652766850);
}
void car_h_31(double *state, double *unused, double *out_6164706903621136465) {
  h_31(state, unused, out_6164706903621136465);
}
void car_H_31(double *state, double *unused, double *out_8770375306512284787) {
  H_31(state, unused, out_8770375306512284787);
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
