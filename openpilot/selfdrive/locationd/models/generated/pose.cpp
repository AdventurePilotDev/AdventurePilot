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
void err_fun(double *nom_x, double *delta_x, double *out_6141702467059435904) {
   out_6141702467059435904[0] = delta_x[0] + nom_x[0];
   out_6141702467059435904[1] = delta_x[1] + nom_x[1];
   out_6141702467059435904[2] = delta_x[2] + nom_x[2];
   out_6141702467059435904[3] = delta_x[3] + nom_x[3];
   out_6141702467059435904[4] = delta_x[4] + nom_x[4];
   out_6141702467059435904[5] = delta_x[5] + nom_x[5];
   out_6141702467059435904[6] = delta_x[6] + nom_x[6];
   out_6141702467059435904[7] = delta_x[7] + nom_x[7];
   out_6141702467059435904[8] = delta_x[8] + nom_x[8];
   out_6141702467059435904[9] = delta_x[9] + nom_x[9];
   out_6141702467059435904[10] = delta_x[10] + nom_x[10];
   out_6141702467059435904[11] = delta_x[11] + nom_x[11];
   out_6141702467059435904[12] = delta_x[12] + nom_x[12];
   out_6141702467059435904[13] = delta_x[13] + nom_x[13];
   out_6141702467059435904[14] = delta_x[14] + nom_x[14];
   out_6141702467059435904[15] = delta_x[15] + nom_x[15];
   out_6141702467059435904[16] = delta_x[16] + nom_x[16];
   out_6141702467059435904[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4105349440840226725) {
   out_4105349440840226725[0] = -nom_x[0] + true_x[0];
   out_4105349440840226725[1] = -nom_x[1] + true_x[1];
   out_4105349440840226725[2] = -nom_x[2] + true_x[2];
   out_4105349440840226725[3] = -nom_x[3] + true_x[3];
   out_4105349440840226725[4] = -nom_x[4] + true_x[4];
   out_4105349440840226725[5] = -nom_x[5] + true_x[5];
   out_4105349440840226725[6] = -nom_x[6] + true_x[6];
   out_4105349440840226725[7] = -nom_x[7] + true_x[7];
   out_4105349440840226725[8] = -nom_x[8] + true_x[8];
   out_4105349440840226725[9] = -nom_x[9] + true_x[9];
   out_4105349440840226725[10] = -nom_x[10] + true_x[10];
   out_4105349440840226725[11] = -nom_x[11] + true_x[11];
   out_4105349440840226725[12] = -nom_x[12] + true_x[12];
   out_4105349440840226725[13] = -nom_x[13] + true_x[13];
   out_4105349440840226725[14] = -nom_x[14] + true_x[14];
   out_4105349440840226725[15] = -nom_x[15] + true_x[15];
   out_4105349440840226725[16] = -nom_x[16] + true_x[16];
   out_4105349440840226725[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_1069531205115132347) {
   out_1069531205115132347[0] = 1.0;
   out_1069531205115132347[1] = 0.0;
   out_1069531205115132347[2] = 0.0;
   out_1069531205115132347[3] = 0.0;
   out_1069531205115132347[4] = 0.0;
   out_1069531205115132347[5] = 0.0;
   out_1069531205115132347[6] = 0.0;
   out_1069531205115132347[7] = 0.0;
   out_1069531205115132347[8] = 0.0;
   out_1069531205115132347[9] = 0.0;
   out_1069531205115132347[10] = 0.0;
   out_1069531205115132347[11] = 0.0;
   out_1069531205115132347[12] = 0.0;
   out_1069531205115132347[13] = 0.0;
   out_1069531205115132347[14] = 0.0;
   out_1069531205115132347[15] = 0.0;
   out_1069531205115132347[16] = 0.0;
   out_1069531205115132347[17] = 0.0;
   out_1069531205115132347[18] = 0.0;
   out_1069531205115132347[19] = 1.0;
   out_1069531205115132347[20] = 0.0;
   out_1069531205115132347[21] = 0.0;
   out_1069531205115132347[22] = 0.0;
   out_1069531205115132347[23] = 0.0;
   out_1069531205115132347[24] = 0.0;
   out_1069531205115132347[25] = 0.0;
   out_1069531205115132347[26] = 0.0;
   out_1069531205115132347[27] = 0.0;
   out_1069531205115132347[28] = 0.0;
   out_1069531205115132347[29] = 0.0;
   out_1069531205115132347[30] = 0.0;
   out_1069531205115132347[31] = 0.0;
   out_1069531205115132347[32] = 0.0;
   out_1069531205115132347[33] = 0.0;
   out_1069531205115132347[34] = 0.0;
   out_1069531205115132347[35] = 0.0;
   out_1069531205115132347[36] = 0.0;
   out_1069531205115132347[37] = 0.0;
   out_1069531205115132347[38] = 1.0;
   out_1069531205115132347[39] = 0.0;
   out_1069531205115132347[40] = 0.0;
   out_1069531205115132347[41] = 0.0;
   out_1069531205115132347[42] = 0.0;
   out_1069531205115132347[43] = 0.0;
   out_1069531205115132347[44] = 0.0;
   out_1069531205115132347[45] = 0.0;
   out_1069531205115132347[46] = 0.0;
   out_1069531205115132347[47] = 0.0;
   out_1069531205115132347[48] = 0.0;
   out_1069531205115132347[49] = 0.0;
   out_1069531205115132347[50] = 0.0;
   out_1069531205115132347[51] = 0.0;
   out_1069531205115132347[52] = 0.0;
   out_1069531205115132347[53] = 0.0;
   out_1069531205115132347[54] = 0.0;
   out_1069531205115132347[55] = 0.0;
   out_1069531205115132347[56] = 0.0;
   out_1069531205115132347[57] = 1.0;
   out_1069531205115132347[58] = 0.0;
   out_1069531205115132347[59] = 0.0;
   out_1069531205115132347[60] = 0.0;
   out_1069531205115132347[61] = 0.0;
   out_1069531205115132347[62] = 0.0;
   out_1069531205115132347[63] = 0.0;
   out_1069531205115132347[64] = 0.0;
   out_1069531205115132347[65] = 0.0;
   out_1069531205115132347[66] = 0.0;
   out_1069531205115132347[67] = 0.0;
   out_1069531205115132347[68] = 0.0;
   out_1069531205115132347[69] = 0.0;
   out_1069531205115132347[70] = 0.0;
   out_1069531205115132347[71] = 0.0;
   out_1069531205115132347[72] = 0.0;
   out_1069531205115132347[73] = 0.0;
   out_1069531205115132347[74] = 0.0;
   out_1069531205115132347[75] = 0.0;
   out_1069531205115132347[76] = 1.0;
   out_1069531205115132347[77] = 0.0;
   out_1069531205115132347[78] = 0.0;
   out_1069531205115132347[79] = 0.0;
   out_1069531205115132347[80] = 0.0;
   out_1069531205115132347[81] = 0.0;
   out_1069531205115132347[82] = 0.0;
   out_1069531205115132347[83] = 0.0;
   out_1069531205115132347[84] = 0.0;
   out_1069531205115132347[85] = 0.0;
   out_1069531205115132347[86] = 0.0;
   out_1069531205115132347[87] = 0.0;
   out_1069531205115132347[88] = 0.0;
   out_1069531205115132347[89] = 0.0;
   out_1069531205115132347[90] = 0.0;
   out_1069531205115132347[91] = 0.0;
   out_1069531205115132347[92] = 0.0;
   out_1069531205115132347[93] = 0.0;
   out_1069531205115132347[94] = 0.0;
   out_1069531205115132347[95] = 1.0;
   out_1069531205115132347[96] = 0.0;
   out_1069531205115132347[97] = 0.0;
   out_1069531205115132347[98] = 0.0;
   out_1069531205115132347[99] = 0.0;
   out_1069531205115132347[100] = 0.0;
   out_1069531205115132347[101] = 0.0;
   out_1069531205115132347[102] = 0.0;
   out_1069531205115132347[103] = 0.0;
   out_1069531205115132347[104] = 0.0;
   out_1069531205115132347[105] = 0.0;
   out_1069531205115132347[106] = 0.0;
   out_1069531205115132347[107] = 0.0;
   out_1069531205115132347[108] = 0.0;
   out_1069531205115132347[109] = 0.0;
   out_1069531205115132347[110] = 0.0;
   out_1069531205115132347[111] = 0.0;
   out_1069531205115132347[112] = 0.0;
   out_1069531205115132347[113] = 0.0;
   out_1069531205115132347[114] = 1.0;
   out_1069531205115132347[115] = 0.0;
   out_1069531205115132347[116] = 0.0;
   out_1069531205115132347[117] = 0.0;
   out_1069531205115132347[118] = 0.0;
   out_1069531205115132347[119] = 0.0;
   out_1069531205115132347[120] = 0.0;
   out_1069531205115132347[121] = 0.0;
   out_1069531205115132347[122] = 0.0;
   out_1069531205115132347[123] = 0.0;
   out_1069531205115132347[124] = 0.0;
   out_1069531205115132347[125] = 0.0;
   out_1069531205115132347[126] = 0.0;
   out_1069531205115132347[127] = 0.0;
   out_1069531205115132347[128] = 0.0;
   out_1069531205115132347[129] = 0.0;
   out_1069531205115132347[130] = 0.0;
   out_1069531205115132347[131] = 0.0;
   out_1069531205115132347[132] = 0.0;
   out_1069531205115132347[133] = 1.0;
   out_1069531205115132347[134] = 0.0;
   out_1069531205115132347[135] = 0.0;
   out_1069531205115132347[136] = 0.0;
   out_1069531205115132347[137] = 0.0;
   out_1069531205115132347[138] = 0.0;
   out_1069531205115132347[139] = 0.0;
   out_1069531205115132347[140] = 0.0;
   out_1069531205115132347[141] = 0.0;
   out_1069531205115132347[142] = 0.0;
   out_1069531205115132347[143] = 0.0;
   out_1069531205115132347[144] = 0.0;
   out_1069531205115132347[145] = 0.0;
   out_1069531205115132347[146] = 0.0;
   out_1069531205115132347[147] = 0.0;
   out_1069531205115132347[148] = 0.0;
   out_1069531205115132347[149] = 0.0;
   out_1069531205115132347[150] = 0.0;
   out_1069531205115132347[151] = 0.0;
   out_1069531205115132347[152] = 1.0;
   out_1069531205115132347[153] = 0.0;
   out_1069531205115132347[154] = 0.0;
   out_1069531205115132347[155] = 0.0;
   out_1069531205115132347[156] = 0.0;
   out_1069531205115132347[157] = 0.0;
   out_1069531205115132347[158] = 0.0;
   out_1069531205115132347[159] = 0.0;
   out_1069531205115132347[160] = 0.0;
   out_1069531205115132347[161] = 0.0;
   out_1069531205115132347[162] = 0.0;
   out_1069531205115132347[163] = 0.0;
   out_1069531205115132347[164] = 0.0;
   out_1069531205115132347[165] = 0.0;
   out_1069531205115132347[166] = 0.0;
   out_1069531205115132347[167] = 0.0;
   out_1069531205115132347[168] = 0.0;
   out_1069531205115132347[169] = 0.0;
   out_1069531205115132347[170] = 0.0;
   out_1069531205115132347[171] = 1.0;
   out_1069531205115132347[172] = 0.0;
   out_1069531205115132347[173] = 0.0;
   out_1069531205115132347[174] = 0.0;
   out_1069531205115132347[175] = 0.0;
   out_1069531205115132347[176] = 0.0;
   out_1069531205115132347[177] = 0.0;
   out_1069531205115132347[178] = 0.0;
   out_1069531205115132347[179] = 0.0;
   out_1069531205115132347[180] = 0.0;
   out_1069531205115132347[181] = 0.0;
   out_1069531205115132347[182] = 0.0;
   out_1069531205115132347[183] = 0.0;
   out_1069531205115132347[184] = 0.0;
   out_1069531205115132347[185] = 0.0;
   out_1069531205115132347[186] = 0.0;
   out_1069531205115132347[187] = 0.0;
   out_1069531205115132347[188] = 0.0;
   out_1069531205115132347[189] = 0.0;
   out_1069531205115132347[190] = 1.0;
   out_1069531205115132347[191] = 0.0;
   out_1069531205115132347[192] = 0.0;
   out_1069531205115132347[193] = 0.0;
   out_1069531205115132347[194] = 0.0;
   out_1069531205115132347[195] = 0.0;
   out_1069531205115132347[196] = 0.0;
   out_1069531205115132347[197] = 0.0;
   out_1069531205115132347[198] = 0.0;
   out_1069531205115132347[199] = 0.0;
   out_1069531205115132347[200] = 0.0;
   out_1069531205115132347[201] = 0.0;
   out_1069531205115132347[202] = 0.0;
   out_1069531205115132347[203] = 0.0;
   out_1069531205115132347[204] = 0.0;
   out_1069531205115132347[205] = 0.0;
   out_1069531205115132347[206] = 0.0;
   out_1069531205115132347[207] = 0.0;
   out_1069531205115132347[208] = 0.0;
   out_1069531205115132347[209] = 1.0;
   out_1069531205115132347[210] = 0.0;
   out_1069531205115132347[211] = 0.0;
   out_1069531205115132347[212] = 0.0;
   out_1069531205115132347[213] = 0.0;
   out_1069531205115132347[214] = 0.0;
   out_1069531205115132347[215] = 0.0;
   out_1069531205115132347[216] = 0.0;
   out_1069531205115132347[217] = 0.0;
   out_1069531205115132347[218] = 0.0;
   out_1069531205115132347[219] = 0.0;
   out_1069531205115132347[220] = 0.0;
   out_1069531205115132347[221] = 0.0;
   out_1069531205115132347[222] = 0.0;
   out_1069531205115132347[223] = 0.0;
   out_1069531205115132347[224] = 0.0;
   out_1069531205115132347[225] = 0.0;
   out_1069531205115132347[226] = 0.0;
   out_1069531205115132347[227] = 0.0;
   out_1069531205115132347[228] = 1.0;
   out_1069531205115132347[229] = 0.0;
   out_1069531205115132347[230] = 0.0;
   out_1069531205115132347[231] = 0.0;
   out_1069531205115132347[232] = 0.0;
   out_1069531205115132347[233] = 0.0;
   out_1069531205115132347[234] = 0.0;
   out_1069531205115132347[235] = 0.0;
   out_1069531205115132347[236] = 0.0;
   out_1069531205115132347[237] = 0.0;
   out_1069531205115132347[238] = 0.0;
   out_1069531205115132347[239] = 0.0;
   out_1069531205115132347[240] = 0.0;
   out_1069531205115132347[241] = 0.0;
   out_1069531205115132347[242] = 0.0;
   out_1069531205115132347[243] = 0.0;
   out_1069531205115132347[244] = 0.0;
   out_1069531205115132347[245] = 0.0;
   out_1069531205115132347[246] = 0.0;
   out_1069531205115132347[247] = 1.0;
   out_1069531205115132347[248] = 0.0;
   out_1069531205115132347[249] = 0.0;
   out_1069531205115132347[250] = 0.0;
   out_1069531205115132347[251] = 0.0;
   out_1069531205115132347[252] = 0.0;
   out_1069531205115132347[253] = 0.0;
   out_1069531205115132347[254] = 0.0;
   out_1069531205115132347[255] = 0.0;
   out_1069531205115132347[256] = 0.0;
   out_1069531205115132347[257] = 0.0;
   out_1069531205115132347[258] = 0.0;
   out_1069531205115132347[259] = 0.0;
   out_1069531205115132347[260] = 0.0;
   out_1069531205115132347[261] = 0.0;
   out_1069531205115132347[262] = 0.0;
   out_1069531205115132347[263] = 0.0;
   out_1069531205115132347[264] = 0.0;
   out_1069531205115132347[265] = 0.0;
   out_1069531205115132347[266] = 1.0;
   out_1069531205115132347[267] = 0.0;
   out_1069531205115132347[268] = 0.0;
   out_1069531205115132347[269] = 0.0;
   out_1069531205115132347[270] = 0.0;
   out_1069531205115132347[271] = 0.0;
   out_1069531205115132347[272] = 0.0;
   out_1069531205115132347[273] = 0.0;
   out_1069531205115132347[274] = 0.0;
   out_1069531205115132347[275] = 0.0;
   out_1069531205115132347[276] = 0.0;
   out_1069531205115132347[277] = 0.0;
   out_1069531205115132347[278] = 0.0;
   out_1069531205115132347[279] = 0.0;
   out_1069531205115132347[280] = 0.0;
   out_1069531205115132347[281] = 0.0;
   out_1069531205115132347[282] = 0.0;
   out_1069531205115132347[283] = 0.0;
   out_1069531205115132347[284] = 0.0;
   out_1069531205115132347[285] = 1.0;
   out_1069531205115132347[286] = 0.0;
   out_1069531205115132347[287] = 0.0;
   out_1069531205115132347[288] = 0.0;
   out_1069531205115132347[289] = 0.0;
   out_1069531205115132347[290] = 0.0;
   out_1069531205115132347[291] = 0.0;
   out_1069531205115132347[292] = 0.0;
   out_1069531205115132347[293] = 0.0;
   out_1069531205115132347[294] = 0.0;
   out_1069531205115132347[295] = 0.0;
   out_1069531205115132347[296] = 0.0;
   out_1069531205115132347[297] = 0.0;
   out_1069531205115132347[298] = 0.0;
   out_1069531205115132347[299] = 0.0;
   out_1069531205115132347[300] = 0.0;
   out_1069531205115132347[301] = 0.0;
   out_1069531205115132347[302] = 0.0;
   out_1069531205115132347[303] = 0.0;
   out_1069531205115132347[304] = 1.0;
   out_1069531205115132347[305] = 0.0;
   out_1069531205115132347[306] = 0.0;
   out_1069531205115132347[307] = 0.0;
   out_1069531205115132347[308] = 0.0;
   out_1069531205115132347[309] = 0.0;
   out_1069531205115132347[310] = 0.0;
   out_1069531205115132347[311] = 0.0;
   out_1069531205115132347[312] = 0.0;
   out_1069531205115132347[313] = 0.0;
   out_1069531205115132347[314] = 0.0;
   out_1069531205115132347[315] = 0.0;
   out_1069531205115132347[316] = 0.0;
   out_1069531205115132347[317] = 0.0;
   out_1069531205115132347[318] = 0.0;
   out_1069531205115132347[319] = 0.0;
   out_1069531205115132347[320] = 0.0;
   out_1069531205115132347[321] = 0.0;
   out_1069531205115132347[322] = 0.0;
   out_1069531205115132347[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_8510548138278560005) {
   out_8510548138278560005[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_8510548138278560005[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_8510548138278560005[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_8510548138278560005[3] = dt*state[12] + state[3];
   out_8510548138278560005[4] = dt*state[13] + state[4];
   out_8510548138278560005[5] = dt*state[14] + state[5];
   out_8510548138278560005[6] = state[6];
   out_8510548138278560005[7] = state[7];
   out_8510548138278560005[8] = state[8];
   out_8510548138278560005[9] = state[9];
   out_8510548138278560005[10] = state[10];
   out_8510548138278560005[11] = state[11];
   out_8510548138278560005[12] = state[12];
   out_8510548138278560005[13] = state[13];
   out_8510548138278560005[14] = state[14];
   out_8510548138278560005[15] = state[15];
   out_8510548138278560005[16] = state[16];
   out_8510548138278560005[17] = state[17];
}
void F_fun(double *state, double dt, double *out_6693773329753767299) {
   out_6693773329753767299[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6693773329753767299[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6693773329753767299[2] = 0;
   out_6693773329753767299[3] = 0;
   out_6693773329753767299[4] = 0;
   out_6693773329753767299[5] = 0;
   out_6693773329753767299[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6693773329753767299[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6693773329753767299[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6693773329753767299[9] = 0;
   out_6693773329753767299[10] = 0;
   out_6693773329753767299[11] = 0;
   out_6693773329753767299[12] = 0;
   out_6693773329753767299[13] = 0;
   out_6693773329753767299[14] = 0;
   out_6693773329753767299[15] = 0;
   out_6693773329753767299[16] = 0;
   out_6693773329753767299[17] = 0;
   out_6693773329753767299[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6693773329753767299[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6693773329753767299[20] = 0;
   out_6693773329753767299[21] = 0;
   out_6693773329753767299[22] = 0;
   out_6693773329753767299[23] = 0;
   out_6693773329753767299[24] = 0;
   out_6693773329753767299[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6693773329753767299[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6693773329753767299[27] = 0;
   out_6693773329753767299[28] = 0;
   out_6693773329753767299[29] = 0;
   out_6693773329753767299[30] = 0;
   out_6693773329753767299[31] = 0;
   out_6693773329753767299[32] = 0;
   out_6693773329753767299[33] = 0;
   out_6693773329753767299[34] = 0;
   out_6693773329753767299[35] = 0;
   out_6693773329753767299[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6693773329753767299[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6693773329753767299[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6693773329753767299[39] = 0;
   out_6693773329753767299[40] = 0;
   out_6693773329753767299[41] = 0;
   out_6693773329753767299[42] = 0;
   out_6693773329753767299[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6693773329753767299[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6693773329753767299[45] = 0;
   out_6693773329753767299[46] = 0;
   out_6693773329753767299[47] = 0;
   out_6693773329753767299[48] = 0;
   out_6693773329753767299[49] = 0;
   out_6693773329753767299[50] = 0;
   out_6693773329753767299[51] = 0;
   out_6693773329753767299[52] = 0;
   out_6693773329753767299[53] = 0;
   out_6693773329753767299[54] = 0;
   out_6693773329753767299[55] = 0;
   out_6693773329753767299[56] = 0;
   out_6693773329753767299[57] = 1;
   out_6693773329753767299[58] = 0;
   out_6693773329753767299[59] = 0;
   out_6693773329753767299[60] = 0;
   out_6693773329753767299[61] = 0;
   out_6693773329753767299[62] = 0;
   out_6693773329753767299[63] = 0;
   out_6693773329753767299[64] = 0;
   out_6693773329753767299[65] = 0;
   out_6693773329753767299[66] = dt;
   out_6693773329753767299[67] = 0;
   out_6693773329753767299[68] = 0;
   out_6693773329753767299[69] = 0;
   out_6693773329753767299[70] = 0;
   out_6693773329753767299[71] = 0;
   out_6693773329753767299[72] = 0;
   out_6693773329753767299[73] = 0;
   out_6693773329753767299[74] = 0;
   out_6693773329753767299[75] = 0;
   out_6693773329753767299[76] = 1;
   out_6693773329753767299[77] = 0;
   out_6693773329753767299[78] = 0;
   out_6693773329753767299[79] = 0;
   out_6693773329753767299[80] = 0;
   out_6693773329753767299[81] = 0;
   out_6693773329753767299[82] = 0;
   out_6693773329753767299[83] = 0;
   out_6693773329753767299[84] = 0;
   out_6693773329753767299[85] = dt;
   out_6693773329753767299[86] = 0;
   out_6693773329753767299[87] = 0;
   out_6693773329753767299[88] = 0;
   out_6693773329753767299[89] = 0;
   out_6693773329753767299[90] = 0;
   out_6693773329753767299[91] = 0;
   out_6693773329753767299[92] = 0;
   out_6693773329753767299[93] = 0;
   out_6693773329753767299[94] = 0;
   out_6693773329753767299[95] = 1;
   out_6693773329753767299[96] = 0;
   out_6693773329753767299[97] = 0;
   out_6693773329753767299[98] = 0;
   out_6693773329753767299[99] = 0;
   out_6693773329753767299[100] = 0;
   out_6693773329753767299[101] = 0;
   out_6693773329753767299[102] = 0;
   out_6693773329753767299[103] = 0;
   out_6693773329753767299[104] = dt;
   out_6693773329753767299[105] = 0;
   out_6693773329753767299[106] = 0;
   out_6693773329753767299[107] = 0;
   out_6693773329753767299[108] = 0;
   out_6693773329753767299[109] = 0;
   out_6693773329753767299[110] = 0;
   out_6693773329753767299[111] = 0;
   out_6693773329753767299[112] = 0;
   out_6693773329753767299[113] = 0;
   out_6693773329753767299[114] = 1;
   out_6693773329753767299[115] = 0;
   out_6693773329753767299[116] = 0;
   out_6693773329753767299[117] = 0;
   out_6693773329753767299[118] = 0;
   out_6693773329753767299[119] = 0;
   out_6693773329753767299[120] = 0;
   out_6693773329753767299[121] = 0;
   out_6693773329753767299[122] = 0;
   out_6693773329753767299[123] = 0;
   out_6693773329753767299[124] = 0;
   out_6693773329753767299[125] = 0;
   out_6693773329753767299[126] = 0;
   out_6693773329753767299[127] = 0;
   out_6693773329753767299[128] = 0;
   out_6693773329753767299[129] = 0;
   out_6693773329753767299[130] = 0;
   out_6693773329753767299[131] = 0;
   out_6693773329753767299[132] = 0;
   out_6693773329753767299[133] = 1;
   out_6693773329753767299[134] = 0;
   out_6693773329753767299[135] = 0;
   out_6693773329753767299[136] = 0;
   out_6693773329753767299[137] = 0;
   out_6693773329753767299[138] = 0;
   out_6693773329753767299[139] = 0;
   out_6693773329753767299[140] = 0;
   out_6693773329753767299[141] = 0;
   out_6693773329753767299[142] = 0;
   out_6693773329753767299[143] = 0;
   out_6693773329753767299[144] = 0;
   out_6693773329753767299[145] = 0;
   out_6693773329753767299[146] = 0;
   out_6693773329753767299[147] = 0;
   out_6693773329753767299[148] = 0;
   out_6693773329753767299[149] = 0;
   out_6693773329753767299[150] = 0;
   out_6693773329753767299[151] = 0;
   out_6693773329753767299[152] = 1;
   out_6693773329753767299[153] = 0;
   out_6693773329753767299[154] = 0;
   out_6693773329753767299[155] = 0;
   out_6693773329753767299[156] = 0;
   out_6693773329753767299[157] = 0;
   out_6693773329753767299[158] = 0;
   out_6693773329753767299[159] = 0;
   out_6693773329753767299[160] = 0;
   out_6693773329753767299[161] = 0;
   out_6693773329753767299[162] = 0;
   out_6693773329753767299[163] = 0;
   out_6693773329753767299[164] = 0;
   out_6693773329753767299[165] = 0;
   out_6693773329753767299[166] = 0;
   out_6693773329753767299[167] = 0;
   out_6693773329753767299[168] = 0;
   out_6693773329753767299[169] = 0;
   out_6693773329753767299[170] = 0;
   out_6693773329753767299[171] = 1;
   out_6693773329753767299[172] = 0;
   out_6693773329753767299[173] = 0;
   out_6693773329753767299[174] = 0;
   out_6693773329753767299[175] = 0;
   out_6693773329753767299[176] = 0;
   out_6693773329753767299[177] = 0;
   out_6693773329753767299[178] = 0;
   out_6693773329753767299[179] = 0;
   out_6693773329753767299[180] = 0;
   out_6693773329753767299[181] = 0;
   out_6693773329753767299[182] = 0;
   out_6693773329753767299[183] = 0;
   out_6693773329753767299[184] = 0;
   out_6693773329753767299[185] = 0;
   out_6693773329753767299[186] = 0;
   out_6693773329753767299[187] = 0;
   out_6693773329753767299[188] = 0;
   out_6693773329753767299[189] = 0;
   out_6693773329753767299[190] = 1;
   out_6693773329753767299[191] = 0;
   out_6693773329753767299[192] = 0;
   out_6693773329753767299[193] = 0;
   out_6693773329753767299[194] = 0;
   out_6693773329753767299[195] = 0;
   out_6693773329753767299[196] = 0;
   out_6693773329753767299[197] = 0;
   out_6693773329753767299[198] = 0;
   out_6693773329753767299[199] = 0;
   out_6693773329753767299[200] = 0;
   out_6693773329753767299[201] = 0;
   out_6693773329753767299[202] = 0;
   out_6693773329753767299[203] = 0;
   out_6693773329753767299[204] = 0;
   out_6693773329753767299[205] = 0;
   out_6693773329753767299[206] = 0;
   out_6693773329753767299[207] = 0;
   out_6693773329753767299[208] = 0;
   out_6693773329753767299[209] = 1;
   out_6693773329753767299[210] = 0;
   out_6693773329753767299[211] = 0;
   out_6693773329753767299[212] = 0;
   out_6693773329753767299[213] = 0;
   out_6693773329753767299[214] = 0;
   out_6693773329753767299[215] = 0;
   out_6693773329753767299[216] = 0;
   out_6693773329753767299[217] = 0;
   out_6693773329753767299[218] = 0;
   out_6693773329753767299[219] = 0;
   out_6693773329753767299[220] = 0;
   out_6693773329753767299[221] = 0;
   out_6693773329753767299[222] = 0;
   out_6693773329753767299[223] = 0;
   out_6693773329753767299[224] = 0;
   out_6693773329753767299[225] = 0;
   out_6693773329753767299[226] = 0;
   out_6693773329753767299[227] = 0;
   out_6693773329753767299[228] = 1;
   out_6693773329753767299[229] = 0;
   out_6693773329753767299[230] = 0;
   out_6693773329753767299[231] = 0;
   out_6693773329753767299[232] = 0;
   out_6693773329753767299[233] = 0;
   out_6693773329753767299[234] = 0;
   out_6693773329753767299[235] = 0;
   out_6693773329753767299[236] = 0;
   out_6693773329753767299[237] = 0;
   out_6693773329753767299[238] = 0;
   out_6693773329753767299[239] = 0;
   out_6693773329753767299[240] = 0;
   out_6693773329753767299[241] = 0;
   out_6693773329753767299[242] = 0;
   out_6693773329753767299[243] = 0;
   out_6693773329753767299[244] = 0;
   out_6693773329753767299[245] = 0;
   out_6693773329753767299[246] = 0;
   out_6693773329753767299[247] = 1;
   out_6693773329753767299[248] = 0;
   out_6693773329753767299[249] = 0;
   out_6693773329753767299[250] = 0;
   out_6693773329753767299[251] = 0;
   out_6693773329753767299[252] = 0;
   out_6693773329753767299[253] = 0;
   out_6693773329753767299[254] = 0;
   out_6693773329753767299[255] = 0;
   out_6693773329753767299[256] = 0;
   out_6693773329753767299[257] = 0;
   out_6693773329753767299[258] = 0;
   out_6693773329753767299[259] = 0;
   out_6693773329753767299[260] = 0;
   out_6693773329753767299[261] = 0;
   out_6693773329753767299[262] = 0;
   out_6693773329753767299[263] = 0;
   out_6693773329753767299[264] = 0;
   out_6693773329753767299[265] = 0;
   out_6693773329753767299[266] = 1;
   out_6693773329753767299[267] = 0;
   out_6693773329753767299[268] = 0;
   out_6693773329753767299[269] = 0;
   out_6693773329753767299[270] = 0;
   out_6693773329753767299[271] = 0;
   out_6693773329753767299[272] = 0;
   out_6693773329753767299[273] = 0;
   out_6693773329753767299[274] = 0;
   out_6693773329753767299[275] = 0;
   out_6693773329753767299[276] = 0;
   out_6693773329753767299[277] = 0;
   out_6693773329753767299[278] = 0;
   out_6693773329753767299[279] = 0;
   out_6693773329753767299[280] = 0;
   out_6693773329753767299[281] = 0;
   out_6693773329753767299[282] = 0;
   out_6693773329753767299[283] = 0;
   out_6693773329753767299[284] = 0;
   out_6693773329753767299[285] = 1;
   out_6693773329753767299[286] = 0;
   out_6693773329753767299[287] = 0;
   out_6693773329753767299[288] = 0;
   out_6693773329753767299[289] = 0;
   out_6693773329753767299[290] = 0;
   out_6693773329753767299[291] = 0;
   out_6693773329753767299[292] = 0;
   out_6693773329753767299[293] = 0;
   out_6693773329753767299[294] = 0;
   out_6693773329753767299[295] = 0;
   out_6693773329753767299[296] = 0;
   out_6693773329753767299[297] = 0;
   out_6693773329753767299[298] = 0;
   out_6693773329753767299[299] = 0;
   out_6693773329753767299[300] = 0;
   out_6693773329753767299[301] = 0;
   out_6693773329753767299[302] = 0;
   out_6693773329753767299[303] = 0;
   out_6693773329753767299[304] = 1;
   out_6693773329753767299[305] = 0;
   out_6693773329753767299[306] = 0;
   out_6693773329753767299[307] = 0;
   out_6693773329753767299[308] = 0;
   out_6693773329753767299[309] = 0;
   out_6693773329753767299[310] = 0;
   out_6693773329753767299[311] = 0;
   out_6693773329753767299[312] = 0;
   out_6693773329753767299[313] = 0;
   out_6693773329753767299[314] = 0;
   out_6693773329753767299[315] = 0;
   out_6693773329753767299[316] = 0;
   out_6693773329753767299[317] = 0;
   out_6693773329753767299[318] = 0;
   out_6693773329753767299[319] = 0;
   out_6693773329753767299[320] = 0;
   out_6693773329753767299[321] = 0;
   out_6693773329753767299[322] = 0;
   out_6693773329753767299[323] = 1;
}
void h_4(double *state, double *unused, double *out_7828539675680852576) {
   out_7828539675680852576[0] = state[6] + state[9];
   out_7828539675680852576[1] = state[7] + state[10];
   out_7828539675680852576[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_6173556229782494493) {
   out_6173556229782494493[0] = 0;
   out_6173556229782494493[1] = 0;
   out_6173556229782494493[2] = 0;
   out_6173556229782494493[3] = 0;
   out_6173556229782494493[4] = 0;
   out_6173556229782494493[5] = 0;
   out_6173556229782494493[6] = 1;
   out_6173556229782494493[7] = 0;
   out_6173556229782494493[8] = 0;
   out_6173556229782494493[9] = 1;
   out_6173556229782494493[10] = 0;
   out_6173556229782494493[11] = 0;
   out_6173556229782494493[12] = 0;
   out_6173556229782494493[13] = 0;
   out_6173556229782494493[14] = 0;
   out_6173556229782494493[15] = 0;
   out_6173556229782494493[16] = 0;
   out_6173556229782494493[17] = 0;
   out_6173556229782494493[18] = 0;
   out_6173556229782494493[19] = 0;
   out_6173556229782494493[20] = 0;
   out_6173556229782494493[21] = 0;
   out_6173556229782494493[22] = 0;
   out_6173556229782494493[23] = 0;
   out_6173556229782494493[24] = 0;
   out_6173556229782494493[25] = 1;
   out_6173556229782494493[26] = 0;
   out_6173556229782494493[27] = 0;
   out_6173556229782494493[28] = 1;
   out_6173556229782494493[29] = 0;
   out_6173556229782494493[30] = 0;
   out_6173556229782494493[31] = 0;
   out_6173556229782494493[32] = 0;
   out_6173556229782494493[33] = 0;
   out_6173556229782494493[34] = 0;
   out_6173556229782494493[35] = 0;
   out_6173556229782494493[36] = 0;
   out_6173556229782494493[37] = 0;
   out_6173556229782494493[38] = 0;
   out_6173556229782494493[39] = 0;
   out_6173556229782494493[40] = 0;
   out_6173556229782494493[41] = 0;
   out_6173556229782494493[42] = 0;
   out_6173556229782494493[43] = 0;
   out_6173556229782494493[44] = 1;
   out_6173556229782494493[45] = 0;
   out_6173556229782494493[46] = 0;
   out_6173556229782494493[47] = 1;
   out_6173556229782494493[48] = 0;
   out_6173556229782494493[49] = 0;
   out_6173556229782494493[50] = 0;
   out_6173556229782494493[51] = 0;
   out_6173556229782494493[52] = 0;
   out_6173556229782494493[53] = 0;
}
void h_10(double *state, double *unused, double *out_4163527471218703321) {
   out_4163527471218703321[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_4163527471218703321[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_4163527471218703321[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_6764965437399920340) {
   out_6764965437399920340[0] = 0;
   out_6764965437399920340[1] = 9.8100000000000005*cos(state[1]);
   out_6764965437399920340[2] = 0;
   out_6764965437399920340[3] = 0;
   out_6764965437399920340[4] = -state[8];
   out_6764965437399920340[5] = state[7];
   out_6764965437399920340[6] = 0;
   out_6764965437399920340[7] = state[5];
   out_6764965437399920340[8] = -state[4];
   out_6764965437399920340[9] = 0;
   out_6764965437399920340[10] = 0;
   out_6764965437399920340[11] = 0;
   out_6764965437399920340[12] = 1;
   out_6764965437399920340[13] = 0;
   out_6764965437399920340[14] = 0;
   out_6764965437399920340[15] = 1;
   out_6764965437399920340[16] = 0;
   out_6764965437399920340[17] = 0;
   out_6764965437399920340[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_6764965437399920340[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_6764965437399920340[20] = 0;
   out_6764965437399920340[21] = state[8];
   out_6764965437399920340[22] = 0;
   out_6764965437399920340[23] = -state[6];
   out_6764965437399920340[24] = -state[5];
   out_6764965437399920340[25] = 0;
   out_6764965437399920340[26] = state[3];
   out_6764965437399920340[27] = 0;
   out_6764965437399920340[28] = 0;
   out_6764965437399920340[29] = 0;
   out_6764965437399920340[30] = 0;
   out_6764965437399920340[31] = 1;
   out_6764965437399920340[32] = 0;
   out_6764965437399920340[33] = 0;
   out_6764965437399920340[34] = 1;
   out_6764965437399920340[35] = 0;
   out_6764965437399920340[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_6764965437399920340[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_6764965437399920340[38] = 0;
   out_6764965437399920340[39] = -state[7];
   out_6764965437399920340[40] = state[6];
   out_6764965437399920340[41] = 0;
   out_6764965437399920340[42] = state[4];
   out_6764965437399920340[43] = -state[3];
   out_6764965437399920340[44] = 0;
   out_6764965437399920340[45] = 0;
   out_6764965437399920340[46] = 0;
   out_6764965437399920340[47] = 0;
   out_6764965437399920340[48] = 0;
   out_6764965437399920340[49] = 0;
   out_6764965437399920340[50] = 1;
   out_6764965437399920340[51] = 0;
   out_6764965437399920340[52] = 0;
   out_6764965437399920340[53] = 1;
}
void h_13(double *state, double *unused, double *out_6462445580674845896) {
   out_6462445580674845896[0] = state[3];
   out_6462445580674845896[1] = state[4];
   out_6462445580674845896[2] = state[5];
}
void H_13(double *state, double *unused, double *out_6738158149464338597) {
   out_6738158149464338597[0] = 0;
   out_6738158149464338597[1] = 0;
   out_6738158149464338597[2] = 0;
   out_6738158149464338597[3] = 1;
   out_6738158149464338597[4] = 0;
   out_6738158149464338597[5] = 0;
   out_6738158149464338597[6] = 0;
   out_6738158149464338597[7] = 0;
   out_6738158149464338597[8] = 0;
   out_6738158149464338597[9] = 0;
   out_6738158149464338597[10] = 0;
   out_6738158149464338597[11] = 0;
   out_6738158149464338597[12] = 0;
   out_6738158149464338597[13] = 0;
   out_6738158149464338597[14] = 0;
   out_6738158149464338597[15] = 0;
   out_6738158149464338597[16] = 0;
   out_6738158149464338597[17] = 0;
   out_6738158149464338597[18] = 0;
   out_6738158149464338597[19] = 0;
   out_6738158149464338597[20] = 0;
   out_6738158149464338597[21] = 0;
   out_6738158149464338597[22] = 1;
   out_6738158149464338597[23] = 0;
   out_6738158149464338597[24] = 0;
   out_6738158149464338597[25] = 0;
   out_6738158149464338597[26] = 0;
   out_6738158149464338597[27] = 0;
   out_6738158149464338597[28] = 0;
   out_6738158149464338597[29] = 0;
   out_6738158149464338597[30] = 0;
   out_6738158149464338597[31] = 0;
   out_6738158149464338597[32] = 0;
   out_6738158149464338597[33] = 0;
   out_6738158149464338597[34] = 0;
   out_6738158149464338597[35] = 0;
   out_6738158149464338597[36] = 0;
   out_6738158149464338597[37] = 0;
   out_6738158149464338597[38] = 0;
   out_6738158149464338597[39] = 0;
   out_6738158149464338597[40] = 0;
   out_6738158149464338597[41] = 1;
   out_6738158149464338597[42] = 0;
   out_6738158149464338597[43] = 0;
   out_6738158149464338597[44] = 0;
   out_6738158149464338597[45] = 0;
   out_6738158149464338597[46] = 0;
   out_6738158149464338597[47] = 0;
   out_6738158149464338597[48] = 0;
   out_6738158149464338597[49] = 0;
   out_6738158149464338597[50] = 0;
   out_6738158149464338597[51] = 0;
   out_6738158149464338597[52] = 0;
   out_6738158149464338597[53] = 0;
}
void h_14(double *state, double *unused, double *out_2204304724535696002) {
   out_2204304724535696002[0] = state[6];
   out_2204304724535696002[1] = state[7];
   out_2204304724535696002[2] = state[8];
}
void H_14(double *state, double *unused, double *out_3090767797487122197) {
   out_3090767797487122197[0] = 0;
   out_3090767797487122197[1] = 0;
   out_3090767797487122197[2] = 0;
   out_3090767797487122197[3] = 0;
   out_3090767797487122197[4] = 0;
   out_3090767797487122197[5] = 0;
   out_3090767797487122197[6] = 1;
   out_3090767797487122197[7] = 0;
   out_3090767797487122197[8] = 0;
   out_3090767797487122197[9] = 0;
   out_3090767797487122197[10] = 0;
   out_3090767797487122197[11] = 0;
   out_3090767797487122197[12] = 0;
   out_3090767797487122197[13] = 0;
   out_3090767797487122197[14] = 0;
   out_3090767797487122197[15] = 0;
   out_3090767797487122197[16] = 0;
   out_3090767797487122197[17] = 0;
   out_3090767797487122197[18] = 0;
   out_3090767797487122197[19] = 0;
   out_3090767797487122197[20] = 0;
   out_3090767797487122197[21] = 0;
   out_3090767797487122197[22] = 0;
   out_3090767797487122197[23] = 0;
   out_3090767797487122197[24] = 0;
   out_3090767797487122197[25] = 1;
   out_3090767797487122197[26] = 0;
   out_3090767797487122197[27] = 0;
   out_3090767797487122197[28] = 0;
   out_3090767797487122197[29] = 0;
   out_3090767797487122197[30] = 0;
   out_3090767797487122197[31] = 0;
   out_3090767797487122197[32] = 0;
   out_3090767797487122197[33] = 0;
   out_3090767797487122197[34] = 0;
   out_3090767797487122197[35] = 0;
   out_3090767797487122197[36] = 0;
   out_3090767797487122197[37] = 0;
   out_3090767797487122197[38] = 0;
   out_3090767797487122197[39] = 0;
   out_3090767797487122197[40] = 0;
   out_3090767797487122197[41] = 0;
   out_3090767797487122197[42] = 0;
   out_3090767797487122197[43] = 0;
   out_3090767797487122197[44] = 1;
   out_3090767797487122197[45] = 0;
   out_3090767797487122197[46] = 0;
   out_3090767797487122197[47] = 0;
   out_3090767797487122197[48] = 0;
   out_3090767797487122197[49] = 0;
   out_3090767797487122197[50] = 0;
   out_3090767797487122197[51] = 0;
   out_3090767797487122197[52] = 0;
   out_3090767797487122197[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_6141702467059435904) {
  err_fun(nom_x, delta_x, out_6141702467059435904);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4105349440840226725) {
  inv_err_fun(nom_x, true_x, out_4105349440840226725);
}
void pose_H_mod_fun(double *state, double *out_1069531205115132347) {
  H_mod_fun(state, out_1069531205115132347);
}
void pose_f_fun(double *state, double dt, double *out_8510548138278560005) {
  f_fun(state,  dt, out_8510548138278560005);
}
void pose_F_fun(double *state, double dt, double *out_6693773329753767299) {
  F_fun(state,  dt, out_6693773329753767299);
}
void pose_h_4(double *state, double *unused, double *out_7828539675680852576) {
  h_4(state, unused, out_7828539675680852576);
}
void pose_H_4(double *state, double *unused, double *out_6173556229782494493) {
  H_4(state, unused, out_6173556229782494493);
}
void pose_h_10(double *state, double *unused, double *out_4163527471218703321) {
  h_10(state, unused, out_4163527471218703321);
}
void pose_H_10(double *state, double *unused, double *out_6764965437399920340) {
  H_10(state, unused, out_6764965437399920340);
}
void pose_h_13(double *state, double *unused, double *out_6462445580674845896) {
  h_13(state, unused, out_6462445580674845896);
}
void pose_H_13(double *state, double *unused, double *out_6738158149464338597) {
  H_13(state, unused, out_6738158149464338597);
}
void pose_h_14(double *state, double *unused, double *out_2204304724535696002) {
  h_14(state, unused, out_2204304724535696002);
}
void pose_H_14(double *state, double *unused, double *out_3090767797487122197) {
  H_14(state, unused, out_3090767797487122197);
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
