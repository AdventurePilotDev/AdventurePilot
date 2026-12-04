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
void err_fun(double *nom_x, double *delta_x, double *out_4260830610287480065) {
   out_4260830610287480065[0] = delta_x[0] + nom_x[0];
   out_4260830610287480065[1] = delta_x[1] + nom_x[1];
   out_4260830610287480065[2] = delta_x[2] + nom_x[2];
   out_4260830610287480065[3] = delta_x[3] + nom_x[3];
   out_4260830610287480065[4] = delta_x[4] + nom_x[4];
   out_4260830610287480065[5] = delta_x[5] + nom_x[5];
   out_4260830610287480065[6] = delta_x[6] + nom_x[6];
   out_4260830610287480065[7] = delta_x[7] + nom_x[7];
   out_4260830610287480065[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3070092341713566622) {
   out_3070092341713566622[0] = -nom_x[0] + true_x[0];
   out_3070092341713566622[1] = -nom_x[1] + true_x[1];
   out_3070092341713566622[2] = -nom_x[2] + true_x[2];
   out_3070092341713566622[3] = -nom_x[3] + true_x[3];
   out_3070092341713566622[4] = -nom_x[4] + true_x[4];
   out_3070092341713566622[5] = -nom_x[5] + true_x[5];
   out_3070092341713566622[6] = -nom_x[6] + true_x[6];
   out_3070092341713566622[7] = -nom_x[7] + true_x[7];
   out_3070092341713566622[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_4350815416125077850) {
   out_4350815416125077850[0] = 1.0;
   out_4350815416125077850[1] = 0.0;
   out_4350815416125077850[2] = 0.0;
   out_4350815416125077850[3] = 0.0;
   out_4350815416125077850[4] = 0.0;
   out_4350815416125077850[5] = 0.0;
   out_4350815416125077850[6] = 0.0;
   out_4350815416125077850[7] = 0.0;
   out_4350815416125077850[8] = 0.0;
   out_4350815416125077850[9] = 0.0;
   out_4350815416125077850[10] = 1.0;
   out_4350815416125077850[11] = 0.0;
   out_4350815416125077850[12] = 0.0;
   out_4350815416125077850[13] = 0.0;
   out_4350815416125077850[14] = 0.0;
   out_4350815416125077850[15] = 0.0;
   out_4350815416125077850[16] = 0.0;
   out_4350815416125077850[17] = 0.0;
   out_4350815416125077850[18] = 0.0;
   out_4350815416125077850[19] = 0.0;
   out_4350815416125077850[20] = 1.0;
   out_4350815416125077850[21] = 0.0;
   out_4350815416125077850[22] = 0.0;
   out_4350815416125077850[23] = 0.0;
   out_4350815416125077850[24] = 0.0;
   out_4350815416125077850[25] = 0.0;
   out_4350815416125077850[26] = 0.0;
   out_4350815416125077850[27] = 0.0;
   out_4350815416125077850[28] = 0.0;
   out_4350815416125077850[29] = 0.0;
   out_4350815416125077850[30] = 1.0;
   out_4350815416125077850[31] = 0.0;
   out_4350815416125077850[32] = 0.0;
   out_4350815416125077850[33] = 0.0;
   out_4350815416125077850[34] = 0.0;
   out_4350815416125077850[35] = 0.0;
   out_4350815416125077850[36] = 0.0;
   out_4350815416125077850[37] = 0.0;
   out_4350815416125077850[38] = 0.0;
   out_4350815416125077850[39] = 0.0;
   out_4350815416125077850[40] = 1.0;
   out_4350815416125077850[41] = 0.0;
   out_4350815416125077850[42] = 0.0;
   out_4350815416125077850[43] = 0.0;
   out_4350815416125077850[44] = 0.0;
   out_4350815416125077850[45] = 0.0;
   out_4350815416125077850[46] = 0.0;
   out_4350815416125077850[47] = 0.0;
   out_4350815416125077850[48] = 0.0;
   out_4350815416125077850[49] = 0.0;
   out_4350815416125077850[50] = 1.0;
   out_4350815416125077850[51] = 0.0;
   out_4350815416125077850[52] = 0.0;
   out_4350815416125077850[53] = 0.0;
   out_4350815416125077850[54] = 0.0;
   out_4350815416125077850[55] = 0.0;
   out_4350815416125077850[56] = 0.0;
   out_4350815416125077850[57] = 0.0;
   out_4350815416125077850[58] = 0.0;
   out_4350815416125077850[59] = 0.0;
   out_4350815416125077850[60] = 1.0;
   out_4350815416125077850[61] = 0.0;
   out_4350815416125077850[62] = 0.0;
   out_4350815416125077850[63] = 0.0;
   out_4350815416125077850[64] = 0.0;
   out_4350815416125077850[65] = 0.0;
   out_4350815416125077850[66] = 0.0;
   out_4350815416125077850[67] = 0.0;
   out_4350815416125077850[68] = 0.0;
   out_4350815416125077850[69] = 0.0;
   out_4350815416125077850[70] = 1.0;
   out_4350815416125077850[71] = 0.0;
   out_4350815416125077850[72] = 0.0;
   out_4350815416125077850[73] = 0.0;
   out_4350815416125077850[74] = 0.0;
   out_4350815416125077850[75] = 0.0;
   out_4350815416125077850[76] = 0.0;
   out_4350815416125077850[77] = 0.0;
   out_4350815416125077850[78] = 0.0;
   out_4350815416125077850[79] = 0.0;
   out_4350815416125077850[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_1133592084626405498) {
   out_1133592084626405498[0] = state[0];
   out_1133592084626405498[1] = state[1];
   out_1133592084626405498[2] = state[2];
   out_1133592084626405498[3] = state[3];
   out_1133592084626405498[4] = state[4];
   out_1133592084626405498[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_1133592084626405498[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_1133592084626405498[7] = state[7];
   out_1133592084626405498[8] = state[8];
}
void F_fun(double *state, double dt, double *out_5227942553317573248) {
   out_5227942553317573248[0] = 1;
   out_5227942553317573248[1] = 0;
   out_5227942553317573248[2] = 0;
   out_5227942553317573248[3] = 0;
   out_5227942553317573248[4] = 0;
   out_5227942553317573248[5] = 0;
   out_5227942553317573248[6] = 0;
   out_5227942553317573248[7] = 0;
   out_5227942553317573248[8] = 0;
   out_5227942553317573248[9] = 0;
   out_5227942553317573248[10] = 1;
   out_5227942553317573248[11] = 0;
   out_5227942553317573248[12] = 0;
   out_5227942553317573248[13] = 0;
   out_5227942553317573248[14] = 0;
   out_5227942553317573248[15] = 0;
   out_5227942553317573248[16] = 0;
   out_5227942553317573248[17] = 0;
   out_5227942553317573248[18] = 0;
   out_5227942553317573248[19] = 0;
   out_5227942553317573248[20] = 1;
   out_5227942553317573248[21] = 0;
   out_5227942553317573248[22] = 0;
   out_5227942553317573248[23] = 0;
   out_5227942553317573248[24] = 0;
   out_5227942553317573248[25] = 0;
   out_5227942553317573248[26] = 0;
   out_5227942553317573248[27] = 0;
   out_5227942553317573248[28] = 0;
   out_5227942553317573248[29] = 0;
   out_5227942553317573248[30] = 1;
   out_5227942553317573248[31] = 0;
   out_5227942553317573248[32] = 0;
   out_5227942553317573248[33] = 0;
   out_5227942553317573248[34] = 0;
   out_5227942553317573248[35] = 0;
   out_5227942553317573248[36] = 0;
   out_5227942553317573248[37] = 0;
   out_5227942553317573248[38] = 0;
   out_5227942553317573248[39] = 0;
   out_5227942553317573248[40] = 1;
   out_5227942553317573248[41] = 0;
   out_5227942553317573248[42] = 0;
   out_5227942553317573248[43] = 0;
   out_5227942553317573248[44] = 0;
   out_5227942553317573248[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_5227942553317573248[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_5227942553317573248[47] = -dt*stiffness_front*state[0]/state[1];
   out_5227942553317573248[48] = -dt*stiffness_front*state[0]/state[1];
   out_5227942553317573248[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_5227942553317573248[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_5227942553317573248[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_5227942553317573248[52] = dt*stiffness_front*state[0]/state[1];
   out_5227942553317573248[53] = -9.8100000000000005*dt;
   out_5227942553317573248[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_5227942553317573248[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_5227942553317573248[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5227942553317573248[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5227942553317573248[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_5227942553317573248[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_5227942553317573248[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_5227942553317573248[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5227942553317573248[62] = 0;
   out_5227942553317573248[63] = 0;
   out_5227942553317573248[64] = 0;
   out_5227942553317573248[65] = 0;
   out_5227942553317573248[66] = 0;
   out_5227942553317573248[67] = 0;
   out_5227942553317573248[68] = 0;
   out_5227942553317573248[69] = 0;
   out_5227942553317573248[70] = 1;
   out_5227942553317573248[71] = 0;
   out_5227942553317573248[72] = 0;
   out_5227942553317573248[73] = 0;
   out_5227942553317573248[74] = 0;
   out_5227942553317573248[75] = 0;
   out_5227942553317573248[76] = 0;
   out_5227942553317573248[77] = 0;
   out_5227942553317573248[78] = 0;
   out_5227942553317573248[79] = 0;
   out_5227942553317573248[80] = 1;
}
void h_25(double *state, double *unused, double *out_2479512905115385578) {
   out_2479512905115385578[0] = state[6];
}
void H_25(double *state, double *unused, double *out_5117263178207285099) {
   out_5117263178207285099[0] = 0;
   out_5117263178207285099[1] = 0;
   out_5117263178207285099[2] = 0;
   out_5117263178207285099[3] = 0;
   out_5117263178207285099[4] = 0;
   out_5117263178207285099[5] = 0;
   out_5117263178207285099[6] = 1;
   out_5117263178207285099[7] = 0;
   out_5117263178207285099[8] = 0;
}
void h_24(double *state, double *unused, double *out_4200267031570022920) {
   out_4200267031570022920[0] = state[4];
   out_4200267031570022920[1] = state[5];
}
void H_24(double *state, double *unused, double *out_4554588487690095623) {
   out_4554588487690095623[0] = 0;
   out_4554588487690095623[1] = 0;
   out_4554588487690095623[2] = 0;
   out_4554588487690095623[3] = 0;
   out_4554588487690095623[4] = 1;
   out_4554588487690095623[5] = 0;
   out_4554588487690095623[6] = 0;
   out_4554588487690095623[7] = 0;
   out_4554588487690095623[8] = 0;
   out_4554588487690095623[9] = 0;
   out_4554588487690095623[10] = 0;
   out_4554588487690095623[11] = 0;
   out_4554588487690095623[12] = 0;
   out_4554588487690095623[13] = 0;
   out_4554588487690095623[14] = 1;
   out_4554588487690095623[15] = 0;
   out_4554588487690095623[16] = 0;
   out_4554588487690095623[17] = 0;
}
void h_30(double *state, double *unused, double *out_2754706967399891467) {
   out_2754706967399891467[0] = state[4];
}
void H_30(double *state, double *unused, double *out_8801784565374658319) {
   out_8801784565374658319[0] = 0;
   out_8801784565374658319[1] = 0;
   out_8801784565374658319[2] = 0;
   out_8801784565374658319[3] = 0;
   out_8801784565374658319[4] = 1;
   out_8801784565374658319[5] = 0;
   out_8801784565374658319[6] = 0;
   out_8801784565374658319[7] = 0;
   out_8801784565374658319[8] = 0;
}
void h_26(double *state, double *unused, double *out_3698216820301553902) {
   out_3698216820301553902[0] = state[7];
}
void H_26(double *state, double *unused, double *out_8858766497081341323) {
   out_8858766497081341323[0] = 0;
   out_8858766497081341323[1] = 0;
   out_8858766497081341323[2] = 0;
   out_8858766497081341323[3] = 0;
   out_8858766497081341323[4] = 0;
   out_8858766497081341323[5] = 0;
   out_8858766497081341323[6] = 0;
   out_8858766497081341323[7] = 1;
   out_8858766497081341323[8] = 0;
}
void h_27(double *state, double *unused, double *out_124892415693312073) {
   out_124892415693312073[0] = state[3];
}
void H_27(double *state, double *unused, double *out_7421365437150950080) {
   out_7421365437150950080[0] = 0;
   out_7421365437150950080[1] = 0;
   out_7421365437150950080[2] = 0;
   out_7421365437150950080[3] = 1;
   out_7421365437150950080[4] = 0;
   out_7421365437150950080[5] = 0;
   out_7421365437150950080[6] = 0;
   out_7421365437150950080[7] = 0;
   out_7421365437150950080[8] = 0;
}
void h_29(double *state, double *unused, double *out_7756380235060737112) {
   out_7756380235060737112[0] = state[1];
}
void H_29(double *state, double *unused, double *out_9134728164020501113) {
   out_9134728164020501113[0] = 0;
   out_9134728164020501113[1] = 1;
   out_9134728164020501113[2] = 0;
   out_9134728164020501113[3] = 0;
   out_9134728164020501113[4] = 0;
   out_9134728164020501113[5] = 0;
   out_9134728164020501113[6] = 0;
   out_9134728164020501113[7] = 0;
   out_9134728164020501113[8] = 0;
}
void h_28(double *state, double *unused, double *out_478423468983165444) {
   out_478423468983165444[0] = state[0];
}
void H_28(double *state, double *unused, double *out_4229616892619519929) {
   out_4229616892619519929[0] = 1;
   out_4229616892619519929[1] = 0;
   out_4229616892619519929[2] = 0;
   out_4229616892619519929[3] = 0;
   out_4229616892619519929[4] = 0;
   out_4229616892619519929[5] = 0;
   out_4229616892619519929[6] = 0;
   out_4229616892619519929[7] = 0;
   out_4229616892619519929[8] = 0;
}
void h_31(double *state, double *unused, double *out_8074291673709642679) {
   out_8074291673709642679[0] = state[8];
}
void H_31(double *state, double *unused, double *out_5086617216330324671) {
   out_5086617216330324671[0] = 0;
   out_5086617216330324671[1] = 0;
   out_5086617216330324671[2] = 0;
   out_5086617216330324671[3] = 0;
   out_5086617216330324671[4] = 0;
   out_5086617216330324671[5] = 0;
   out_5086617216330324671[6] = 0;
   out_5086617216330324671[7] = 0;
   out_5086617216330324671[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_4260830610287480065) {
  err_fun(nom_x, delta_x, out_4260830610287480065);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3070092341713566622) {
  inv_err_fun(nom_x, true_x, out_3070092341713566622);
}
void car_H_mod_fun(double *state, double *out_4350815416125077850) {
  H_mod_fun(state, out_4350815416125077850);
}
void car_f_fun(double *state, double dt, double *out_1133592084626405498) {
  f_fun(state,  dt, out_1133592084626405498);
}
void car_F_fun(double *state, double dt, double *out_5227942553317573248) {
  F_fun(state,  dt, out_5227942553317573248);
}
void car_h_25(double *state, double *unused, double *out_2479512905115385578) {
  h_25(state, unused, out_2479512905115385578);
}
void car_H_25(double *state, double *unused, double *out_5117263178207285099) {
  H_25(state, unused, out_5117263178207285099);
}
void car_h_24(double *state, double *unused, double *out_4200267031570022920) {
  h_24(state, unused, out_4200267031570022920);
}
void car_H_24(double *state, double *unused, double *out_4554588487690095623) {
  H_24(state, unused, out_4554588487690095623);
}
void car_h_30(double *state, double *unused, double *out_2754706967399891467) {
  h_30(state, unused, out_2754706967399891467);
}
void car_H_30(double *state, double *unused, double *out_8801784565374658319) {
  H_30(state, unused, out_8801784565374658319);
}
void car_h_26(double *state, double *unused, double *out_3698216820301553902) {
  h_26(state, unused, out_3698216820301553902);
}
void car_H_26(double *state, double *unused, double *out_8858766497081341323) {
  H_26(state, unused, out_8858766497081341323);
}
void car_h_27(double *state, double *unused, double *out_124892415693312073) {
  h_27(state, unused, out_124892415693312073);
}
void car_H_27(double *state, double *unused, double *out_7421365437150950080) {
  H_27(state, unused, out_7421365437150950080);
}
void car_h_29(double *state, double *unused, double *out_7756380235060737112) {
  h_29(state, unused, out_7756380235060737112);
}
void car_H_29(double *state, double *unused, double *out_9134728164020501113) {
  H_29(state, unused, out_9134728164020501113);
}
void car_h_28(double *state, double *unused, double *out_478423468983165444) {
  h_28(state, unused, out_478423468983165444);
}
void car_H_28(double *state, double *unused, double *out_4229616892619519929) {
  H_28(state, unused, out_4229616892619519929);
}
void car_h_31(double *state, double *unused, double *out_8074291673709642679) {
  h_31(state, unused, out_8074291673709642679);
}
void car_H_31(double *state, double *unused, double *out_5086617216330324671) {
  H_31(state, unused, out_5086617216330324671);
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
