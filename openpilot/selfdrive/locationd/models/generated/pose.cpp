#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_8303482996506159674) {
   out_8303482996506159674[0] = delta_x[0] + nom_x[0];
   out_8303482996506159674[1] = delta_x[1] + nom_x[1];
   out_8303482996506159674[2] = delta_x[2] + nom_x[2];
   out_8303482996506159674[3] = delta_x[3] + nom_x[3];
   out_8303482996506159674[4] = delta_x[4] + nom_x[4];
   out_8303482996506159674[5] = delta_x[5] + nom_x[5];
   out_8303482996506159674[6] = delta_x[6] + nom_x[6];
   out_8303482996506159674[7] = delta_x[7] + nom_x[7];
   out_8303482996506159674[8] = delta_x[8] + nom_x[8];
   out_8303482996506159674[9] = delta_x[9] + nom_x[9];
   out_8303482996506159674[10] = delta_x[10] + nom_x[10];
   out_8303482996506159674[11] = delta_x[11] + nom_x[11];
   out_8303482996506159674[12] = delta_x[12] + nom_x[12];
   out_8303482996506159674[13] = delta_x[13] + nom_x[13];
   out_8303482996506159674[14] = delta_x[14] + nom_x[14];
   out_8303482996506159674[15] = delta_x[15] + nom_x[15];
   out_8303482996506159674[16] = delta_x[16] + nom_x[16];
   out_8303482996506159674[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_1253363579152155577) {
   out_1253363579152155577[0] = -nom_x[0] + true_x[0];
   out_1253363579152155577[1] = -nom_x[1] + true_x[1];
   out_1253363579152155577[2] = -nom_x[2] + true_x[2];
   out_1253363579152155577[3] = -nom_x[3] + true_x[3];
   out_1253363579152155577[4] = -nom_x[4] + true_x[4];
   out_1253363579152155577[5] = -nom_x[5] + true_x[5];
   out_1253363579152155577[6] = -nom_x[6] + true_x[6];
   out_1253363579152155577[7] = -nom_x[7] + true_x[7];
   out_1253363579152155577[8] = -nom_x[8] + true_x[8];
   out_1253363579152155577[9] = -nom_x[9] + true_x[9];
   out_1253363579152155577[10] = -nom_x[10] + true_x[10];
   out_1253363579152155577[11] = -nom_x[11] + true_x[11];
   out_1253363579152155577[12] = -nom_x[12] + true_x[12];
   out_1253363579152155577[13] = -nom_x[13] + true_x[13];
   out_1253363579152155577[14] = -nom_x[14] + true_x[14];
   out_1253363579152155577[15] = -nom_x[15] + true_x[15];
   out_1253363579152155577[16] = -nom_x[16] + true_x[16];
   out_1253363579152155577[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_2138997715649104949) {
   out_2138997715649104949[0] = 1.0;
   out_2138997715649104949[1] = 0.0;
   out_2138997715649104949[2] = 0.0;
   out_2138997715649104949[3] = 0.0;
   out_2138997715649104949[4] = 0.0;
   out_2138997715649104949[5] = 0.0;
   out_2138997715649104949[6] = 0.0;
   out_2138997715649104949[7] = 0.0;
   out_2138997715649104949[8] = 0.0;
   out_2138997715649104949[9] = 0.0;
   out_2138997715649104949[10] = 0.0;
   out_2138997715649104949[11] = 0.0;
   out_2138997715649104949[12] = 0.0;
   out_2138997715649104949[13] = 0.0;
   out_2138997715649104949[14] = 0.0;
   out_2138997715649104949[15] = 0.0;
   out_2138997715649104949[16] = 0.0;
   out_2138997715649104949[17] = 0.0;
   out_2138997715649104949[18] = 0.0;
   out_2138997715649104949[19] = 1.0;
   out_2138997715649104949[20] = 0.0;
   out_2138997715649104949[21] = 0.0;
   out_2138997715649104949[22] = 0.0;
   out_2138997715649104949[23] = 0.0;
   out_2138997715649104949[24] = 0.0;
   out_2138997715649104949[25] = 0.0;
   out_2138997715649104949[26] = 0.0;
   out_2138997715649104949[27] = 0.0;
   out_2138997715649104949[28] = 0.0;
   out_2138997715649104949[29] = 0.0;
   out_2138997715649104949[30] = 0.0;
   out_2138997715649104949[31] = 0.0;
   out_2138997715649104949[32] = 0.0;
   out_2138997715649104949[33] = 0.0;
   out_2138997715649104949[34] = 0.0;
   out_2138997715649104949[35] = 0.0;
   out_2138997715649104949[36] = 0.0;
   out_2138997715649104949[37] = 0.0;
   out_2138997715649104949[38] = 1.0;
   out_2138997715649104949[39] = 0.0;
   out_2138997715649104949[40] = 0.0;
   out_2138997715649104949[41] = 0.0;
   out_2138997715649104949[42] = 0.0;
   out_2138997715649104949[43] = 0.0;
   out_2138997715649104949[44] = 0.0;
   out_2138997715649104949[45] = 0.0;
   out_2138997715649104949[46] = 0.0;
   out_2138997715649104949[47] = 0.0;
   out_2138997715649104949[48] = 0.0;
   out_2138997715649104949[49] = 0.0;
   out_2138997715649104949[50] = 0.0;
   out_2138997715649104949[51] = 0.0;
   out_2138997715649104949[52] = 0.0;
   out_2138997715649104949[53] = 0.0;
   out_2138997715649104949[54] = 0.0;
   out_2138997715649104949[55] = 0.0;
   out_2138997715649104949[56] = 0.0;
   out_2138997715649104949[57] = 1.0;
   out_2138997715649104949[58] = 0.0;
   out_2138997715649104949[59] = 0.0;
   out_2138997715649104949[60] = 0.0;
   out_2138997715649104949[61] = 0.0;
   out_2138997715649104949[62] = 0.0;
   out_2138997715649104949[63] = 0.0;
   out_2138997715649104949[64] = 0.0;
   out_2138997715649104949[65] = 0.0;
   out_2138997715649104949[66] = 0.0;
   out_2138997715649104949[67] = 0.0;
   out_2138997715649104949[68] = 0.0;
   out_2138997715649104949[69] = 0.0;
   out_2138997715649104949[70] = 0.0;
   out_2138997715649104949[71] = 0.0;
   out_2138997715649104949[72] = 0.0;
   out_2138997715649104949[73] = 0.0;
   out_2138997715649104949[74] = 0.0;
   out_2138997715649104949[75] = 0.0;
   out_2138997715649104949[76] = 1.0;
   out_2138997715649104949[77] = 0.0;
   out_2138997715649104949[78] = 0.0;
   out_2138997715649104949[79] = 0.0;
   out_2138997715649104949[80] = 0.0;
   out_2138997715649104949[81] = 0.0;
   out_2138997715649104949[82] = 0.0;
   out_2138997715649104949[83] = 0.0;
   out_2138997715649104949[84] = 0.0;
   out_2138997715649104949[85] = 0.0;
   out_2138997715649104949[86] = 0.0;
   out_2138997715649104949[87] = 0.0;
   out_2138997715649104949[88] = 0.0;
   out_2138997715649104949[89] = 0.0;
   out_2138997715649104949[90] = 0.0;
   out_2138997715649104949[91] = 0.0;
   out_2138997715649104949[92] = 0.0;
   out_2138997715649104949[93] = 0.0;
   out_2138997715649104949[94] = 0.0;
   out_2138997715649104949[95] = 1.0;
   out_2138997715649104949[96] = 0.0;
   out_2138997715649104949[97] = 0.0;
   out_2138997715649104949[98] = 0.0;
   out_2138997715649104949[99] = 0.0;
   out_2138997715649104949[100] = 0.0;
   out_2138997715649104949[101] = 0.0;
   out_2138997715649104949[102] = 0.0;
   out_2138997715649104949[103] = 0.0;
   out_2138997715649104949[104] = 0.0;
   out_2138997715649104949[105] = 0.0;
   out_2138997715649104949[106] = 0.0;
   out_2138997715649104949[107] = 0.0;
   out_2138997715649104949[108] = 0.0;
   out_2138997715649104949[109] = 0.0;
   out_2138997715649104949[110] = 0.0;
   out_2138997715649104949[111] = 0.0;
   out_2138997715649104949[112] = 0.0;
   out_2138997715649104949[113] = 0.0;
   out_2138997715649104949[114] = 1.0;
   out_2138997715649104949[115] = 0.0;
   out_2138997715649104949[116] = 0.0;
   out_2138997715649104949[117] = 0.0;
   out_2138997715649104949[118] = 0.0;
   out_2138997715649104949[119] = 0.0;
   out_2138997715649104949[120] = 0.0;
   out_2138997715649104949[121] = 0.0;
   out_2138997715649104949[122] = 0.0;
   out_2138997715649104949[123] = 0.0;
   out_2138997715649104949[124] = 0.0;
   out_2138997715649104949[125] = 0.0;
   out_2138997715649104949[126] = 0.0;
   out_2138997715649104949[127] = 0.0;
   out_2138997715649104949[128] = 0.0;
   out_2138997715649104949[129] = 0.0;
   out_2138997715649104949[130] = 0.0;
   out_2138997715649104949[131] = 0.0;
   out_2138997715649104949[132] = 0.0;
   out_2138997715649104949[133] = 1.0;
   out_2138997715649104949[134] = 0.0;
   out_2138997715649104949[135] = 0.0;
   out_2138997715649104949[136] = 0.0;
   out_2138997715649104949[137] = 0.0;
   out_2138997715649104949[138] = 0.0;
   out_2138997715649104949[139] = 0.0;
   out_2138997715649104949[140] = 0.0;
   out_2138997715649104949[141] = 0.0;
   out_2138997715649104949[142] = 0.0;
   out_2138997715649104949[143] = 0.0;
   out_2138997715649104949[144] = 0.0;
   out_2138997715649104949[145] = 0.0;
   out_2138997715649104949[146] = 0.0;
   out_2138997715649104949[147] = 0.0;
   out_2138997715649104949[148] = 0.0;
   out_2138997715649104949[149] = 0.0;
   out_2138997715649104949[150] = 0.0;
   out_2138997715649104949[151] = 0.0;
   out_2138997715649104949[152] = 1.0;
   out_2138997715649104949[153] = 0.0;
   out_2138997715649104949[154] = 0.0;
   out_2138997715649104949[155] = 0.0;
   out_2138997715649104949[156] = 0.0;
   out_2138997715649104949[157] = 0.0;
   out_2138997715649104949[158] = 0.0;
   out_2138997715649104949[159] = 0.0;
   out_2138997715649104949[160] = 0.0;
   out_2138997715649104949[161] = 0.0;
   out_2138997715649104949[162] = 0.0;
   out_2138997715649104949[163] = 0.0;
   out_2138997715649104949[164] = 0.0;
   out_2138997715649104949[165] = 0.0;
   out_2138997715649104949[166] = 0.0;
   out_2138997715649104949[167] = 0.0;
   out_2138997715649104949[168] = 0.0;
   out_2138997715649104949[169] = 0.0;
   out_2138997715649104949[170] = 0.0;
   out_2138997715649104949[171] = 1.0;
   out_2138997715649104949[172] = 0.0;
   out_2138997715649104949[173] = 0.0;
   out_2138997715649104949[174] = 0.0;
   out_2138997715649104949[175] = 0.0;
   out_2138997715649104949[176] = 0.0;
   out_2138997715649104949[177] = 0.0;
   out_2138997715649104949[178] = 0.0;
   out_2138997715649104949[179] = 0.0;
   out_2138997715649104949[180] = 0.0;
   out_2138997715649104949[181] = 0.0;
   out_2138997715649104949[182] = 0.0;
   out_2138997715649104949[183] = 0.0;
   out_2138997715649104949[184] = 0.0;
   out_2138997715649104949[185] = 0.0;
   out_2138997715649104949[186] = 0.0;
   out_2138997715649104949[187] = 0.0;
   out_2138997715649104949[188] = 0.0;
   out_2138997715649104949[189] = 0.0;
   out_2138997715649104949[190] = 1.0;
   out_2138997715649104949[191] = 0.0;
   out_2138997715649104949[192] = 0.0;
   out_2138997715649104949[193] = 0.0;
   out_2138997715649104949[194] = 0.0;
   out_2138997715649104949[195] = 0.0;
   out_2138997715649104949[196] = 0.0;
   out_2138997715649104949[197] = 0.0;
   out_2138997715649104949[198] = 0.0;
   out_2138997715649104949[199] = 0.0;
   out_2138997715649104949[200] = 0.0;
   out_2138997715649104949[201] = 0.0;
   out_2138997715649104949[202] = 0.0;
   out_2138997715649104949[203] = 0.0;
   out_2138997715649104949[204] = 0.0;
   out_2138997715649104949[205] = 0.0;
   out_2138997715649104949[206] = 0.0;
   out_2138997715649104949[207] = 0.0;
   out_2138997715649104949[208] = 0.0;
   out_2138997715649104949[209] = 1.0;
   out_2138997715649104949[210] = 0.0;
   out_2138997715649104949[211] = 0.0;
   out_2138997715649104949[212] = 0.0;
   out_2138997715649104949[213] = 0.0;
   out_2138997715649104949[214] = 0.0;
   out_2138997715649104949[215] = 0.0;
   out_2138997715649104949[216] = 0.0;
   out_2138997715649104949[217] = 0.0;
   out_2138997715649104949[218] = 0.0;
   out_2138997715649104949[219] = 0.0;
   out_2138997715649104949[220] = 0.0;
   out_2138997715649104949[221] = 0.0;
   out_2138997715649104949[222] = 0.0;
   out_2138997715649104949[223] = 0.0;
   out_2138997715649104949[224] = 0.0;
   out_2138997715649104949[225] = 0.0;
   out_2138997715649104949[226] = 0.0;
   out_2138997715649104949[227] = 0.0;
   out_2138997715649104949[228] = 1.0;
   out_2138997715649104949[229] = 0.0;
   out_2138997715649104949[230] = 0.0;
   out_2138997715649104949[231] = 0.0;
   out_2138997715649104949[232] = 0.0;
   out_2138997715649104949[233] = 0.0;
   out_2138997715649104949[234] = 0.0;
   out_2138997715649104949[235] = 0.0;
   out_2138997715649104949[236] = 0.0;
   out_2138997715649104949[237] = 0.0;
   out_2138997715649104949[238] = 0.0;
   out_2138997715649104949[239] = 0.0;
   out_2138997715649104949[240] = 0.0;
   out_2138997715649104949[241] = 0.0;
   out_2138997715649104949[242] = 0.0;
   out_2138997715649104949[243] = 0.0;
   out_2138997715649104949[244] = 0.0;
   out_2138997715649104949[245] = 0.0;
   out_2138997715649104949[246] = 0.0;
   out_2138997715649104949[247] = 1.0;
   out_2138997715649104949[248] = 0.0;
   out_2138997715649104949[249] = 0.0;
   out_2138997715649104949[250] = 0.0;
   out_2138997715649104949[251] = 0.0;
   out_2138997715649104949[252] = 0.0;
   out_2138997715649104949[253] = 0.0;
   out_2138997715649104949[254] = 0.0;
   out_2138997715649104949[255] = 0.0;
   out_2138997715649104949[256] = 0.0;
   out_2138997715649104949[257] = 0.0;
   out_2138997715649104949[258] = 0.0;
   out_2138997715649104949[259] = 0.0;
   out_2138997715649104949[260] = 0.0;
   out_2138997715649104949[261] = 0.0;
   out_2138997715649104949[262] = 0.0;
   out_2138997715649104949[263] = 0.0;
   out_2138997715649104949[264] = 0.0;
   out_2138997715649104949[265] = 0.0;
   out_2138997715649104949[266] = 1.0;
   out_2138997715649104949[267] = 0.0;
   out_2138997715649104949[268] = 0.0;
   out_2138997715649104949[269] = 0.0;
   out_2138997715649104949[270] = 0.0;
   out_2138997715649104949[271] = 0.0;
   out_2138997715649104949[272] = 0.0;
   out_2138997715649104949[273] = 0.0;
   out_2138997715649104949[274] = 0.0;
   out_2138997715649104949[275] = 0.0;
   out_2138997715649104949[276] = 0.0;
   out_2138997715649104949[277] = 0.0;
   out_2138997715649104949[278] = 0.0;
   out_2138997715649104949[279] = 0.0;
   out_2138997715649104949[280] = 0.0;
   out_2138997715649104949[281] = 0.0;
   out_2138997715649104949[282] = 0.0;
   out_2138997715649104949[283] = 0.0;
   out_2138997715649104949[284] = 0.0;
   out_2138997715649104949[285] = 1.0;
   out_2138997715649104949[286] = 0.0;
   out_2138997715649104949[287] = 0.0;
   out_2138997715649104949[288] = 0.0;
   out_2138997715649104949[289] = 0.0;
   out_2138997715649104949[290] = 0.0;
   out_2138997715649104949[291] = 0.0;
   out_2138997715649104949[292] = 0.0;
   out_2138997715649104949[293] = 0.0;
   out_2138997715649104949[294] = 0.0;
   out_2138997715649104949[295] = 0.0;
   out_2138997715649104949[296] = 0.0;
   out_2138997715649104949[297] = 0.0;
   out_2138997715649104949[298] = 0.0;
   out_2138997715649104949[299] = 0.0;
   out_2138997715649104949[300] = 0.0;
   out_2138997715649104949[301] = 0.0;
   out_2138997715649104949[302] = 0.0;
   out_2138997715649104949[303] = 0.0;
   out_2138997715649104949[304] = 1.0;
   out_2138997715649104949[305] = 0.0;
   out_2138997715649104949[306] = 0.0;
   out_2138997715649104949[307] = 0.0;
   out_2138997715649104949[308] = 0.0;
   out_2138997715649104949[309] = 0.0;
   out_2138997715649104949[310] = 0.0;
   out_2138997715649104949[311] = 0.0;
   out_2138997715649104949[312] = 0.0;
   out_2138997715649104949[313] = 0.0;
   out_2138997715649104949[314] = 0.0;
   out_2138997715649104949[315] = 0.0;
   out_2138997715649104949[316] = 0.0;
   out_2138997715649104949[317] = 0.0;
   out_2138997715649104949[318] = 0.0;
   out_2138997715649104949[319] = 0.0;
   out_2138997715649104949[320] = 0.0;
   out_2138997715649104949[321] = 0.0;
   out_2138997715649104949[322] = 0.0;
   out_2138997715649104949[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_5678710463159178523) {
   out_5678710463159178523[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_5678710463159178523[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_5678710463159178523[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_5678710463159178523[3] = dt*state[12] + state[3];
   out_5678710463159178523[4] = dt*state[13] + state[4];
   out_5678710463159178523[5] = dt*state[14] + state[5];
   out_5678710463159178523[6] = state[6];
   out_5678710463159178523[7] = state[7];
   out_5678710463159178523[8] = state[8];
   out_5678710463159178523[9] = state[9];
   out_5678710463159178523[10] = state[10];
   out_5678710463159178523[11] = state[11];
   out_5678710463159178523[12] = state[12];
   out_5678710463159178523[13] = state[13];
   out_5678710463159178523[14] = state[14];
   out_5678710463159178523[15] = state[15];
   out_5678710463159178523[16] = state[16];
   out_5678710463159178523[17] = state[17];
}
void F_fun(double *state, double dt, double *out_6016861990010156710) {
   out_6016861990010156710[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6016861990010156710[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6016861990010156710[2] = 0;
   out_6016861990010156710[3] = 0;
   out_6016861990010156710[4] = 0;
   out_6016861990010156710[5] = 0;
   out_6016861990010156710[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6016861990010156710[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6016861990010156710[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6016861990010156710[9] = 0;
   out_6016861990010156710[10] = 0;
   out_6016861990010156710[11] = 0;
   out_6016861990010156710[12] = 0;
   out_6016861990010156710[13] = 0;
   out_6016861990010156710[14] = 0;
   out_6016861990010156710[15] = 0;
   out_6016861990010156710[16] = 0;
   out_6016861990010156710[17] = 0;
   out_6016861990010156710[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6016861990010156710[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6016861990010156710[20] = 0;
   out_6016861990010156710[21] = 0;
   out_6016861990010156710[22] = 0;
   out_6016861990010156710[23] = 0;
   out_6016861990010156710[24] = 0;
   out_6016861990010156710[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6016861990010156710[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6016861990010156710[27] = 0;
   out_6016861990010156710[28] = 0;
   out_6016861990010156710[29] = 0;
   out_6016861990010156710[30] = 0;
   out_6016861990010156710[31] = 0;
   out_6016861990010156710[32] = 0;
   out_6016861990010156710[33] = 0;
   out_6016861990010156710[34] = 0;
   out_6016861990010156710[35] = 0;
   out_6016861990010156710[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6016861990010156710[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6016861990010156710[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6016861990010156710[39] = 0;
   out_6016861990010156710[40] = 0;
   out_6016861990010156710[41] = 0;
   out_6016861990010156710[42] = 0;
   out_6016861990010156710[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6016861990010156710[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6016861990010156710[45] = 0;
   out_6016861990010156710[46] = 0;
   out_6016861990010156710[47] = 0;
   out_6016861990010156710[48] = 0;
   out_6016861990010156710[49] = 0;
   out_6016861990010156710[50] = 0;
   out_6016861990010156710[51] = 0;
   out_6016861990010156710[52] = 0;
   out_6016861990010156710[53] = 0;
   out_6016861990010156710[54] = 0;
   out_6016861990010156710[55] = 0;
   out_6016861990010156710[56] = 0;
   out_6016861990010156710[57] = 1;
   out_6016861990010156710[58] = 0;
   out_6016861990010156710[59] = 0;
   out_6016861990010156710[60] = 0;
   out_6016861990010156710[61] = 0;
   out_6016861990010156710[62] = 0;
   out_6016861990010156710[63] = 0;
   out_6016861990010156710[64] = 0;
   out_6016861990010156710[65] = 0;
   out_6016861990010156710[66] = dt;
   out_6016861990010156710[67] = 0;
   out_6016861990010156710[68] = 0;
   out_6016861990010156710[69] = 0;
   out_6016861990010156710[70] = 0;
   out_6016861990010156710[71] = 0;
   out_6016861990010156710[72] = 0;
   out_6016861990010156710[73] = 0;
   out_6016861990010156710[74] = 0;
   out_6016861990010156710[75] = 0;
   out_6016861990010156710[76] = 1;
   out_6016861990010156710[77] = 0;
   out_6016861990010156710[78] = 0;
   out_6016861990010156710[79] = 0;
   out_6016861990010156710[80] = 0;
   out_6016861990010156710[81] = 0;
   out_6016861990010156710[82] = 0;
   out_6016861990010156710[83] = 0;
   out_6016861990010156710[84] = 0;
   out_6016861990010156710[85] = dt;
   out_6016861990010156710[86] = 0;
   out_6016861990010156710[87] = 0;
   out_6016861990010156710[88] = 0;
   out_6016861990010156710[89] = 0;
   out_6016861990010156710[90] = 0;
   out_6016861990010156710[91] = 0;
   out_6016861990010156710[92] = 0;
   out_6016861990010156710[93] = 0;
   out_6016861990010156710[94] = 0;
   out_6016861990010156710[95] = 1;
   out_6016861990010156710[96] = 0;
   out_6016861990010156710[97] = 0;
   out_6016861990010156710[98] = 0;
   out_6016861990010156710[99] = 0;
   out_6016861990010156710[100] = 0;
   out_6016861990010156710[101] = 0;
   out_6016861990010156710[102] = 0;
   out_6016861990010156710[103] = 0;
   out_6016861990010156710[104] = dt;
   out_6016861990010156710[105] = 0;
   out_6016861990010156710[106] = 0;
   out_6016861990010156710[107] = 0;
   out_6016861990010156710[108] = 0;
   out_6016861990010156710[109] = 0;
   out_6016861990010156710[110] = 0;
   out_6016861990010156710[111] = 0;
   out_6016861990010156710[112] = 0;
   out_6016861990010156710[113] = 0;
   out_6016861990010156710[114] = 1;
   out_6016861990010156710[115] = 0;
   out_6016861990010156710[116] = 0;
   out_6016861990010156710[117] = 0;
   out_6016861990010156710[118] = 0;
   out_6016861990010156710[119] = 0;
   out_6016861990010156710[120] = 0;
   out_6016861990010156710[121] = 0;
   out_6016861990010156710[122] = 0;
   out_6016861990010156710[123] = 0;
   out_6016861990010156710[124] = 0;
   out_6016861990010156710[125] = 0;
   out_6016861990010156710[126] = 0;
   out_6016861990010156710[127] = 0;
   out_6016861990010156710[128] = 0;
   out_6016861990010156710[129] = 0;
   out_6016861990010156710[130] = 0;
   out_6016861990010156710[131] = 0;
   out_6016861990010156710[132] = 0;
   out_6016861990010156710[133] = 1;
   out_6016861990010156710[134] = 0;
   out_6016861990010156710[135] = 0;
   out_6016861990010156710[136] = 0;
   out_6016861990010156710[137] = 0;
   out_6016861990010156710[138] = 0;
   out_6016861990010156710[139] = 0;
   out_6016861990010156710[140] = 0;
   out_6016861990010156710[141] = 0;
   out_6016861990010156710[142] = 0;
   out_6016861990010156710[143] = 0;
   out_6016861990010156710[144] = 0;
   out_6016861990010156710[145] = 0;
   out_6016861990010156710[146] = 0;
   out_6016861990010156710[147] = 0;
   out_6016861990010156710[148] = 0;
   out_6016861990010156710[149] = 0;
   out_6016861990010156710[150] = 0;
   out_6016861990010156710[151] = 0;
   out_6016861990010156710[152] = 1;
   out_6016861990010156710[153] = 0;
   out_6016861990010156710[154] = 0;
   out_6016861990010156710[155] = 0;
   out_6016861990010156710[156] = 0;
   out_6016861990010156710[157] = 0;
   out_6016861990010156710[158] = 0;
   out_6016861990010156710[159] = 0;
   out_6016861990010156710[160] = 0;
   out_6016861990010156710[161] = 0;
   out_6016861990010156710[162] = 0;
   out_6016861990010156710[163] = 0;
   out_6016861990010156710[164] = 0;
   out_6016861990010156710[165] = 0;
   out_6016861990010156710[166] = 0;
   out_6016861990010156710[167] = 0;
   out_6016861990010156710[168] = 0;
   out_6016861990010156710[169] = 0;
   out_6016861990010156710[170] = 0;
   out_6016861990010156710[171] = 1;
   out_6016861990010156710[172] = 0;
   out_6016861990010156710[173] = 0;
   out_6016861990010156710[174] = 0;
   out_6016861990010156710[175] = 0;
   out_6016861990010156710[176] = 0;
   out_6016861990010156710[177] = 0;
   out_6016861990010156710[178] = 0;
   out_6016861990010156710[179] = 0;
   out_6016861990010156710[180] = 0;
   out_6016861990010156710[181] = 0;
   out_6016861990010156710[182] = 0;
   out_6016861990010156710[183] = 0;
   out_6016861990010156710[184] = 0;
   out_6016861990010156710[185] = 0;
   out_6016861990010156710[186] = 0;
   out_6016861990010156710[187] = 0;
   out_6016861990010156710[188] = 0;
   out_6016861990010156710[189] = 0;
   out_6016861990010156710[190] = 1;
   out_6016861990010156710[191] = 0;
   out_6016861990010156710[192] = 0;
   out_6016861990010156710[193] = 0;
   out_6016861990010156710[194] = 0;
   out_6016861990010156710[195] = 0;
   out_6016861990010156710[196] = 0;
   out_6016861990010156710[197] = 0;
   out_6016861990010156710[198] = 0;
   out_6016861990010156710[199] = 0;
   out_6016861990010156710[200] = 0;
   out_6016861990010156710[201] = 0;
   out_6016861990010156710[202] = 0;
   out_6016861990010156710[203] = 0;
   out_6016861990010156710[204] = 0;
   out_6016861990010156710[205] = 0;
   out_6016861990010156710[206] = 0;
   out_6016861990010156710[207] = 0;
   out_6016861990010156710[208] = 0;
   out_6016861990010156710[209] = 1;
   out_6016861990010156710[210] = 0;
   out_6016861990010156710[211] = 0;
   out_6016861990010156710[212] = 0;
   out_6016861990010156710[213] = 0;
   out_6016861990010156710[214] = 0;
   out_6016861990010156710[215] = 0;
   out_6016861990010156710[216] = 0;
   out_6016861990010156710[217] = 0;
   out_6016861990010156710[218] = 0;
   out_6016861990010156710[219] = 0;
   out_6016861990010156710[220] = 0;
   out_6016861990010156710[221] = 0;
   out_6016861990010156710[222] = 0;
   out_6016861990010156710[223] = 0;
   out_6016861990010156710[224] = 0;
   out_6016861990010156710[225] = 0;
   out_6016861990010156710[226] = 0;
   out_6016861990010156710[227] = 0;
   out_6016861990010156710[228] = 1;
   out_6016861990010156710[229] = 0;
   out_6016861990010156710[230] = 0;
   out_6016861990010156710[231] = 0;
   out_6016861990010156710[232] = 0;
   out_6016861990010156710[233] = 0;
   out_6016861990010156710[234] = 0;
   out_6016861990010156710[235] = 0;
   out_6016861990010156710[236] = 0;
   out_6016861990010156710[237] = 0;
   out_6016861990010156710[238] = 0;
   out_6016861990010156710[239] = 0;
   out_6016861990010156710[240] = 0;
   out_6016861990010156710[241] = 0;
   out_6016861990010156710[242] = 0;
   out_6016861990010156710[243] = 0;
   out_6016861990010156710[244] = 0;
   out_6016861990010156710[245] = 0;
   out_6016861990010156710[246] = 0;
   out_6016861990010156710[247] = 1;
   out_6016861990010156710[248] = 0;
   out_6016861990010156710[249] = 0;
   out_6016861990010156710[250] = 0;
   out_6016861990010156710[251] = 0;
   out_6016861990010156710[252] = 0;
   out_6016861990010156710[253] = 0;
   out_6016861990010156710[254] = 0;
   out_6016861990010156710[255] = 0;
   out_6016861990010156710[256] = 0;
   out_6016861990010156710[257] = 0;
   out_6016861990010156710[258] = 0;
   out_6016861990010156710[259] = 0;
   out_6016861990010156710[260] = 0;
   out_6016861990010156710[261] = 0;
   out_6016861990010156710[262] = 0;
   out_6016861990010156710[263] = 0;
   out_6016861990010156710[264] = 0;
   out_6016861990010156710[265] = 0;
   out_6016861990010156710[266] = 1;
   out_6016861990010156710[267] = 0;
   out_6016861990010156710[268] = 0;
   out_6016861990010156710[269] = 0;
   out_6016861990010156710[270] = 0;
   out_6016861990010156710[271] = 0;
   out_6016861990010156710[272] = 0;
   out_6016861990010156710[273] = 0;
   out_6016861990010156710[274] = 0;
   out_6016861990010156710[275] = 0;
   out_6016861990010156710[276] = 0;
   out_6016861990010156710[277] = 0;
   out_6016861990010156710[278] = 0;
   out_6016861990010156710[279] = 0;
   out_6016861990010156710[280] = 0;
   out_6016861990010156710[281] = 0;
   out_6016861990010156710[282] = 0;
   out_6016861990010156710[283] = 0;
   out_6016861990010156710[284] = 0;
   out_6016861990010156710[285] = 1;
   out_6016861990010156710[286] = 0;
   out_6016861990010156710[287] = 0;
   out_6016861990010156710[288] = 0;
   out_6016861990010156710[289] = 0;
   out_6016861990010156710[290] = 0;
   out_6016861990010156710[291] = 0;
   out_6016861990010156710[292] = 0;
   out_6016861990010156710[293] = 0;
   out_6016861990010156710[294] = 0;
   out_6016861990010156710[295] = 0;
   out_6016861990010156710[296] = 0;
   out_6016861990010156710[297] = 0;
   out_6016861990010156710[298] = 0;
   out_6016861990010156710[299] = 0;
   out_6016861990010156710[300] = 0;
   out_6016861990010156710[301] = 0;
   out_6016861990010156710[302] = 0;
   out_6016861990010156710[303] = 0;
   out_6016861990010156710[304] = 1;
   out_6016861990010156710[305] = 0;
   out_6016861990010156710[306] = 0;
   out_6016861990010156710[307] = 0;
   out_6016861990010156710[308] = 0;
   out_6016861990010156710[309] = 0;
   out_6016861990010156710[310] = 0;
   out_6016861990010156710[311] = 0;
   out_6016861990010156710[312] = 0;
   out_6016861990010156710[313] = 0;
   out_6016861990010156710[314] = 0;
   out_6016861990010156710[315] = 0;
   out_6016861990010156710[316] = 0;
   out_6016861990010156710[317] = 0;
   out_6016861990010156710[318] = 0;
   out_6016861990010156710[319] = 0;
   out_6016861990010156710[320] = 0;
   out_6016861990010156710[321] = 0;
   out_6016861990010156710[322] = 0;
   out_6016861990010156710[323] = 1;
}
void h_4(double *state, double *unused, double *out_4061914875619689303) {
   out_4061914875619689303[0] = state[6] + state[9];
   out_4061914875619689303[1] = state[7] + state[10];
   out_4061914875619689303[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_941050233766206845) {
   out_941050233766206845[0] = 0;
   out_941050233766206845[1] = 0;
   out_941050233766206845[2] = 0;
   out_941050233766206845[3] = 0;
   out_941050233766206845[4] = 0;
   out_941050233766206845[5] = 0;
   out_941050233766206845[6] = 1;
   out_941050233766206845[7] = 0;
   out_941050233766206845[8] = 0;
   out_941050233766206845[9] = 1;
   out_941050233766206845[10] = 0;
   out_941050233766206845[11] = 0;
   out_941050233766206845[12] = 0;
   out_941050233766206845[13] = 0;
   out_941050233766206845[14] = 0;
   out_941050233766206845[15] = 0;
   out_941050233766206845[16] = 0;
   out_941050233766206845[17] = 0;
   out_941050233766206845[18] = 0;
   out_941050233766206845[19] = 0;
   out_941050233766206845[20] = 0;
   out_941050233766206845[21] = 0;
   out_941050233766206845[22] = 0;
   out_941050233766206845[23] = 0;
   out_941050233766206845[24] = 0;
   out_941050233766206845[25] = 1;
   out_941050233766206845[26] = 0;
   out_941050233766206845[27] = 0;
   out_941050233766206845[28] = 1;
   out_941050233766206845[29] = 0;
   out_941050233766206845[30] = 0;
   out_941050233766206845[31] = 0;
   out_941050233766206845[32] = 0;
   out_941050233766206845[33] = 0;
   out_941050233766206845[34] = 0;
   out_941050233766206845[35] = 0;
   out_941050233766206845[36] = 0;
   out_941050233766206845[37] = 0;
   out_941050233766206845[38] = 0;
   out_941050233766206845[39] = 0;
   out_941050233766206845[40] = 0;
   out_941050233766206845[41] = 0;
   out_941050233766206845[42] = 0;
   out_941050233766206845[43] = 0;
   out_941050233766206845[44] = 1;
   out_941050233766206845[45] = 0;
   out_941050233766206845[46] = 0;
   out_941050233766206845[47] = 1;
   out_941050233766206845[48] = 0;
   out_941050233766206845[49] = 0;
   out_941050233766206845[50] = 0;
   out_941050233766206845[51] = 0;
   out_941050233766206845[52] = 0;
   out_941050233766206845[53] = 0;
}
void h_10(double *state, double *unused, double *out_2826404171587420633) {
   out_2826404171587420633[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_2826404171587420633[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_2826404171587420633[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_5459392450251934453) {
   out_5459392450251934453[0] = 0;
   out_5459392450251934453[1] = 9.8100000000000005*cos(state[1]);
   out_5459392450251934453[2] = 0;
   out_5459392450251934453[3] = 0;
   out_5459392450251934453[4] = -state[8];
   out_5459392450251934453[5] = state[7];
   out_5459392450251934453[6] = 0;
   out_5459392450251934453[7] = state[5];
   out_5459392450251934453[8] = -state[4];
   out_5459392450251934453[9] = 0;
   out_5459392450251934453[10] = 0;
   out_5459392450251934453[11] = 0;
   out_5459392450251934453[12] = 1;
   out_5459392450251934453[13] = 0;
   out_5459392450251934453[14] = 0;
   out_5459392450251934453[15] = 1;
   out_5459392450251934453[16] = 0;
   out_5459392450251934453[17] = 0;
   out_5459392450251934453[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_5459392450251934453[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_5459392450251934453[20] = 0;
   out_5459392450251934453[21] = state[8];
   out_5459392450251934453[22] = 0;
   out_5459392450251934453[23] = -state[6];
   out_5459392450251934453[24] = -state[5];
   out_5459392450251934453[25] = 0;
   out_5459392450251934453[26] = state[3];
   out_5459392450251934453[27] = 0;
   out_5459392450251934453[28] = 0;
   out_5459392450251934453[29] = 0;
   out_5459392450251934453[30] = 0;
   out_5459392450251934453[31] = 1;
   out_5459392450251934453[32] = 0;
   out_5459392450251934453[33] = 0;
   out_5459392450251934453[34] = 1;
   out_5459392450251934453[35] = 0;
   out_5459392450251934453[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_5459392450251934453[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_5459392450251934453[38] = 0;
   out_5459392450251934453[39] = -state[7];
   out_5459392450251934453[40] = state[6];
   out_5459392450251934453[41] = 0;
   out_5459392450251934453[42] = state[4];
   out_5459392450251934453[43] = -state[3];
   out_5459392450251934453[44] = 0;
   out_5459392450251934453[45] = 0;
   out_5459392450251934453[46] = 0;
   out_5459392450251934453[47] = 0;
   out_5459392450251934453[48] = 0;
   out_5459392450251934453[49] = 0;
   out_5459392450251934453[50] = 1;
   out_5459392450251934453[51] = 0;
   out_5459392450251934453[52] = 0;
   out_5459392450251934453[53] = 1;
}
void h_13(double *state, double *unused, double *out_246711448484685259) {
   out_246711448484685259[0] = state[3];
   out_246711448484685259[1] = state[4];
   out_246711448484685259[2] = state[5];
}
void H_13(double *state, double *unused, double *out_2271223591566125956) {
   out_2271223591566125956[0] = 0;
   out_2271223591566125956[1] = 0;
   out_2271223591566125956[2] = 0;
   out_2271223591566125956[3] = 1;
   out_2271223591566125956[4] = 0;
   out_2271223591566125956[5] = 0;
   out_2271223591566125956[6] = 0;
   out_2271223591566125956[7] = 0;
   out_2271223591566125956[8] = 0;
   out_2271223591566125956[9] = 0;
   out_2271223591566125956[10] = 0;
   out_2271223591566125956[11] = 0;
   out_2271223591566125956[12] = 0;
   out_2271223591566125956[13] = 0;
   out_2271223591566125956[14] = 0;
   out_2271223591566125956[15] = 0;
   out_2271223591566125956[16] = 0;
   out_2271223591566125956[17] = 0;
   out_2271223591566125956[18] = 0;
   out_2271223591566125956[19] = 0;
   out_2271223591566125956[20] = 0;
   out_2271223591566125956[21] = 0;
   out_2271223591566125956[22] = 1;
   out_2271223591566125956[23] = 0;
   out_2271223591566125956[24] = 0;
   out_2271223591566125956[25] = 0;
   out_2271223591566125956[26] = 0;
   out_2271223591566125956[27] = 0;
   out_2271223591566125956[28] = 0;
   out_2271223591566125956[29] = 0;
   out_2271223591566125956[30] = 0;
   out_2271223591566125956[31] = 0;
   out_2271223591566125956[32] = 0;
   out_2271223591566125956[33] = 0;
   out_2271223591566125956[34] = 0;
   out_2271223591566125956[35] = 0;
   out_2271223591566125956[36] = 0;
   out_2271223591566125956[37] = 0;
   out_2271223591566125956[38] = 0;
   out_2271223591566125956[39] = 0;
   out_2271223591566125956[40] = 0;
   out_2271223591566125956[41] = 1;
   out_2271223591566125956[42] = 0;
   out_2271223591566125956[43] = 0;
   out_2271223591566125956[44] = 0;
   out_2271223591566125956[45] = 0;
   out_2271223591566125956[46] = 0;
   out_2271223591566125956[47] = 0;
   out_2271223591566125956[48] = 0;
   out_2271223591566125956[49] = 0;
   out_2271223591566125956[50] = 0;
   out_2271223591566125956[51] = 0;
   out_2271223591566125956[52] = 0;
   out_2271223591566125956[53] = 0;
}
void h_14(double *state, double *unused, double *out_7926796355594948117) {
   out_7926796355594948117[0] = state[6];
   out_7926796355594948117[1] = state[7];
   out_7926796355594948117[2] = state[8];
}
void H_14(double *state, double *unused, double *out_4023838666061579141) {
   out_4023838666061579141[0] = 0;
   out_4023838666061579141[1] = 0;
   out_4023838666061579141[2] = 0;
   out_4023838666061579141[3] = 0;
   out_4023838666061579141[4] = 0;
   out_4023838666061579141[5] = 0;
   out_4023838666061579141[6] = 1;
   out_4023838666061579141[7] = 0;
   out_4023838666061579141[8] = 0;
   out_4023838666061579141[9] = 0;
   out_4023838666061579141[10] = 0;
   out_4023838666061579141[11] = 0;
   out_4023838666061579141[12] = 0;
   out_4023838666061579141[13] = 0;
   out_4023838666061579141[14] = 0;
   out_4023838666061579141[15] = 0;
   out_4023838666061579141[16] = 0;
   out_4023838666061579141[17] = 0;
   out_4023838666061579141[18] = 0;
   out_4023838666061579141[19] = 0;
   out_4023838666061579141[20] = 0;
   out_4023838666061579141[21] = 0;
   out_4023838666061579141[22] = 0;
   out_4023838666061579141[23] = 0;
   out_4023838666061579141[24] = 0;
   out_4023838666061579141[25] = 1;
   out_4023838666061579141[26] = 0;
   out_4023838666061579141[27] = 0;
   out_4023838666061579141[28] = 0;
   out_4023838666061579141[29] = 0;
   out_4023838666061579141[30] = 0;
   out_4023838666061579141[31] = 0;
   out_4023838666061579141[32] = 0;
   out_4023838666061579141[33] = 0;
   out_4023838666061579141[34] = 0;
   out_4023838666061579141[35] = 0;
   out_4023838666061579141[36] = 0;
   out_4023838666061579141[37] = 0;
   out_4023838666061579141[38] = 0;
   out_4023838666061579141[39] = 0;
   out_4023838666061579141[40] = 0;
   out_4023838666061579141[41] = 0;
   out_4023838666061579141[42] = 0;
   out_4023838666061579141[43] = 0;
   out_4023838666061579141[44] = 1;
   out_4023838666061579141[45] = 0;
   out_4023838666061579141[46] = 0;
   out_4023838666061579141[47] = 0;
   out_4023838666061579141[48] = 0;
   out_4023838666061579141[49] = 0;
   out_4023838666061579141[50] = 0;
   out_4023838666061579141[51] = 0;
   out_4023838666061579141[52] = 0;
   out_4023838666061579141[53] = 0;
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

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_8303482996506159674) {
  err_fun(nom_x, delta_x, out_8303482996506159674);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1253363579152155577) {
  inv_err_fun(nom_x, true_x, out_1253363579152155577);
}
void pose_H_mod_fun(double *state, double *out_2138997715649104949) {
  H_mod_fun(state, out_2138997715649104949);
}
void pose_f_fun(double *state, double dt, double *out_5678710463159178523) {
  f_fun(state,  dt, out_5678710463159178523);
}
void pose_F_fun(double *state, double dt, double *out_6016861990010156710) {
  F_fun(state,  dt, out_6016861990010156710);
}
void pose_h_4(double *state, double *unused, double *out_4061914875619689303) {
  h_4(state, unused, out_4061914875619689303);
}
void pose_H_4(double *state, double *unused, double *out_941050233766206845) {
  H_4(state, unused, out_941050233766206845);
}
void pose_h_10(double *state, double *unused, double *out_2826404171587420633) {
  h_10(state, unused, out_2826404171587420633);
}
void pose_H_10(double *state, double *unused, double *out_5459392450251934453) {
  H_10(state, unused, out_5459392450251934453);
}
void pose_h_13(double *state, double *unused, double *out_246711448484685259) {
  h_13(state, unused, out_246711448484685259);
}
void pose_H_13(double *state, double *unused, double *out_2271223591566125956) {
  H_13(state, unused, out_2271223591566125956);
}
void pose_h_14(double *state, double *unused, double *out_7926796355594948117) {
  h_14(state, unused, out_7926796355594948117);
}
void pose_H_14(double *state, double *unused, double *out_4023838666061579141) {
  H_14(state, unused, out_4023838666061579141);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
