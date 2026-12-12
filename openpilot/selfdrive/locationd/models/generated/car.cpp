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
void err_fun(double *nom_x, double *delta_x, double *out_4154099564133242242) {
   out_4154099564133242242[0] = delta_x[0] + nom_x[0];
   out_4154099564133242242[1] = delta_x[1] + nom_x[1];
   out_4154099564133242242[2] = delta_x[2] + nom_x[2];
   out_4154099564133242242[3] = delta_x[3] + nom_x[3];
   out_4154099564133242242[4] = delta_x[4] + nom_x[4];
   out_4154099564133242242[5] = delta_x[5] + nom_x[5];
   out_4154099564133242242[6] = delta_x[6] + nom_x[6];
   out_4154099564133242242[7] = delta_x[7] + nom_x[7];
   out_4154099564133242242[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8230082747327284172) {
   out_8230082747327284172[0] = -nom_x[0] + true_x[0];
   out_8230082747327284172[1] = -nom_x[1] + true_x[1];
   out_8230082747327284172[2] = -nom_x[2] + true_x[2];
   out_8230082747327284172[3] = -nom_x[3] + true_x[3];
   out_8230082747327284172[4] = -nom_x[4] + true_x[4];
   out_8230082747327284172[5] = -nom_x[5] + true_x[5];
   out_8230082747327284172[6] = -nom_x[6] + true_x[6];
   out_8230082747327284172[7] = -nom_x[7] + true_x[7];
   out_8230082747327284172[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_5309884964751124413) {
   out_5309884964751124413[0] = 1.0;
   out_5309884964751124413[1] = 0.0;
   out_5309884964751124413[2] = 0.0;
   out_5309884964751124413[3] = 0.0;
   out_5309884964751124413[4] = 0.0;
   out_5309884964751124413[5] = 0.0;
   out_5309884964751124413[6] = 0.0;
   out_5309884964751124413[7] = 0.0;
   out_5309884964751124413[8] = 0.0;
   out_5309884964751124413[9] = 0.0;
   out_5309884964751124413[10] = 1.0;
   out_5309884964751124413[11] = 0.0;
   out_5309884964751124413[12] = 0.0;
   out_5309884964751124413[13] = 0.0;
   out_5309884964751124413[14] = 0.0;
   out_5309884964751124413[15] = 0.0;
   out_5309884964751124413[16] = 0.0;
   out_5309884964751124413[17] = 0.0;
   out_5309884964751124413[18] = 0.0;
   out_5309884964751124413[19] = 0.0;
   out_5309884964751124413[20] = 1.0;
   out_5309884964751124413[21] = 0.0;
   out_5309884964751124413[22] = 0.0;
   out_5309884964751124413[23] = 0.0;
   out_5309884964751124413[24] = 0.0;
   out_5309884964751124413[25] = 0.0;
   out_5309884964751124413[26] = 0.0;
   out_5309884964751124413[27] = 0.0;
   out_5309884964751124413[28] = 0.0;
   out_5309884964751124413[29] = 0.0;
   out_5309884964751124413[30] = 1.0;
   out_5309884964751124413[31] = 0.0;
   out_5309884964751124413[32] = 0.0;
   out_5309884964751124413[33] = 0.0;
   out_5309884964751124413[34] = 0.0;
   out_5309884964751124413[35] = 0.0;
   out_5309884964751124413[36] = 0.0;
   out_5309884964751124413[37] = 0.0;
   out_5309884964751124413[38] = 0.0;
   out_5309884964751124413[39] = 0.0;
   out_5309884964751124413[40] = 1.0;
   out_5309884964751124413[41] = 0.0;
   out_5309884964751124413[42] = 0.0;
   out_5309884964751124413[43] = 0.0;
   out_5309884964751124413[44] = 0.0;
   out_5309884964751124413[45] = 0.0;
   out_5309884964751124413[46] = 0.0;
   out_5309884964751124413[47] = 0.0;
   out_5309884964751124413[48] = 0.0;
   out_5309884964751124413[49] = 0.0;
   out_5309884964751124413[50] = 1.0;
   out_5309884964751124413[51] = 0.0;
   out_5309884964751124413[52] = 0.0;
   out_5309884964751124413[53] = 0.0;
   out_5309884964751124413[54] = 0.0;
   out_5309884964751124413[55] = 0.0;
   out_5309884964751124413[56] = 0.0;
   out_5309884964751124413[57] = 0.0;
   out_5309884964751124413[58] = 0.0;
   out_5309884964751124413[59] = 0.0;
   out_5309884964751124413[60] = 1.0;
   out_5309884964751124413[61] = 0.0;
   out_5309884964751124413[62] = 0.0;
   out_5309884964751124413[63] = 0.0;
   out_5309884964751124413[64] = 0.0;
   out_5309884964751124413[65] = 0.0;
   out_5309884964751124413[66] = 0.0;
   out_5309884964751124413[67] = 0.0;
   out_5309884964751124413[68] = 0.0;
   out_5309884964751124413[69] = 0.0;
   out_5309884964751124413[70] = 1.0;
   out_5309884964751124413[71] = 0.0;
   out_5309884964751124413[72] = 0.0;
   out_5309884964751124413[73] = 0.0;
   out_5309884964751124413[74] = 0.0;
   out_5309884964751124413[75] = 0.0;
   out_5309884964751124413[76] = 0.0;
   out_5309884964751124413[77] = 0.0;
   out_5309884964751124413[78] = 0.0;
   out_5309884964751124413[79] = 0.0;
   out_5309884964751124413[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_6473515135026886340) {
   out_6473515135026886340[0] = state[0];
   out_6473515135026886340[1] = state[1];
   out_6473515135026886340[2] = state[2];
   out_6473515135026886340[3] = state[3];
   out_6473515135026886340[4] = state[4];
   out_6473515135026886340[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_6473515135026886340[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_6473515135026886340[7] = state[7];
   out_6473515135026886340[8] = state[8];
}
void F_fun(double *state, double dt, double *out_550439096397223316) {
   out_550439096397223316[0] = 1;
   out_550439096397223316[1] = 0;
   out_550439096397223316[2] = 0;
   out_550439096397223316[3] = 0;
   out_550439096397223316[4] = 0;
   out_550439096397223316[5] = 0;
   out_550439096397223316[6] = 0;
   out_550439096397223316[7] = 0;
   out_550439096397223316[8] = 0;
   out_550439096397223316[9] = 0;
   out_550439096397223316[10] = 1;
   out_550439096397223316[11] = 0;
   out_550439096397223316[12] = 0;
   out_550439096397223316[13] = 0;
   out_550439096397223316[14] = 0;
   out_550439096397223316[15] = 0;
   out_550439096397223316[16] = 0;
   out_550439096397223316[17] = 0;
   out_550439096397223316[18] = 0;
   out_550439096397223316[19] = 0;
   out_550439096397223316[20] = 1;
   out_550439096397223316[21] = 0;
   out_550439096397223316[22] = 0;
   out_550439096397223316[23] = 0;
   out_550439096397223316[24] = 0;
   out_550439096397223316[25] = 0;
   out_550439096397223316[26] = 0;
   out_550439096397223316[27] = 0;
   out_550439096397223316[28] = 0;
   out_550439096397223316[29] = 0;
   out_550439096397223316[30] = 1;
   out_550439096397223316[31] = 0;
   out_550439096397223316[32] = 0;
   out_550439096397223316[33] = 0;
   out_550439096397223316[34] = 0;
   out_550439096397223316[35] = 0;
   out_550439096397223316[36] = 0;
   out_550439096397223316[37] = 0;
   out_550439096397223316[38] = 0;
   out_550439096397223316[39] = 0;
   out_550439096397223316[40] = 1;
   out_550439096397223316[41] = 0;
   out_550439096397223316[42] = 0;
   out_550439096397223316[43] = 0;
   out_550439096397223316[44] = 0;
   out_550439096397223316[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_550439096397223316[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_550439096397223316[47] = -dt*stiffness_front*state[0]/state[1];
   out_550439096397223316[48] = -dt*stiffness_front*state[0]/state[1];
   out_550439096397223316[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_550439096397223316[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_550439096397223316[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_550439096397223316[52] = dt*stiffness_front*state[0]/state[1];
   out_550439096397223316[53] = -9.8100000000000005*dt;
   out_550439096397223316[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_550439096397223316[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_550439096397223316[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_550439096397223316[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_550439096397223316[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_550439096397223316[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_550439096397223316[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_550439096397223316[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_550439096397223316[62] = 0;
   out_550439096397223316[63] = 0;
   out_550439096397223316[64] = 0;
   out_550439096397223316[65] = 0;
   out_550439096397223316[66] = 0;
   out_550439096397223316[67] = 0;
   out_550439096397223316[68] = 0;
   out_550439096397223316[69] = 0;
   out_550439096397223316[70] = 1;
   out_550439096397223316[71] = 0;
   out_550439096397223316[72] = 0;
   out_550439096397223316[73] = 0;
   out_550439096397223316[74] = 0;
   out_550439096397223316[75] = 0;
   out_550439096397223316[76] = 0;
   out_550439096397223316[77] = 0;
   out_550439096397223316[78] = 0;
   out_550439096397223316[79] = 0;
   out_550439096397223316[80] = 1;
}
void h_25(double *state, double *unused, double *out_1119159870966402026) {
   out_1119159870966402026[0] = state[6];
}
void H_25(double *state, double *unused, double *out_2215866691958727905) {
   out_2215866691958727905[0] = 0;
   out_2215866691958727905[1] = 0;
   out_2215866691958727905[2] = 0;
   out_2215866691958727905[3] = 0;
   out_2215866691958727905[4] = 0;
   out_2215866691958727905[5] = 0;
   out_2215866691958727905[6] = 1;
   out_2215866691958727905[7] = 0;
   out_2215866691958727905[8] = 0;
}
void h_24(double *state, double *unused, double *out_3041137514807183237) {
   out_3041137514807183237[0] = state[4];
   out_3041137514807183237[1] = state[5];
}
void H_24(double *state, double *unused, double *out_4388516290964227471) {
   out_4388516290964227471[0] = 0;
   out_4388516290964227471[1] = 0;
   out_4388516290964227471[2] = 0;
   out_4388516290964227471[3] = 0;
   out_4388516290964227471[4] = 1;
   out_4388516290964227471[5] = 0;
   out_4388516290964227471[6] = 0;
   out_4388516290964227471[7] = 0;
   out_4388516290964227471[8] = 0;
   out_4388516290964227471[9] = 0;
   out_4388516290964227471[10] = 0;
   out_4388516290964227471[11] = 0;
   out_4388516290964227471[12] = 0;
   out_4388516290964227471[13] = 0;
   out_4388516290964227471[14] = 1;
   out_4388516290964227471[15] = 0;
   out_4388516290964227471[16] = 0;
   out_4388516290964227471[17] = 0;
}
void h_30(double *state, double *unused, double *out_3122010843666836957) {
   out_3122010843666836957[0] = state[4];
}
void H_30(double *state, double *unused, double *out_302466266548520722) {
   out_302466266548520722[0] = 0;
   out_302466266548520722[1] = 0;
   out_302466266548520722[2] = 0;
   out_302466266548520722[3] = 0;
   out_302466266548520722[4] = 1;
   out_302466266548520722[5] = 0;
   out_302466266548520722[6] = 0;
   out_302466266548520722[7] = 0;
   out_302466266548520722[8] = 0;
}
void h_26(double *state, double *unused, double *out_6342764058035873894) {
   out_6342764058035873894[0] = state[7];
}
void H_26(double *state, double *unused, double *out_5957370010832784129) {
   out_5957370010832784129[0] = 0;
   out_5957370010832784129[1] = 0;
   out_5957370010832784129[2] = 0;
   out_5957370010832784129[3] = 0;
   out_5957370010832784129[4] = 0;
   out_5957370010832784129[5] = 0;
   out_5957370010832784129[6] = 0;
   out_5957370010832784129[7] = 1;
   out_5957370010832784129[8] = 0;
}
void h_27(double *state, double *unused, double *out_3882513396694443619) {
   out_3882513396694443619[0] = state[3];
}
void H_27(double *state, double *unused, double *out_4519968950902392886) {
   out_4519968950902392886[0] = 0;
   out_4519968950902392886[1] = 0;
   out_4519968950902392886[2] = 0;
   out_4519968950902392886[3] = 1;
   out_4519968950902392886[4] = 0;
   out_4519968950902392886[5] = 0;
   out_4519968950902392886[6] = 0;
   out_4519968950902392886[7] = 0;
   out_4519968950902392886[8] = 0;
}
void h_29(double *state, double *unused, double *out_3880751860126228822) {
   out_3880751860126228822[0] = state[1];
}
void H_29(double *state, double *unused, double *out_6233331677771943919) {
   out_6233331677771943919[0] = 0;
   out_6233331677771943919[1] = 1;
   out_6233331677771943919[2] = 0;
   out_6233331677771943919[3] = 0;
   out_6233331677771943919[4] = 0;
   out_6233331677771943919[5] = 0;
   out_6233331677771943919[6] = 0;
   out_6233331677771943919[7] = 0;
   out_6233331677771943919[8] = 0;
}
void h_28(double *state, double *unused, double *out_845727345250110934) {
   out_845727345250110934[0] = state[0];
}
void H_28(double *state, double *unused, double *out_4269701406206617668) {
   out_4269701406206617668[0] = 1;
   out_4269701406206617668[1] = 0;
   out_4269701406206617668[2] = 0;
   out_4269701406206617668[3] = 0;
   out_4269701406206617668[4] = 0;
   out_4269701406206617668[5] = 0;
   out_4269701406206617668[6] = 0;
   out_4269701406206617668[7] = 0;
   out_4269701406206617668[8] = 0;
}
void h_31(double *state, double *unused, double *out_331471521662481141) {
   out_331471521662481141[0] = state[8];
}
void H_31(double *state, double *unused, double *out_6583578113066135605) {
   out_6583578113066135605[0] = 0;
   out_6583578113066135605[1] = 0;
   out_6583578113066135605[2] = 0;
   out_6583578113066135605[3] = 0;
   out_6583578113066135605[4] = 0;
   out_6583578113066135605[5] = 0;
   out_6583578113066135605[6] = 0;
   out_6583578113066135605[7] = 0;
   out_6583578113066135605[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_4154099564133242242) {
  err_fun(nom_x, delta_x, out_4154099564133242242);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8230082747327284172) {
  inv_err_fun(nom_x, true_x, out_8230082747327284172);
}
void car_H_mod_fun(double *state, double *out_5309884964751124413) {
  H_mod_fun(state, out_5309884964751124413);
}
void car_f_fun(double *state, double dt, double *out_6473515135026886340) {
  f_fun(state,  dt, out_6473515135026886340);
}
void car_F_fun(double *state, double dt, double *out_550439096397223316) {
  F_fun(state,  dt, out_550439096397223316);
}
void car_h_25(double *state, double *unused, double *out_1119159870966402026) {
  h_25(state, unused, out_1119159870966402026);
}
void car_H_25(double *state, double *unused, double *out_2215866691958727905) {
  H_25(state, unused, out_2215866691958727905);
}
void car_h_24(double *state, double *unused, double *out_3041137514807183237) {
  h_24(state, unused, out_3041137514807183237);
}
void car_H_24(double *state, double *unused, double *out_4388516290964227471) {
  H_24(state, unused, out_4388516290964227471);
}
void car_h_30(double *state, double *unused, double *out_3122010843666836957) {
  h_30(state, unused, out_3122010843666836957);
}
void car_H_30(double *state, double *unused, double *out_302466266548520722) {
  H_30(state, unused, out_302466266548520722);
}
void car_h_26(double *state, double *unused, double *out_6342764058035873894) {
  h_26(state, unused, out_6342764058035873894);
}
void car_H_26(double *state, double *unused, double *out_5957370010832784129) {
  H_26(state, unused, out_5957370010832784129);
}
void car_h_27(double *state, double *unused, double *out_3882513396694443619) {
  h_27(state, unused, out_3882513396694443619);
}
void car_H_27(double *state, double *unused, double *out_4519968950902392886) {
  H_27(state, unused, out_4519968950902392886);
}
void car_h_29(double *state, double *unused, double *out_3880751860126228822) {
  h_29(state, unused, out_3880751860126228822);
}
void car_H_29(double *state, double *unused, double *out_6233331677771943919) {
  H_29(state, unused, out_6233331677771943919);
}
void car_h_28(double *state, double *unused, double *out_845727345250110934) {
  h_28(state, unused, out_845727345250110934);
}
void car_H_28(double *state, double *unused, double *out_4269701406206617668) {
  H_28(state, unused, out_4269701406206617668);
}
void car_h_31(double *state, double *unused, double *out_331471521662481141) {
  h_31(state, unused, out_331471521662481141);
}
void car_H_31(double *state, double *unused, double *out_6583578113066135605) {
  H_31(state, unused, out_6583578113066135605);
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
