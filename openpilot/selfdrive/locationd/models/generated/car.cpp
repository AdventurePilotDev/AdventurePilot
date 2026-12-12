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
void err_fun(double *nom_x, double *delta_x, double *out_3372348420631282884) {
   out_3372348420631282884[0] = delta_x[0] + nom_x[0];
   out_3372348420631282884[1] = delta_x[1] + nom_x[1];
   out_3372348420631282884[2] = delta_x[2] + nom_x[2];
   out_3372348420631282884[3] = delta_x[3] + nom_x[3];
   out_3372348420631282884[4] = delta_x[4] + nom_x[4];
   out_3372348420631282884[5] = delta_x[5] + nom_x[5];
   out_3372348420631282884[6] = delta_x[6] + nom_x[6];
   out_3372348420631282884[7] = delta_x[7] + nom_x[7];
   out_3372348420631282884[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_2294297814446988138) {
   out_2294297814446988138[0] = -nom_x[0] + true_x[0];
   out_2294297814446988138[1] = -nom_x[1] + true_x[1];
   out_2294297814446988138[2] = -nom_x[2] + true_x[2];
   out_2294297814446988138[3] = -nom_x[3] + true_x[3];
   out_2294297814446988138[4] = -nom_x[4] + true_x[4];
   out_2294297814446988138[5] = -nom_x[5] + true_x[5];
   out_2294297814446988138[6] = -nom_x[6] + true_x[6];
   out_2294297814446988138[7] = -nom_x[7] + true_x[7];
   out_2294297814446988138[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_5724595532577966348) {
   out_5724595532577966348[0] = 1.0;
   out_5724595532577966348[1] = 0.0;
   out_5724595532577966348[2] = 0.0;
   out_5724595532577966348[3] = 0.0;
   out_5724595532577966348[4] = 0.0;
   out_5724595532577966348[5] = 0.0;
   out_5724595532577966348[6] = 0.0;
   out_5724595532577966348[7] = 0.0;
   out_5724595532577966348[8] = 0.0;
   out_5724595532577966348[9] = 0.0;
   out_5724595532577966348[10] = 1.0;
   out_5724595532577966348[11] = 0.0;
   out_5724595532577966348[12] = 0.0;
   out_5724595532577966348[13] = 0.0;
   out_5724595532577966348[14] = 0.0;
   out_5724595532577966348[15] = 0.0;
   out_5724595532577966348[16] = 0.0;
   out_5724595532577966348[17] = 0.0;
   out_5724595532577966348[18] = 0.0;
   out_5724595532577966348[19] = 0.0;
   out_5724595532577966348[20] = 1.0;
   out_5724595532577966348[21] = 0.0;
   out_5724595532577966348[22] = 0.0;
   out_5724595532577966348[23] = 0.0;
   out_5724595532577966348[24] = 0.0;
   out_5724595532577966348[25] = 0.0;
   out_5724595532577966348[26] = 0.0;
   out_5724595532577966348[27] = 0.0;
   out_5724595532577966348[28] = 0.0;
   out_5724595532577966348[29] = 0.0;
   out_5724595532577966348[30] = 1.0;
   out_5724595532577966348[31] = 0.0;
   out_5724595532577966348[32] = 0.0;
   out_5724595532577966348[33] = 0.0;
   out_5724595532577966348[34] = 0.0;
   out_5724595532577966348[35] = 0.0;
   out_5724595532577966348[36] = 0.0;
   out_5724595532577966348[37] = 0.0;
   out_5724595532577966348[38] = 0.0;
   out_5724595532577966348[39] = 0.0;
   out_5724595532577966348[40] = 1.0;
   out_5724595532577966348[41] = 0.0;
   out_5724595532577966348[42] = 0.0;
   out_5724595532577966348[43] = 0.0;
   out_5724595532577966348[44] = 0.0;
   out_5724595532577966348[45] = 0.0;
   out_5724595532577966348[46] = 0.0;
   out_5724595532577966348[47] = 0.0;
   out_5724595532577966348[48] = 0.0;
   out_5724595532577966348[49] = 0.0;
   out_5724595532577966348[50] = 1.0;
   out_5724595532577966348[51] = 0.0;
   out_5724595532577966348[52] = 0.0;
   out_5724595532577966348[53] = 0.0;
   out_5724595532577966348[54] = 0.0;
   out_5724595532577966348[55] = 0.0;
   out_5724595532577966348[56] = 0.0;
   out_5724595532577966348[57] = 0.0;
   out_5724595532577966348[58] = 0.0;
   out_5724595532577966348[59] = 0.0;
   out_5724595532577966348[60] = 1.0;
   out_5724595532577966348[61] = 0.0;
   out_5724595532577966348[62] = 0.0;
   out_5724595532577966348[63] = 0.0;
   out_5724595532577966348[64] = 0.0;
   out_5724595532577966348[65] = 0.0;
   out_5724595532577966348[66] = 0.0;
   out_5724595532577966348[67] = 0.0;
   out_5724595532577966348[68] = 0.0;
   out_5724595532577966348[69] = 0.0;
   out_5724595532577966348[70] = 1.0;
   out_5724595532577966348[71] = 0.0;
   out_5724595532577966348[72] = 0.0;
   out_5724595532577966348[73] = 0.0;
   out_5724595532577966348[74] = 0.0;
   out_5724595532577966348[75] = 0.0;
   out_5724595532577966348[76] = 0.0;
   out_5724595532577966348[77] = 0.0;
   out_5724595532577966348[78] = 0.0;
   out_5724595532577966348[79] = 0.0;
   out_5724595532577966348[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_190599244303908648) {
   out_190599244303908648[0] = state[0];
   out_190599244303908648[1] = state[1];
   out_190599244303908648[2] = state[2];
   out_190599244303908648[3] = state[3];
   out_190599244303908648[4] = state[4];
   out_190599244303908648[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_190599244303908648[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_190599244303908648[7] = state[7];
   out_190599244303908648[8] = state[8];
}
void F_fun(double *state, double dt, double *out_3060414274862282960) {
   out_3060414274862282960[0] = 1;
   out_3060414274862282960[1] = 0;
   out_3060414274862282960[2] = 0;
   out_3060414274862282960[3] = 0;
   out_3060414274862282960[4] = 0;
   out_3060414274862282960[5] = 0;
   out_3060414274862282960[6] = 0;
   out_3060414274862282960[7] = 0;
   out_3060414274862282960[8] = 0;
   out_3060414274862282960[9] = 0;
   out_3060414274862282960[10] = 1;
   out_3060414274862282960[11] = 0;
   out_3060414274862282960[12] = 0;
   out_3060414274862282960[13] = 0;
   out_3060414274862282960[14] = 0;
   out_3060414274862282960[15] = 0;
   out_3060414274862282960[16] = 0;
   out_3060414274862282960[17] = 0;
   out_3060414274862282960[18] = 0;
   out_3060414274862282960[19] = 0;
   out_3060414274862282960[20] = 1;
   out_3060414274862282960[21] = 0;
   out_3060414274862282960[22] = 0;
   out_3060414274862282960[23] = 0;
   out_3060414274862282960[24] = 0;
   out_3060414274862282960[25] = 0;
   out_3060414274862282960[26] = 0;
   out_3060414274862282960[27] = 0;
   out_3060414274862282960[28] = 0;
   out_3060414274862282960[29] = 0;
   out_3060414274862282960[30] = 1;
   out_3060414274862282960[31] = 0;
   out_3060414274862282960[32] = 0;
   out_3060414274862282960[33] = 0;
   out_3060414274862282960[34] = 0;
   out_3060414274862282960[35] = 0;
   out_3060414274862282960[36] = 0;
   out_3060414274862282960[37] = 0;
   out_3060414274862282960[38] = 0;
   out_3060414274862282960[39] = 0;
   out_3060414274862282960[40] = 1;
   out_3060414274862282960[41] = 0;
   out_3060414274862282960[42] = 0;
   out_3060414274862282960[43] = 0;
   out_3060414274862282960[44] = 0;
   out_3060414274862282960[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_3060414274862282960[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_3060414274862282960[47] = -dt*stiffness_front*state[0]/state[1];
   out_3060414274862282960[48] = -dt*stiffness_front*state[0]/state[1];
   out_3060414274862282960[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_3060414274862282960[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_3060414274862282960[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_3060414274862282960[52] = dt*stiffness_front*state[0]/state[1];
   out_3060414274862282960[53] = -9.8100000000000005*dt;
   out_3060414274862282960[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_3060414274862282960[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_3060414274862282960[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3060414274862282960[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3060414274862282960[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_3060414274862282960[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_3060414274862282960[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_3060414274862282960[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3060414274862282960[62] = 0;
   out_3060414274862282960[63] = 0;
   out_3060414274862282960[64] = 0;
   out_3060414274862282960[65] = 0;
   out_3060414274862282960[66] = 0;
   out_3060414274862282960[67] = 0;
   out_3060414274862282960[68] = 0;
   out_3060414274862282960[69] = 0;
   out_3060414274862282960[70] = 1;
   out_3060414274862282960[71] = 0;
   out_3060414274862282960[72] = 0;
   out_3060414274862282960[73] = 0;
   out_3060414274862282960[74] = 0;
   out_3060414274862282960[75] = 0;
   out_3060414274862282960[76] = 0;
   out_3060414274862282960[77] = 0;
   out_3060414274862282960[78] = 0;
   out_3060414274862282960[79] = 0;
   out_3060414274862282960[80] = 1;
}
void h_25(double *state, double *unused, double *out_857746661824478546) {
   out_857746661824478546[0] = state[6];
}
void H_25(double *state, double *unused, double *out_7818456715946920428) {
   out_7818456715946920428[0] = 0;
   out_7818456715946920428[1] = 0;
   out_7818456715946920428[2] = 0;
   out_7818456715946920428[3] = 0;
   out_7818456715946920428[4] = 0;
   out_7818456715946920428[5] = 0;
   out_7818456715946920428[6] = 1;
   out_7818456715946920428[7] = 0;
   out_7818456715946920428[8] = 0;
}
void h_24(double *state, double *unused, double *out_3410817682386405115) {
   out_3410817682386405115[0] = state[4];
   out_3410817682386405115[1] = state[5];
}
void H_24(double *state, double *unused, double *out_1853394949950460294) {
   out_1853394949950460294[0] = 0;
   out_1853394949950460294[1] = 0;
   out_1853394949950460294[2] = 0;
   out_1853394949950460294[3] = 0;
   out_1853394949950460294[4] = 1;
   out_1853394949950460294[5] = 0;
   out_1853394949950460294[6] = 0;
   out_1853394949950460294[7] = 0;
   out_1853394949950460294[8] = 0;
   out_1853394949950460294[9] = 0;
   out_1853394949950460294[10] = 0;
   out_1853394949950460294[11] = 0;
   out_1853394949950460294[12] = 0;
   out_1853394949950460294[13] = 0;
   out_1853394949950460294[14] = 1;
   out_1853394949950460294[15] = 0;
   out_1853394949950460294[16] = 0;
   out_1853394949950460294[17] = 0;
}
void h_30(double *state, double *unused, double *out_6103014251058513208) {
   out_6103014251058513208[0] = state[4];
}
void H_30(double *state, double *unused, double *out_7947795663090160498) {
   out_7947795663090160498[0] = 0;
   out_7947795663090160498[1] = 0;
   out_7947795663090160498[2] = 0;
   out_7947795663090160498[3] = 0;
   out_7947795663090160498[4] = 1;
   out_7947795663090160498[5] = 0;
   out_7947795663090160498[6] = 0;
   out_7947795663090160498[7] = 0;
   out_7947795663090160498[8] = 0;
}
void h_26(double *state, double *unused, double *out_585191201536169080) {
   out_585191201536169080[0] = state[7];
}
void H_26(double *state, double *unused, double *out_6886784038888574964) {
   out_6886784038888574964[0] = 0;
   out_6886784038888574964[1] = 0;
   out_6886784038888574964[2] = 0;
   out_6886784038888574964[3] = 0;
   out_6886784038888574964[4] = 0;
   out_6886784038888574964[5] = 0;
   out_6886784038888574964[6] = 0;
   out_6886784038888574964[7] = 1;
   out_6886784038888574964[8] = 0;
}
void h_27(double *state, double *unused, double *out_30196828973521727) {
   out_30196828973521727[0] = state[3];
}
void H_27(double *state, double *unused, double *out_8324185098818966207) {
   out_8324185098818966207[0] = 0;
   out_8324185098818966207[1] = 0;
   out_8324185098818966207[2] = 0;
   out_8324185098818966207[3] = 1;
   out_8324185098818966207[4] = 0;
   out_8324185098818966207[5] = 0;
   out_8324185098818966207[6] = 0;
   out_8324185098818966207[7] = 0;
   out_8324185098818966207[8] = 0;
}
void h_29(double *state, double *unused, double *out_7793462085794194168) {
   out_7793462085794194168[0] = state[1];
}
void H_29(double *state, double *unused, double *out_6610822371949415174) {
   out_6610822371949415174[0] = 0;
   out_6610822371949415174[1] = 1;
   out_6610822371949415174[2] = 0;
   out_6610822371949415174[3] = 0;
   out_6610822371949415174[4] = 0;
   out_6610822371949415174[5] = 0;
   out_6610822371949415174[6] = 0;
   out_6610822371949415174[7] = 0;
   out_6610822371949415174[8] = 0;
}
void h_28(double *state, double *unused, double *out_3066982880417854412) {
   out_3066982880417854412[0] = state[0];
}
void H_28(double *state, double *unused, double *out_1528423354879884600) {
   out_1528423354879884600[0] = 1;
   out_1528423354879884600[1] = 0;
   out_1528423354879884600[2] = 0;
   out_1528423354879884600[3] = 0;
   out_1528423354879884600[4] = 0;
   out_1528423354879884600[5] = 0;
   out_1528423354879884600[6] = 0;
   out_1528423354879884600[7] = 0;
   out_1528423354879884600[8] = 0;
}
void h_31(double *state, double *unused, double *out_4495196190078500896) {
   out_4495196190078500896[0] = state[8];
}
void H_31(double *state, double *unused, double *out_7787810754069960000) {
   out_7787810754069960000[0] = 0;
   out_7787810754069960000[1] = 0;
   out_7787810754069960000[2] = 0;
   out_7787810754069960000[3] = 0;
   out_7787810754069960000[4] = 0;
   out_7787810754069960000[5] = 0;
   out_7787810754069960000[6] = 0;
   out_7787810754069960000[7] = 0;
   out_7787810754069960000[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_3372348420631282884) {
  err_fun(nom_x, delta_x, out_3372348420631282884);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_2294297814446988138) {
  inv_err_fun(nom_x, true_x, out_2294297814446988138);
}
void car_H_mod_fun(double *state, double *out_5724595532577966348) {
  H_mod_fun(state, out_5724595532577966348);
}
void car_f_fun(double *state, double dt, double *out_190599244303908648) {
  f_fun(state,  dt, out_190599244303908648);
}
void car_F_fun(double *state, double dt, double *out_3060414274862282960) {
  F_fun(state,  dt, out_3060414274862282960);
}
void car_h_25(double *state, double *unused, double *out_857746661824478546) {
  h_25(state, unused, out_857746661824478546);
}
void car_H_25(double *state, double *unused, double *out_7818456715946920428) {
  H_25(state, unused, out_7818456715946920428);
}
void car_h_24(double *state, double *unused, double *out_3410817682386405115) {
  h_24(state, unused, out_3410817682386405115);
}
void car_H_24(double *state, double *unused, double *out_1853394949950460294) {
  H_24(state, unused, out_1853394949950460294);
}
void car_h_30(double *state, double *unused, double *out_6103014251058513208) {
  h_30(state, unused, out_6103014251058513208);
}
void car_H_30(double *state, double *unused, double *out_7947795663090160498) {
  H_30(state, unused, out_7947795663090160498);
}
void car_h_26(double *state, double *unused, double *out_585191201536169080) {
  h_26(state, unused, out_585191201536169080);
}
void car_H_26(double *state, double *unused, double *out_6886784038888574964) {
  H_26(state, unused, out_6886784038888574964);
}
void car_h_27(double *state, double *unused, double *out_30196828973521727) {
  h_27(state, unused, out_30196828973521727);
}
void car_H_27(double *state, double *unused, double *out_8324185098818966207) {
  H_27(state, unused, out_8324185098818966207);
}
void car_h_29(double *state, double *unused, double *out_7793462085794194168) {
  h_29(state, unused, out_7793462085794194168);
}
void car_H_29(double *state, double *unused, double *out_6610822371949415174) {
  H_29(state, unused, out_6610822371949415174);
}
void car_h_28(double *state, double *unused, double *out_3066982880417854412) {
  h_28(state, unused, out_3066982880417854412);
}
void car_H_28(double *state, double *unused, double *out_1528423354879884600) {
  H_28(state, unused, out_1528423354879884600);
}
void car_h_31(double *state, double *unused, double *out_4495196190078500896) {
  h_31(state, unused, out_4495196190078500896);
}
void car_H_31(double *state, double *unused, double *out_7787810754069960000) {
  H_31(state, unused, out_7787810754069960000);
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
