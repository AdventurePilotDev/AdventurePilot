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
void err_fun(double *nom_x, double *delta_x, double *out_7043914925795053912) {
   out_7043914925795053912[0] = delta_x[0] + nom_x[0];
   out_7043914925795053912[1] = delta_x[1] + nom_x[1];
   out_7043914925795053912[2] = delta_x[2] + nom_x[2];
   out_7043914925795053912[3] = delta_x[3] + nom_x[3];
   out_7043914925795053912[4] = delta_x[4] + nom_x[4];
   out_7043914925795053912[5] = delta_x[5] + nom_x[5];
   out_7043914925795053912[6] = delta_x[6] + nom_x[6];
   out_7043914925795053912[7] = delta_x[7] + nom_x[7];
   out_7043914925795053912[8] = delta_x[8] + nom_x[8];
   out_7043914925795053912[9] = delta_x[9] + nom_x[9];
   out_7043914925795053912[10] = delta_x[10] + nom_x[10];
   out_7043914925795053912[11] = delta_x[11] + nom_x[11];
   out_7043914925795053912[12] = delta_x[12] + nom_x[12];
   out_7043914925795053912[13] = delta_x[13] + nom_x[13];
   out_7043914925795053912[14] = delta_x[14] + nom_x[14];
   out_7043914925795053912[15] = delta_x[15] + nom_x[15];
   out_7043914925795053912[16] = delta_x[16] + nom_x[16];
   out_7043914925795053912[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_421991847160312520) {
   out_421991847160312520[0] = -nom_x[0] + true_x[0];
   out_421991847160312520[1] = -nom_x[1] + true_x[1];
   out_421991847160312520[2] = -nom_x[2] + true_x[2];
   out_421991847160312520[3] = -nom_x[3] + true_x[3];
   out_421991847160312520[4] = -nom_x[4] + true_x[4];
   out_421991847160312520[5] = -nom_x[5] + true_x[5];
   out_421991847160312520[6] = -nom_x[6] + true_x[6];
   out_421991847160312520[7] = -nom_x[7] + true_x[7];
   out_421991847160312520[8] = -nom_x[8] + true_x[8];
   out_421991847160312520[9] = -nom_x[9] + true_x[9];
   out_421991847160312520[10] = -nom_x[10] + true_x[10];
   out_421991847160312520[11] = -nom_x[11] + true_x[11];
   out_421991847160312520[12] = -nom_x[12] + true_x[12];
   out_421991847160312520[13] = -nom_x[13] + true_x[13];
   out_421991847160312520[14] = -nom_x[14] + true_x[14];
   out_421991847160312520[15] = -nom_x[15] + true_x[15];
   out_421991847160312520[16] = -nom_x[16] + true_x[16];
   out_421991847160312520[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_993620529106940068) {
   out_993620529106940068[0] = 1.0;
   out_993620529106940068[1] = 0.0;
   out_993620529106940068[2] = 0.0;
   out_993620529106940068[3] = 0.0;
   out_993620529106940068[4] = 0.0;
   out_993620529106940068[5] = 0.0;
   out_993620529106940068[6] = 0.0;
   out_993620529106940068[7] = 0.0;
   out_993620529106940068[8] = 0.0;
   out_993620529106940068[9] = 0.0;
   out_993620529106940068[10] = 0.0;
   out_993620529106940068[11] = 0.0;
   out_993620529106940068[12] = 0.0;
   out_993620529106940068[13] = 0.0;
   out_993620529106940068[14] = 0.0;
   out_993620529106940068[15] = 0.0;
   out_993620529106940068[16] = 0.0;
   out_993620529106940068[17] = 0.0;
   out_993620529106940068[18] = 0.0;
   out_993620529106940068[19] = 1.0;
   out_993620529106940068[20] = 0.0;
   out_993620529106940068[21] = 0.0;
   out_993620529106940068[22] = 0.0;
   out_993620529106940068[23] = 0.0;
   out_993620529106940068[24] = 0.0;
   out_993620529106940068[25] = 0.0;
   out_993620529106940068[26] = 0.0;
   out_993620529106940068[27] = 0.0;
   out_993620529106940068[28] = 0.0;
   out_993620529106940068[29] = 0.0;
   out_993620529106940068[30] = 0.0;
   out_993620529106940068[31] = 0.0;
   out_993620529106940068[32] = 0.0;
   out_993620529106940068[33] = 0.0;
   out_993620529106940068[34] = 0.0;
   out_993620529106940068[35] = 0.0;
   out_993620529106940068[36] = 0.0;
   out_993620529106940068[37] = 0.0;
   out_993620529106940068[38] = 1.0;
   out_993620529106940068[39] = 0.0;
   out_993620529106940068[40] = 0.0;
   out_993620529106940068[41] = 0.0;
   out_993620529106940068[42] = 0.0;
   out_993620529106940068[43] = 0.0;
   out_993620529106940068[44] = 0.0;
   out_993620529106940068[45] = 0.0;
   out_993620529106940068[46] = 0.0;
   out_993620529106940068[47] = 0.0;
   out_993620529106940068[48] = 0.0;
   out_993620529106940068[49] = 0.0;
   out_993620529106940068[50] = 0.0;
   out_993620529106940068[51] = 0.0;
   out_993620529106940068[52] = 0.0;
   out_993620529106940068[53] = 0.0;
   out_993620529106940068[54] = 0.0;
   out_993620529106940068[55] = 0.0;
   out_993620529106940068[56] = 0.0;
   out_993620529106940068[57] = 1.0;
   out_993620529106940068[58] = 0.0;
   out_993620529106940068[59] = 0.0;
   out_993620529106940068[60] = 0.0;
   out_993620529106940068[61] = 0.0;
   out_993620529106940068[62] = 0.0;
   out_993620529106940068[63] = 0.0;
   out_993620529106940068[64] = 0.0;
   out_993620529106940068[65] = 0.0;
   out_993620529106940068[66] = 0.0;
   out_993620529106940068[67] = 0.0;
   out_993620529106940068[68] = 0.0;
   out_993620529106940068[69] = 0.0;
   out_993620529106940068[70] = 0.0;
   out_993620529106940068[71] = 0.0;
   out_993620529106940068[72] = 0.0;
   out_993620529106940068[73] = 0.0;
   out_993620529106940068[74] = 0.0;
   out_993620529106940068[75] = 0.0;
   out_993620529106940068[76] = 1.0;
   out_993620529106940068[77] = 0.0;
   out_993620529106940068[78] = 0.0;
   out_993620529106940068[79] = 0.0;
   out_993620529106940068[80] = 0.0;
   out_993620529106940068[81] = 0.0;
   out_993620529106940068[82] = 0.0;
   out_993620529106940068[83] = 0.0;
   out_993620529106940068[84] = 0.0;
   out_993620529106940068[85] = 0.0;
   out_993620529106940068[86] = 0.0;
   out_993620529106940068[87] = 0.0;
   out_993620529106940068[88] = 0.0;
   out_993620529106940068[89] = 0.0;
   out_993620529106940068[90] = 0.0;
   out_993620529106940068[91] = 0.0;
   out_993620529106940068[92] = 0.0;
   out_993620529106940068[93] = 0.0;
   out_993620529106940068[94] = 0.0;
   out_993620529106940068[95] = 1.0;
   out_993620529106940068[96] = 0.0;
   out_993620529106940068[97] = 0.0;
   out_993620529106940068[98] = 0.0;
   out_993620529106940068[99] = 0.0;
   out_993620529106940068[100] = 0.0;
   out_993620529106940068[101] = 0.0;
   out_993620529106940068[102] = 0.0;
   out_993620529106940068[103] = 0.0;
   out_993620529106940068[104] = 0.0;
   out_993620529106940068[105] = 0.0;
   out_993620529106940068[106] = 0.0;
   out_993620529106940068[107] = 0.0;
   out_993620529106940068[108] = 0.0;
   out_993620529106940068[109] = 0.0;
   out_993620529106940068[110] = 0.0;
   out_993620529106940068[111] = 0.0;
   out_993620529106940068[112] = 0.0;
   out_993620529106940068[113] = 0.0;
   out_993620529106940068[114] = 1.0;
   out_993620529106940068[115] = 0.0;
   out_993620529106940068[116] = 0.0;
   out_993620529106940068[117] = 0.0;
   out_993620529106940068[118] = 0.0;
   out_993620529106940068[119] = 0.0;
   out_993620529106940068[120] = 0.0;
   out_993620529106940068[121] = 0.0;
   out_993620529106940068[122] = 0.0;
   out_993620529106940068[123] = 0.0;
   out_993620529106940068[124] = 0.0;
   out_993620529106940068[125] = 0.0;
   out_993620529106940068[126] = 0.0;
   out_993620529106940068[127] = 0.0;
   out_993620529106940068[128] = 0.0;
   out_993620529106940068[129] = 0.0;
   out_993620529106940068[130] = 0.0;
   out_993620529106940068[131] = 0.0;
   out_993620529106940068[132] = 0.0;
   out_993620529106940068[133] = 1.0;
   out_993620529106940068[134] = 0.0;
   out_993620529106940068[135] = 0.0;
   out_993620529106940068[136] = 0.0;
   out_993620529106940068[137] = 0.0;
   out_993620529106940068[138] = 0.0;
   out_993620529106940068[139] = 0.0;
   out_993620529106940068[140] = 0.0;
   out_993620529106940068[141] = 0.0;
   out_993620529106940068[142] = 0.0;
   out_993620529106940068[143] = 0.0;
   out_993620529106940068[144] = 0.0;
   out_993620529106940068[145] = 0.0;
   out_993620529106940068[146] = 0.0;
   out_993620529106940068[147] = 0.0;
   out_993620529106940068[148] = 0.0;
   out_993620529106940068[149] = 0.0;
   out_993620529106940068[150] = 0.0;
   out_993620529106940068[151] = 0.0;
   out_993620529106940068[152] = 1.0;
   out_993620529106940068[153] = 0.0;
   out_993620529106940068[154] = 0.0;
   out_993620529106940068[155] = 0.0;
   out_993620529106940068[156] = 0.0;
   out_993620529106940068[157] = 0.0;
   out_993620529106940068[158] = 0.0;
   out_993620529106940068[159] = 0.0;
   out_993620529106940068[160] = 0.0;
   out_993620529106940068[161] = 0.0;
   out_993620529106940068[162] = 0.0;
   out_993620529106940068[163] = 0.0;
   out_993620529106940068[164] = 0.0;
   out_993620529106940068[165] = 0.0;
   out_993620529106940068[166] = 0.0;
   out_993620529106940068[167] = 0.0;
   out_993620529106940068[168] = 0.0;
   out_993620529106940068[169] = 0.0;
   out_993620529106940068[170] = 0.0;
   out_993620529106940068[171] = 1.0;
   out_993620529106940068[172] = 0.0;
   out_993620529106940068[173] = 0.0;
   out_993620529106940068[174] = 0.0;
   out_993620529106940068[175] = 0.0;
   out_993620529106940068[176] = 0.0;
   out_993620529106940068[177] = 0.0;
   out_993620529106940068[178] = 0.0;
   out_993620529106940068[179] = 0.0;
   out_993620529106940068[180] = 0.0;
   out_993620529106940068[181] = 0.0;
   out_993620529106940068[182] = 0.0;
   out_993620529106940068[183] = 0.0;
   out_993620529106940068[184] = 0.0;
   out_993620529106940068[185] = 0.0;
   out_993620529106940068[186] = 0.0;
   out_993620529106940068[187] = 0.0;
   out_993620529106940068[188] = 0.0;
   out_993620529106940068[189] = 0.0;
   out_993620529106940068[190] = 1.0;
   out_993620529106940068[191] = 0.0;
   out_993620529106940068[192] = 0.0;
   out_993620529106940068[193] = 0.0;
   out_993620529106940068[194] = 0.0;
   out_993620529106940068[195] = 0.0;
   out_993620529106940068[196] = 0.0;
   out_993620529106940068[197] = 0.0;
   out_993620529106940068[198] = 0.0;
   out_993620529106940068[199] = 0.0;
   out_993620529106940068[200] = 0.0;
   out_993620529106940068[201] = 0.0;
   out_993620529106940068[202] = 0.0;
   out_993620529106940068[203] = 0.0;
   out_993620529106940068[204] = 0.0;
   out_993620529106940068[205] = 0.0;
   out_993620529106940068[206] = 0.0;
   out_993620529106940068[207] = 0.0;
   out_993620529106940068[208] = 0.0;
   out_993620529106940068[209] = 1.0;
   out_993620529106940068[210] = 0.0;
   out_993620529106940068[211] = 0.0;
   out_993620529106940068[212] = 0.0;
   out_993620529106940068[213] = 0.0;
   out_993620529106940068[214] = 0.0;
   out_993620529106940068[215] = 0.0;
   out_993620529106940068[216] = 0.0;
   out_993620529106940068[217] = 0.0;
   out_993620529106940068[218] = 0.0;
   out_993620529106940068[219] = 0.0;
   out_993620529106940068[220] = 0.0;
   out_993620529106940068[221] = 0.0;
   out_993620529106940068[222] = 0.0;
   out_993620529106940068[223] = 0.0;
   out_993620529106940068[224] = 0.0;
   out_993620529106940068[225] = 0.0;
   out_993620529106940068[226] = 0.0;
   out_993620529106940068[227] = 0.0;
   out_993620529106940068[228] = 1.0;
   out_993620529106940068[229] = 0.0;
   out_993620529106940068[230] = 0.0;
   out_993620529106940068[231] = 0.0;
   out_993620529106940068[232] = 0.0;
   out_993620529106940068[233] = 0.0;
   out_993620529106940068[234] = 0.0;
   out_993620529106940068[235] = 0.0;
   out_993620529106940068[236] = 0.0;
   out_993620529106940068[237] = 0.0;
   out_993620529106940068[238] = 0.0;
   out_993620529106940068[239] = 0.0;
   out_993620529106940068[240] = 0.0;
   out_993620529106940068[241] = 0.0;
   out_993620529106940068[242] = 0.0;
   out_993620529106940068[243] = 0.0;
   out_993620529106940068[244] = 0.0;
   out_993620529106940068[245] = 0.0;
   out_993620529106940068[246] = 0.0;
   out_993620529106940068[247] = 1.0;
   out_993620529106940068[248] = 0.0;
   out_993620529106940068[249] = 0.0;
   out_993620529106940068[250] = 0.0;
   out_993620529106940068[251] = 0.0;
   out_993620529106940068[252] = 0.0;
   out_993620529106940068[253] = 0.0;
   out_993620529106940068[254] = 0.0;
   out_993620529106940068[255] = 0.0;
   out_993620529106940068[256] = 0.0;
   out_993620529106940068[257] = 0.0;
   out_993620529106940068[258] = 0.0;
   out_993620529106940068[259] = 0.0;
   out_993620529106940068[260] = 0.0;
   out_993620529106940068[261] = 0.0;
   out_993620529106940068[262] = 0.0;
   out_993620529106940068[263] = 0.0;
   out_993620529106940068[264] = 0.0;
   out_993620529106940068[265] = 0.0;
   out_993620529106940068[266] = 1.0;
   out_993620529106940068[267] = 0.0;
   out_993620529106940068[268] = 0.0;
   out_993620529106940068[269] = 0.0;
   out_993620529106940068[270] = 0.0;
   out_993620529106940068[271] = 0.0;
   out_993620529106940068[272] = 0.0;
   out_993620529106940068[273] = 0.0;
   out_993620529106940068[274] = 0.0;
   out_993620529106940068[275] = 0.0;
   out_993620529106940068[276] = 0.0;
   out_993620529106940068[277] = 0.0;
   out_993620529106940068[278] = 0.0;
   out_993620529106940068[279] = 0.0;
   out_993620529106940068[280] = 0.0;
   out_993620529106940068[281] = 0.0;
   out_993620529106940068[282] = 0.0;
   out_993620529106940068[283] = 0.0;
   out_993620529106940068[284] = 0.0;
   out_993620529106940068[285] = 1.0;
   out_993620529106940068[286] = 0.0;
   out_993620529106940068[287] = 0.0;
   out_993620529106940068[288] = 0.0;
   out_993620529106940068[289] = 0.0;
   out_993620529106940068[290] = 0.0;
   out_993620529106940068[291] = 0.0;
   out_993620529106940068[292] = 0.0;
   out_993620529106940068[293] = 0.0;
   out_993620529106940068[294] = 0.0;
   out_993620529106940068[295] = 0.0;
   out_993620529106940068[296] = 0.0;
   out_993620529106940068[297] = 0.0;
   out_993620529106940068[298] = 0.0;
   out_993620529106940068[299] = 0.0;
   out_993620529106940068[300] = 0.0;
   out_993620529106940068[301] = 0.0;
   out_993620529106940068[302] = 0.0;
   out_993620529106940068[303] = 0.0;
   out_993620529106940068[304] = 1.0;
   out_993620529106940068[305] = 0.0;
   out_993620529106940068[306] = 0.0;
   out_993620529106940068[307] = 0.0;
   out_993620529106940068[308] = 0.0;
   out_993620529106940068[309] = 0.0;
   out_993620529106940068[310] = 0.0;
   out_993620529106940068[311] = 0.0;
   out_993620529106940068[312] = 0.0;
   out_993620529106940068[313] = 0.0;
   out_993620529106940068[314] = 0.0;
   out_993620529106940068[315] = 0.0;
   out_993620529106940068[316] = 0.0;
   out_993620529106940068[317] = 0.0;
   out_993620529106940068[318] = 0.0;
   out_993620529106940068[319] = 0.0;
   out_993620529106940068[320] = 0.0;
   out_993620529106940068[321] = 0.0;
   out_993620529106940068[322] = 0.0;
   out_993620529106940068[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_5185518558943660842) {
   out_5185518558943660842[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_5185518558943660842[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_5185518558943660842[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_5185518558943660842[3] = dt*state[12] + state[3];
   out_5185518558943660842[4] = dt*state[13] + state[4];
   out_5185518558943660842[5] = dt*state[14] + state[5];
   out_5185518558943660842[6] = state[6];
   out_5185518558943660842[7] = state[7];
   out_5185518558943660842[8] = state[8];
   out_5185518558943660842[9] = state[9];
   out_5185518558943660842[10] = state[10];
   out_5185518558943660842[11] = state[11];
   out_5185518558943660842[12] = state[12];
   out_5185518558943660842[13] = state[13];
   out_5185518558943660842[14] = state[14];
   out_5185518558943660842[15] = state[15];
   out_5185518558943660842[16] = state[16];
   out_5185518558943660842[17] = state[17];
}
void F_fun(double *state, double dt, double *out_5492060233645895477) {
   out_5492060233645895477[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5492060233645895477[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5492060233645895477[2] = 0;
   out_5492060233645895477[3] = 0;
   out_5492060233645895477[4] = 0;
   out_5492060233645895477[5] = 0;
   out_5492060233645895477[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5492060233645895477[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5492060233645895477[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5492060233645895477[9] = 0;
   out_5492060233645895477[10] = 0;
   out_5492060233645895477[11] = 0;
   out_5492060233645895477[12] = 0;
   out_5492060233645895477[13] = 0;
   out_5492060233645895477[14] = 0;
   out_5492060233645895477[15] = 0;
   out_5492060233645895477[16] = 0;
   out_5492060233645895477[17] = 0;
   out_5492060233645895477[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5492060233645895477[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5492060233645895477[20] = 0;
   out_5492060233645895477[21] = 0;
   out_5492060233645895477[22] = 0;
   out_5492060233645895477[23] = 0;
   out_5492060233645895477[24] = 0;
   out_5492060233645895477[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5492060233645895477[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5492060233645895477[27] = 0;
   out_5492060233645895477[28] = 0;
   out_5492060233645895477[29] = 0;
   out_5492060233645895477[30] = 0;
   out_5492060233645895477[31] = 0;
   out_5492060233645895477[32] = 0;
   out_5492060233645895477[33] = 0;
   out_5492060233645895477[34] = 0;
   out_5492060233645895477[35] = 0;
   out_5492060233645895477[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5492060233645895477[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5492060233645895477[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5492060233645895477[39] = 0;
   out_5492060233645895477[40] = 0;
   out_5492060233645895477[41] = 0;
   out_5492060233645895477[42] = 0;
   out_5492060233645895477[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5492060233645895477[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5492060233645895477[45] = 0;
   out_5492060233645895477[46] = 0;
   out_5492060233645895477[47] = 0;
   out_5492060233645895477[48] = 0;
   out_5492060233645895477[49] = 0;
   out_5492060233645895477[50] = 0;
   out_5492060233645895477[51] = 0;
   out_5492060233645895477[52] = 0;
   out_5492060233645895477[53] = 0;
   out_5492060233645895477[54] = 0;
   out_5492060233645895477[55] = 0;
   out_5492060233645895477[56] = 0;
   out_5492060233645895477[57] = 1;
   out_5492060233645895477[58] = 0;
   out_5492060233645895477[59] = 0;
   out_5492060233645895477[60] = 0;
   out_5492060233645895477[61] = 0;
   out_5492060233645895477[62] = 0;
   out_5492060233645895477[63] = 0;
   out_5492060233645895477[64] = 0;
   out_5492060233645895477[65] = 0;
   out_5492060233645895477[66] = dt;
   out_5492060233645895477[67] = 0;
   out_5492060233645895477[68] = 0;
   out_5492060233645895477[69] = 0;
   out_5492060233645895477[70] = 0;
   out_5492060233645895477[71] = 0;
   out_5492060233645895477[72] = 0;
   out_5492060233645895477[73] = 0;
   out_5492060233645895477[74] = 0;
   out_5492060233645895477[75] = 0;
   out_5492060233645895477[76] = 1;
   out_5492060233645895477[77] = 0;
   out_5492060233645895477[78] = 0;
   out_5492060233645895477[79] = 0;
   out_5492060233645895477[80] = 0;
   out_5492060233645895477[81] = 0;
   out_5492060233645895477[82] = 0;
   out_5492060233645895477[83] = 0;
   out_5492060233645895477[84] = 0;
   out_5492060233645895477[85] = dt;
   out_5492060233645895477[86] = 0;
   out_5492060233645895477[87] = 0;
   out_5492060233645895477[88] = 0;
   out_5492060233645895477[89] = 0;
   out_5492060233645895477[90] = 0;
   out_5492060233645895477[91] = 0;
   out_5492060233645895477[92] = 0;
   out_5492060233645895477[93] = 0;
   out_5492060233645895477[94] = 0;
   out_5492060233645895477[95] = 1;
   out_5492060233645895477[96] = 0;
   out_5492060233645895477[97] = 0;
   out_5492060233645895477[98] = 0;
   out_5492060233645895477[99] = 0;
   out_5492060233645895477[100] = 0;
   out_5492060233645895477[101] = 0;
   out_5492060233645895477[102] = 0;
   out_5492060233645895477[103] = 0;
   out_5492060233645895477[104] = dt;
   out_5492060233645895477[105] = 0;
   out_5492060233645895477[106] = 0;
   out_5492060233645895477[107] = 0;
   out_5492060233645895477[108] = 0;
   out_5492060233645895477[109] = 0;
   out_5492060233645895477[110] = 0;
   out_5492060233645895477[111] = 0;
   out_5492060233645895477[112] = 0;
   out_5492060233645895477[113] = 0;
   out_5492060233645895477[114] = 1;
   out_5492060233645895477[115] = 0;
   out_5492060233645895477[116] = 0;
   out_5492060233645895477[117] = 0;
   out_5492060233645895477[118] = 0;
   out_5492060233645895477[119] = 0;
   out_5492060233645895477[120] = 0;
   out_5492060233645895477[121] = 0;
   out_5492060233645895477[122] = 0;
   out_5492060233645895477[123] = 0;
   out_5492060233645895477[124] = 0;
   out_5492060233645895477[125] = 0;
   out_5492060233645895477[126] = 0;
   out_5492060233645895477[127] = 0;
   out_5492060233645895477[128] = 0;
   out_5492060233645895477[129] = 0;
   out_5492060233645895477[130] = 0;
   out_5492060233645895477[131] = 0;
   out_5492060233645895477[132] = 0;
   out_5492060233645895477[133] = 1;
   out_5492060233645895477[134] = 0;
   out_5492060233645895477[135] = 0;
   out_5492060233645895477[136] = 0;
   out_5492060233645895477[137] = 0;
   out_5492060233645895477[138] = 0;
   out_5492060233645895477[139] = 0;
   out_5492060233645895477[140] = 0;
   out_5492060233645895477[141] = 0;
   out_5492060233645895477[142] = 0;
   out_5492060233645895477[143] = 0;
   out_5492060233645895477[144] = 0;
   out_5492060233645895477[145] = 0;
   out_5492060233645895477[146] = 0;
   out_5492060233645895477[147] = 0;
   out_5492060233645895477[148] = 0;
   out_5492060233645895477[149] = 0;
   out_5492060233645895477[150] = 0;
   out_5492060233645895477[151] = 0;
   out_5492060233645895477[152] = 1;
   out_5492060233645895477[153] = 0;
   out_5492060233645895477[154] = 0;
   out_5492060233645895477[155] = 0;
   out_5492060233645895477[156] = 0;
   out_5492060233645895477[157] = 0;
   out_5492060233645895477[158] = 0;
   out_5492060233645895477[159] = 0;
   out_5492060233645895477[160] = 0;
   out_5492060233645895477[161] = 0;
   out_5492060233645895477[162] = 0;
   out_5492060233645895477[163] = 0;
   out_5492060233645895477[164] = 0;
   out_5492060233645895477[165] = 0;
   out_5492060233645895477[166] = 0;
   out_5492060233645895477[167] = 0;
   out_5492060233645895477[168] = 0;
   out_5492060233645895477[169] = 0;
   out_5492060233645895477[170] = 0;
   out_5492060233645895477[171] = 1;
   out_5492060233645895477[172] = 0;
   out_5492060233645895477[173] = 0;
   out_5492060233645895477[174] = 0;
   out_5492060233645895477[175] = 0;
   out_5492060233645895477[176] = 0;
   out_5492060233645895477[177] = 0;
   out_5492060233645895477[178] = 0;
   out_5492060233645895477[179] = 0;
   out_5492060233645895477[180] = 0;
   out_5492060233645895477[181] = 0;
   out_5492060233645895477[182] = 0;
   out_5492060233645895477[183] = 0;
   out_5492060233645895477[184] = 0;
   out_5492060233645895477[185] = 0;
   out_5492060233645895477[186] = 0;
   out_5492060233645895477[187] = 0;
   out_5492060233645895477[188] = 0;
   out_5492060233645895477[189] = 0;
   out_5492060233645895477[190] = 1;
   out_5492060233645895477[191] = 0;
   out_5492060233645895477[192] = 0;
   out_5492060233645895477[193] = 0;
   out_5492060233645895477[194] = 0;
   out_5492060233645895477[195] = 0;
   out_5492060233645895477[196] = 0;
   out_5492060233645895477[197] = 0;
   out_5492060233645895477[198] = 0;
   out_5492060233645895477[199] = 0;
   out_5492060233645895477[200] = 0;
   out_5492060233645895477[201] = 0;
   out_5492060233645895477[202] = 0;
   out_5492060233645895477[203] = 0;
   out_5492060233645895477[204] = 0;
   out_5492060233645895477[205] = 0;
   out_5492060233645895477[206] = 0;
   out_5492060233645895477[207] = 0;
   out_5492060233645895477[208] = 0;
   out_5492060233645895477[209] = 1;
   out_5492060233645895477[210] = 0;
   out_5492060233645895477[211] = 0;
   out_5492060233645895477[212] = 0;
   out_5492060233645895477[213] = 0;
   out_5492060233645895477[214] = 0;
   out_5492060233645895477[215] = 0;
   out_5492060233645895477[216] = 0;
   out_5492060233645895477[217] = 0;
   out_5492060233645895477[218] = 0;
   out_5492060233645895477[219] = 0;
   out_5492060233645895477[220] = 0;
   out_5492060233645895477[221] = 0;
   out_5492060233645895477[222] = 0;
   out_5492060233645895477[223] = 0;
   out_5492060233645895477[224] = 0;
   out_5492060233645895477[225] = 0;
   out_5492060233645895477[226] = 0;
   out_5492060233645895477[227] = 0;
   out_5492060233645895477[228] = 1;
   out_5492060233645895477[229] = 0;
   out_5492060233645895477[230] = 0;
   out_5492060233645895477[231] = 0;
   out_5492060233645895477[232] = 0;
   out_5492060233645895477[233] = 0;
   out_5492060233645895477[234] = 0;
   out_5492060233645895477[235] = 0;
   out_5492060233645895477[236] = 0;
   out_5492060233645895477[237] = 0;
   out_5492060233645895477[238] = 0;
   out_5492060233645895477[239] = 0;
   out_5492060233645895477[240] = 0;
   out_5492060233645895477[241] = 0;
   out_5492060233645895477[242] = 0;
   out_5492060233645895477[243] = 0;
   out_5492060233645895477[244] = 0;
   out_5492060233645895477[245] = 0;
   out_5492060233645895477[246] = 0;
   out_5492060233645895477[247] = 1;
   out_5492060233645895477[248] = 0;
   out_5492060233645895477[249] = 0;
   out_5492060233645895477[250] = 0;
   out_5492060233645895477[251] = 0;
   out_5492060233645895477[252] = 0;
   out_5492060233645895477[253] = 0;
   out_5492060233645895477[254] = 0;
   out_5492060233645895477[255] = 0;
   out_5492060233645895477[256] = 0;
   out_5492060233645895477[257] = 0;
   out_5492060233645895477[258] = 0;
   out_5492060233645895477[259] = 0;
   out_5492060233645895477[260] = 0;
   out_5492060233645895477[261] = 0;
   out_5492060233645895477[262] = 0;
   out_5492060233645895477[263] = 0;
   out_5492060233645895477[264] = 0;
   out_5492060233645895477[265] = 0;
   out_5492060233645895477[266] = 1;
   out_5492060233645895477[267] = 0;
   out_5492060233645895477[268] = 0;
   out_5492060233645895477[269] = 0;
   out_5492060233645895477[270] = 0;
   out_5492060233645895477[271] = 0;
   out_5492060233645895477[272] = 0;
   out_5492060233645895477[273] = 0;
   out_5492060233645895477[274] = 0;
   out_5492060233645895477[275] = 0;
   out_5492060233645895477[276] = 0;
   out_5492060233645895477[277] = 0;
   out_5492060233645895477[278] = 0;
   out_5492060233645895477[279] = 0;
   out_5492060233645895477[280] = 0;
   out_5492060233645895477[281] = 0;
   out_5492060233645895477[282] = 0;
   out_5492060233645895477[283] = 0;
   out_5492060233645895477[284] = 0;
   out_5492060233645895477[285] = 1;
   out_5492060233645895477[286] = 0;
   out_5492060233645895477[287] = 0;
   out_5492060233645895477[288] = 0;
   out_5492060233645895477[289] = 0;
   out_5492060233645895477[290] = 0;
   out_5492060233645895477[291] = 0;
   out_5492060233645895477[292] = 0;
   out_5492060233645895477[293] = 0;
   out_5492060233645895477[294] = 0;
   out_5492060233645895477[295] = 0;
   out_5492060233645895477[296] = 0;
   out_5492060233645895477[297] = 0;
   out_5492060233645895477[298] = 0;
   out_5492060233645895477[299] = 0;
   out_5492060233645895477[300] = 0;
   out_5492060233645895477[301] = 0;
   out_5492060233645895477[302] = 0;
   out_5492060233645895477[303] = 0;
   out_5492060233645895477[304] = 1;
   out_5492060233645895477[305] = 0;
   out_5492060233645895477[306] = 0;
   out_5492060233645895477[307] = 0;
   out_5492060233645895477[308] = 0;
   out_5492060233645895477[309] = 0;
   out_5492060233645895477[310] = 0;
   out_5492060233645895477[311] = 0;
   out_5492060233645895477[312] = 0;
   out_5492060233645895477[313] = 0;
   out_5492060233645895477[314] = 0;
   out_5492060233645895477[315] = 0;
   out_5492060233645895477[316] = 0;
   out_5492060233645895477[317] = 0;
   out_5492060233645895477[318] = 0;
   out_5492060233645895477[319] = 0;
   out_5492060233645895477[320] = 0;
   out_5492060233645895477[321] = 0;
   out_5492060233645895477[322] = 0;
   out_5492060233645895477[323] = 1;
}
void h_4(double *state, double *unused, double *out_949012811639609797) {
   out_949012811639609797[0] = state[6] + state[9];
   out_949012811639609797[1] = state[7] + state[10];
   out_949012811639609797[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_1585038127971131199) {
   out_1585038127971131199[0] = 0;
   out_1585038127971131199[1] = 0;
   out_1585038127971131199[2] = 0;
   out_1585038127971131199[3] = 0;
   out_1585038127971131199[4] = 0;
   out_1585038127971131199[5] = 0;
   out_1585038127971131199[6] = 1;
   out_1585038127971131199[7] = 0;
   out_1585038127971131199[8] = 0;
   out_1585038127971131199[9] = 1;
   out_1585038127971131199[10] = 0;
   out_1585038127971131199[11] = 0;
   out_1585038127971131199[12] = 0;
   out_1585038127971131199[13] = 0;
   out_1585038127971131199[14] = 0;
   out_1585038127971131199[15] = 0;
   out_1585038127971131199[16] = 0;
   out_1585038127971131199[17] = 0;
   out_1585038127971131199[18] = 0;
   out_1585038127971131199[19] = 0;
   out_1585038127971131199[20] = 0;
   out_1585038127971131199[21] = 0;
   out_1585038127971131199[22] = 0;
   out_1585038127971131199[23] = 0;
   out_1585038127971131199[24] = 0;
   out_1585038127971131199[25] = 1;
   out_1585038127971131199[26] = 0;
   out_1585038127971131199[27] = 0;
   out_1585038127971131199[28] = 1;
   out_1585038127971131199[29] = 0;
   out_1585038127971131199[30] = 0;
   out_1585038127971131199[31] = 0;
   out_1585038127971131199[32] = 0;
   out_1585038127971131199[33] = 0;
   out_1585038127971131199[34] = 0;
   out_1585038127971131199[35] = 0;
   out_1585038127971131199[36] = 0;
   out_1585038127971131199[37] = 0;
   out_1585038127971131199[38] = 0;
   out_1585038127971131199[39] = 0;
   out_1585038127971131199[40] = 0;
   out_1585038127971131199[41] = 0;
   out_1585038127971131199[42] = 0;
   out_1585038127971131199[43] = 0;
   out_1585038127971131199[44] = 1;
   out_1585038127971131199[45] = 0;
   out_1585038127971131199[46] = 0;
   out_1585038127971131199[47] = 1;
   out_1585038127971131199[48] = 0;
   out_1585038127971131199[49] = 0;
   out_1585038127971131199[50] = 0;
   out_1585038127971131199[51] = 0;
   out_1585038127971131199[52] = 0;
   out_1585038127971131199[53] = 0;
}
void h_10(double *state, double *unused, double *out_6288523274796391040) {
   out_6288523274796391040[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_6288523274796391040[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_6288523274796391040[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_8654892065470711374) {
   out_8654892065470711374[0] = 0;
   out_8654892065470711374[1] = 9.8100000000000005*cos(state[1]);
   out_8654892065470711374[2] = 0;
   out_8654892065470711374[3] = 0;
   out_8654892065470711374[4] = -state[8];
   out_8654892065470711374[5] = state[7];
   out_8654892065470711374[6] = 0;
   out_8654892065470711374[7] = state[5];
   out_8654892065470711374[8] = -state[4];
   out_8654892065470711374[9] = 0;
   out_8654892065470711374[10] = 0;
   out_8654892065470711374[11] = 0;
   out_8654892065470711374[12] = 1;
   out_8654892065470711374[13] = 0;
   out_8654892065470711374[14] = 0;
   out_8654892065470711374[15] = 1;
   out_8654892065470711374[16] = 0;
   out_8654892065470711374[17] = 0;
   out_8654892065470711374[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_8654892065470711374[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_8654892065470711374[20] = 0;
   out_8654892065470711374[21] = state[8];
   out_8654892065470711374[22] = 0;
   out_8654892065470711374[23] = -state[6];
   out_8654892065470711374[24] = -state[5];
   out_8654892065470711374[25] = 0;
   out_8654892065470711374[26] = state[3];
   out_8654892065470711374[27] = 0;
   out_8654892065470711374[28] = 0;
   out_8654892065470711374[29] = 0;
   out_8654892065470711374[30] = 0;
   out_8654892065470711374[31] = 1;
   out_8654892065470711374[32] = 0;
   out_8654892065470711374[33] = 0;
   out_8654892065470711374[34] = 1;
   out_8654892065470711374[35] = 0;
   out_8654892065470711374[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_8654892065470711374[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_8654892065470711374[38] = 0;
   out_8654892065470711374[39] = -state[7];
   out_8654892065470711374[40] = state[6];
   out_8654892065470711374[41] = 0;
   out_8654892065470711374[42] = state[4];
   out_8654892065470711374[43] = -state[3];
   out_8654892065470711374[44] = 0;
   out_8654892065470711374[45] = 0;
   out_8654892065470711374[46] = 0;
   out_8654892065470711374[47] = 0;
   out_8654892065470711374[48] = 0;
   out_8654892065470711374[49] = 0;
   out_8654892065470711374[50] = 1;
   out_8654892065470711374[51] = 0;
   out_8654892065470711374[52] = 0;
   out_8654892065470711374[53] = 1;
}
void h_13(double *state, double *unused, double *out_1190730512483433058) {
   out_1190730512483433058[0] = state[3];
   out_1190730512483433058[1] = state[4];
   out_1190730512483433058[2] = state[5];
}
void H_13(double *state, double *unused, double *out_4797311953303464000) {
   out_4797311953303464000[0] = 0;
   out_4797311953303464000[1] = 0;
   out_4797311953303464000[2] = 0;
   out_4797311953303464000[3] = 1;
   out_4797311953303464000[4] = 0;
   out_4797311953303464000[5] = 0;
   out_4797311953303464000[6] = 0;
   out_4797311953303464000[7] = 0;
   out_4797311953303464000[8] = 0;
   out_4797311953303464000[9] = 0;
   out_4797311953303464000[10] = 0;
   out_4797311953303464000[11] = 0;
   out_4797311953303464000[12] = 0;
   out_4797311953303464000[13] = 0;
   out_4797311953303464000[14] = 0;
   out_4797311953303464000[15] = 0;
   out_4797311953303464000[16] = 0;
   out_4797311953303464000[17] = 0;
   out_4797311953303464000[18] = 0;
   out_4797311953303464000[19] = 0;
   out_4797311953303464000[20] = 0;
   out_4797311953303464000[21] = 0;
   out_4797311953303464000[22] = 1;
   out_4797311953303464000[23] = 0;
   out_4797311953303464000[24] = 0;
   out_4797311953303464000[25] = 0;
   out_4797311953303464000[26] = 0;
   out_4797311953303464000[27] = 0;
   out_4797311953303464000[28] = 0;
   out_4797311953303464000[29] = 0;
   out_4797311953303464000[30] = 0;
   out_4797311953303464000[31] = 0;
   out_4797311953303464000[32] = 0;
   out_4797311953303464000[33] = 0;
   out_4797311953303464000[34] = 0;
   out_4797311953303464000[35] = 0;
   out_4797311953303464000[36] = 0;
   out_4797311953303464000[37] = 0;
   out_4797311953303464000[38] = 0;
   out_4797311953303464000[39] = 0;
   out_4797311953303464000[40] = 0;
   out_4797311953303464000[41] = 1;
   out_4797311953303464000[42] = 0;
   out_4797311953303464000[43] = 0;
   out_4797311953303464000[44] = 0;
   out_4797311953303464000[45] = 0;
   out_4797311953303464000[46] = 0;
   out_4797311953303464000[47] = 0;
   out_4797311953303464000[48] = 0;
   out_4797311953303464000[49] = 0;
   out_4797311953303464000[50] = 0;
   out_4797311953303464000[51] = 0;
   out_4797311953303464000[52] = 0;
   out_4797311953303464000[53] = 0;
}
void h_14(double *state, double *unused, double *out_1433372873947325020) {
   out_1433372873947325020[0] = state[6];
   out_1433372873947325020[1] = state[7];
   out_1433372873947325020[2] = state[8];
}
void H_14(double *state, double *unused, double *out_5548278984310615728) {
   out_5548278984310615728[0] = 0;
   out_5548278984310615728[1] = 0;
   out_5548278984310615728[2] = 0;
   out_5548278984310615728[3] = 0;
   out_5548278984310615728[4] = 0;
   out_5548278984310615728[5] = 0;
   out_5548278984310615728[6] = 1;
   out_5548278984310615728[7] = 0;
   out_5548278984310615728[8] = 0;
   out_5548278984310615728[9] = 0;
   out_5548278984310615728[10] = 0;
   out_5548278984310615728[11] = 0;
   out_5548278984310615728[12] = 0;
   out_5548278984310615728[13] = 0;
   out_5548278984310615728[14] = 0;
   out_5548278984310615728[15] = 0;
   out_5548278984310615728[16] = 0;
   out_5548278984310615728[17] = 0;
   out_5548278984310615728[18] = 0;
   out_5548278984310615728[19] = 0;
   out_5548278984310615728[20] = 0;
   out_5548278984310615728[21] = 0;
   out_5548278984310615728[22] = 0;
   out_5548278984310615728[23] = 0;
   out_5548278984310615728[24] = 0;
   out_5548278984310615728[25] = 1;
   out_5548278984310615728[26] = 0;
   out_5548278984310615728[27] = 0;
   out_5548278984310615728[28] = 0;
   out_5548278984310615728[29] = 0;
   out_5548278984310615728[30] = 0;
   out_5548278984310615728[31] = 0;
   out_5548278984310615728[32] = 0;
   out_5548278984310615728[33] = 0;
   out_5548278984310615728[34] = 0;
   out_5548278984310615728[35] = 0;
   out_5548278984310615728[36] = 0;
   out_5548278984310615728[37] = 0;
   out_5548278984310615728[38] = 0;
   out_5548278984310615728[39] = 0;
   out_5548278984310615728[40] = 0;
   out_5548278984310615728[41] = 0;
   out_5548278984310615728[42] = 0;
   out_5548278984310615728[43] = 0;
   out_5548278984310615728[44] = 1;
   out_5548278984310615728[45] = 0;
   out_5548278984310615728[46] = 0;
   out_5548278984310615728[47] = 0;
   out_5548278984310615728[48] = 0;
   out_5548278984310615728[49] = 0;
   out_5548278984310615728[50] = 0;
   out_5548278984310615728[51] = 0;
   out_5548278984310615728[52] = 0;
   out_5548278984310615728[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_7043914925795053912) {
  err_fun(nom_x, delta_x, out_7043914925795053912);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_421991847160312520) {
  inv_err_fun(nom_x, true_x, out_421991847160312520);
}
void pose_H_mod_fun(double *state, double *out_993620529106940068) {
  H_mod_fun(state, out_993620529106940068);
}
void pose_f_fun(double *state, double dt, double *out_5185518558943660842) {
  f_fun(state,  dt, out_5185518558943660842);
}
void pose_F_fun(double *state, double dt, double *out_5492060233645895477) {
  F_fun(state,  dt, out_5492060233645895477);
}
void pose_h_4(double *state, double *unused, double *out_949012811639609797) {
  h_4(state, unused, out_949012811639609797);
}
void pose_H_4(double *state, double *unused, double *out_1585038127971131199) {
  H_4(state, unused, out_1585038127971131199);
}
void pose_h_10(double *state, double *unused, double *out_6288523274796391040) {
  h_10(state, unused, out_6288523274796391040);
}
void pose_H_10(double *state, double *unused, double *out_8654892065470711374) {
  H_10(state, unused, out_8654892065470711374);
}
void pose_h_13(double *state, double *unused, double *out_1190730512483433058) {
  h_13(state, unused, out_1190730512483433058);
}
void pose_H_13(double *state, double *unused, double *out_4797311953303464000) {
  H_13(state, unused, out_4797311953303464000);
}
void pose_h_14(double *state, double *unused, double *out_1433372873947325020) {
  h_14(state, unused, out_1433372873947325020);
}
void pose_H_14(double *state, double *unused, double *out_5548278984310615728) {
  H_14(state, unused, out_5548278984310615728);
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
