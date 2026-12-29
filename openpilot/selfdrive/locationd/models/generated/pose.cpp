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
void err_fun(double *nom_x, double *delta_x, double *out_956338883623171542) {
   out_956338883623171542[0] = delta_x[0] + nom_x[0];
   out_956338883623171542[1] = delta_x[1] + nom_x[1];
   out_956338883623171542[2] = delta_x[2] + nom_x[2];
   out_956338883623171542[3] = delta_x[3] + nom_x[3];
   out_956338883623171542[4] = delta_x[4] + nom_x[4];
   out_956338883623171542[5] = delta_x[5] + nom_x[5];
   out_956338883623171542[6] = delta_x[6] + nom_x[6];
   out_956338883623171542[7] = delta_x[7] + nom_x[7];
   out_956338883623171542[8] = delta_x[8] + nom_x[8];
   out_956338883623171542[9] = delta_x[9] + nom_x[9];
   out_956338883623171542[10] = delta_x[10] + nom_x[10];
   out_956338883623171542[11] = delta_x[11] + nom_x[11];
   out_956338883623171542[12] = delta_x[12] + nom_x[12];
   out_956338883623171542[13] = delta_x[13] + nom_x[13];
   out_956338883623171542[14] = delta_x[14] + nom_x[14];
   out_956338883623171542[15] = delta_x[15] + nom_x[15];
   out_956338883623171542[16] = delta_x[16] + nom_x[16];
   out_956338883623171542[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5695863910298871921) {
   out_5695863910298871921[0] = -nom_x[0] + true_x[0];
   out_5695863910298871921[1] = -nom_x[1] + true_x[1];
   out_5695863910298871921[2] = -nom_x[2] + true_x[2];
   out_5695863910298871921[3] = -nom_x[3] + true_x[3];
   out_5695863910298871921[4] = -nom_x[4] + true_x[4];
   out_5695863910298871921[5] = -nom_x[5] + true_x[5];
   out_5695863910298871921[6] = -nom_x[6] + true_x[6];
   out_5695863910298871921[7] = -nom_x[7] + true_x[7];
   out_5695863910298871921[8] = -nom_x[8] + true_x[8];
   out_5695863910298871921[9] = -nom_x[9] + true_x[9];
   out_5695863910298871921[10] = -nom_x[10] + true_x[10];
   out_5695863910298871921[11] = -nom_x[11] + true_x[11];
   out_5695863910298871921[12] = -nom_x[12] + true_x[12];
   out_5695863910298871921[13] = -nom_x[13] + true_x[13];
   out_5695863910298871921[14] = -nom_x[14] + true_x[14];
   out_5695863910298871921[15] = -nom_x[15] + true_x[15];
   out_5695863910298871921[16] = -nom_x[16] + true_x[16];
   out_5695863910298871921[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_3458255515657359562) {
   out_3458255515657359562[0] = 1.0;
   out_3458255515657359562[1] = 0.0;
   out_3458255515657359562[2] = 0.0;
   out_3458255515657359562[3] = 0.0;
   out_3458255515657359562[4] = 0.0;
   out_3458255515657359562[5] = 0.0;
   out_3458255515657359562[6] = 0.0;
   out_3458255515657359562[7] = 0.0;
   out_3458255515657359562[8] = 0.0;
   out_3458255515657359562[9] = 0.0;
   out_3458255515657359562[10] = 0.0;
   out_3458255515657359562[11] = 0.0;
   out_3458255515657359562[12] = 0.0;
   out_3458255515657359562[13] = 0.0;
   out_3458255515657359562[14] = 0.0;
   out_3458255515657359562[15] = 0.0;
   out_3458255515657359562[16] = 0.0;
   out_3458255515657359562[17] = 0.0;
   out_3458255515657359562[18] = 0.0;
   out_3458255515657359562[19] = 1.0;
   out_3458255515657359562[20] = 0.0;
   out_3458255515657359562[21] = 0.0;
   out_3458255515657359562[22] = 0.0;
   out_3458255515657359562[23] = 0.0;
   out_3458255515657359562[24] = 0.0;
   out_3458255515657359562[25] = 0.0;
   out_3458255515657359562[26] = 0.0;
   out_3458255515657359562[27] = 0.0;
   out_3458255515657359562[28] = 0.0;
   out_3458255515657359562[29] = 0.0;
   out_3458255515657359562[30] = 0.0;
   out_3458255515657359562[31] = 0.0;
   out_3458255515657359562[32] = 0.0;
   out_3458255515657359562[33] = 0.0;
   out_3458255515657359562[34] = 0.0;
   out_3458255515657359562[35] = 0.0;
   out_3458255515657359562[36] = 0.0;
   out_3458255515657359562[37] = 0.0;
   out_3458255515657359562[38] = 1.0;
   out_3458255515657359562[39] = 0.0;
   out_3458255515657359562[40] = 0.0;
   out_3458255515657359562[41] = 0.0;
   out_3458255515657359562[42] = 0.0;
   out_3458255515657359562[43] = 0.0;
   out_3458255515657359562[44] = 0.0;
   out_3458255515657359562[45] = 0.0;
   out_3458255515657359562[46] = 0.0;
   out_3458255515657359562[47] = 0.0;
   out_3458255515657359562[48] = 0.0;
   out_3458255515657359562[49] = 0.0;
   out_3458255515657359562[50] = 0.0;
   out_3458255515657359562[51] = 0.0;
   out_3458255515657359562[52] = 0.0;
   out_3458255515657359562[53] = 0.0;
   out_3458255515657359562[54] = 0.0;
   out_3458255515657359562[55] = 0.0;
   out_3458255515657359562[56] = 0.0;
   out_3458255515657359562[57] = 1.0;
   out_3458255515657359562[58] = 0.0;
   out_3458255515657359562[59] = 0.0;
   out_3458255515657359562[60] = 0.0;
   out_3458255515657359562[61] = 0.0;
   out_3458255515657359562[62] = 0.0;
   out_3458255515657359562[63] = 0.0;
   out_3458255515657359562[64] = 0.0;
   out_3458255515657359562[65] = 0.0;
   out_3458255515657359562[66] = 0.0;
   out_3458255515657359562[67] = 0.0;
   out_3458255515657359562[68] = 0.0;
   out_3458255515657359562[69] = 0.0;
   out_3458255515657359562[70] = 0.0;
   out_3458255515657359562[71] = 0.0;
   out_3458255515657359562[72] = 0.0;
   out_3458255515657359562[73] = 0.0;
   out_3458255515657359562[74] = 0.0;
   out_3458255515657359562[75] = 0.0;
   out_3458255515657359562[76] = 1.0;
   out_3458255515657359562[77] = 0.0;
   out_3458255515657359562[78] = 0.0;
   out_3458255515657359562[79] = 0.0;
   out_3458255515657359562[80] = 0.0;
   out_3458255515657359562[81] = 0.0;
   out_3458255515657359562[82] = 0.0;
   out_3458255515657359562[83] = 0.0;
   out_3458255515657359562[84] = 0.0;
   out_3458255515657359562[85] = 0.0;
   out_3458255515657359562[86] = 0.0;
   out_3458255515657359562[87] = 0.0;
   out_3458255515657359562[88] = 0.0;
   out_3458255515657359562[89] = 0.0;
   out_3458255515657359562[90] = 0.0;
   out_3458255515657359562[91] = 0.0;
   out_3458255515657359562[92] = 0.0;
   out_3458255515657359562[93] = 0.0;
   out_3458255515657359562[94] = 0.0;
   out_3458255515657359562[95] = 1.0;
   out_3458255515657359562[96] = 0.0;
   out_3458255515657359562[97] = 0.0;
   out_3458255515657359562[98] = 0.0;
   out_3458255515657359562[99] = 0.0;
   out_3458255515657359562[100] = 0.0;
   out_3458255515657359562[101] = 0.0;
   out_3458255515657359562[102] = 0.0;
   out_3458255515657359562[103] = 0.0;
   out_3458255515657359562[104] = 0.0;
   out_3458255515657359562[105] = 0.0;
   out_3458255515657359562[106] = 0.0;
   out_3458255515657359562[107] = 0.0;
   out_3458255515657359562[108] = 0.0;
   out_3458255515657359562[109] = 0.0;
   out_3458255515657359562[110] = 0.0;
   out_3458255515657359562[111] = 0.0;
   out_3458255515657359562[112] = 0.0;
   out_3458255515657359562[113] = 0.0;
   out_3458255515657359562[114] = 1.0;
   out_3458255515657359562[115] = 0.0;
   out_3458255515657359562[116] = 0.0;
   out_3458255515657359562[117] = 0.0;
   out_3458255515657359562[118] = 0.0;
   out_3458255515657359562[119] = 0.0;
   out_3458255515657359562[120] = 0.0;
   out_3458255515657359562[121] = 0.0;
   out_3458255515657359562[122] = 0.0;
   out_3458255515657359562[123] = 0.0;
   out_3458255515657359562[124] = 0.0;
   out_3458255515657359562[125] = 0.0;
   out_3458255515657359562[126] = 0.0;
   out_3458255515657359562[127] = 0.0;
   out_3458255515657359562[128] = 0.0;
   out_3458255515657359562[129] = 0.0;
   out_3458255515657359562[130] = 0.0;
   out_3458255515657359562[131] = 0.0;
   out_3458255515657359562[132] = 0.0;
   out_3458255515657359562[133] = 1.0;
   out_3458255515657359562[134] = 0.0;
   out_3458255515657359562[135] = 0.0;
   out_3458255515657359562[136] = 0.0;
   out_3458255515657359562[137] = 0.0;
   out_3458255515657359562[138] = 0.0;
   out_3458255515657359562[139] = 0.0;
   out_3458255515657359562[140] = 0.0;
   out_3458255515657359562[141] = 0.0;
   out_3458255515657359562[142] = 0.0;
   out_3458255515657359562[143] = 0.0;
   out_3458255515657359562[144] = 0.0;
   out_3458255515657359562[145] = 0.0;
   out_3458255515657359562[146] = 0.0;
   out_3458255515657359562[147] = 0.0;
   out_3458255515657359562[148] = 0.0;
   out_3458255515657359562[149] = 0.0;
   out_3458255515657359562[150] = 0.0;
   out_3458255515657359562[151] = 0.0;
   out_3458255515657359562[152] = 1.0;
   out_3458255515657359562[153] = 0.0;
   out_3458255515657359562[154] = 0.0;
   out_3458255515657359562[155] = 0.0;
   out_3458255515657359562[156] = 0.0;
   out_3458255515657359562[157] = 0.0;
   out_3458255515657359562[158] = 0.0;
   out_3458255515657359562[159] = 0.0;
   out_3458255515657359562[160] = 0.0;
   out_3458255515657359562[161] = 0.0;
   out_3458255515657359562[162] = 0.0;
   out_3458255515657359562[163] = 0.0;
   out_3458255515657359562[164] = 0.0;
   out_3458255515657359562[165] = 0.0;
   out_3458255515657359562[166] = 0.0;
   out_3458255515657359562[167] = 0.0;
   out_3458255515657359562[168] = 0.0;
   out_3458255515657359562[169] = 0.0;
   out_3458255515657359562[170] = 0.0;
   out_3458255515657359562[171] = 1.0;
   out_3458255515657359562[172] = 0.0;
   out_3458255515657359562[173] = 0.0;
   out_3458255515657359562[174] = 0.0;
   out_3458255515657359562[175] = 0.0;
   out_3458255515657359562[176] = 0.0;
   out_3458255515657359562[177] = 0.0;
   out_3458255515657359562[178] = 0.0;
   out_3458255515657359562[179] = 0.0;
   out_3458255515657359562[180] = 0.0;
   out_3458255515657359562[181] = 0.0;
   out_3458255515657359562[182] = 0.0;
   out_3458255515657359562[183] = 0.0;
   out_3458255515657359562[184] = 0.0;
   out_3458255515657359562[185] = 0.0;
   out_3458255515657359562[186] = 0.0;
   out_3458255515657359562[187] = 0.0;
   out_3458255515657359562[188] = 0.0;
   out_3458255515657359562[189] = 0.0;
   out_3458255515657359562[190] = 1.0;
   out_3458255515657359562[191] = 0.0;
   out_3458255515657359562[192] = 0.0;
   out_3458255515657359562[193] = 0.0;
   out_3458255515657359562[194] = 0.0;
   out_3458255515657359562[195] = 0.0;
   out_3458255515657359562[196] = 0.0;
   out_3458255515657359562[197] = 0.0;
   out_3458255515657359562[198] = 0.0;
   out_3458255515657359562[199] = 0.0;
   out_3458255515657359562[200] = 0.0;
   out_3458255515657359562[201] = 0.0;
   out_3458255515657359562[202] = 0.0;
   out_3458255515657359562[203] = 0.0;
   out_3458255515657359562[204] = 0.0;
   out_3458255515657359562[205] = 0.0;
   out_3458255515657359562[206] = 0.0;
   out_3458255515657359562[207] = 0.0;
   out_3458255515657359562[208] = 0.0;
   out_3458255515657359562[209] = 1.0;
   out_3458255515657359562[210] = 0.0;
   out_3458255515657359562[211] = 0.0;
   out_3458255515657359562[212] = 0.0;
   out_3458255515657359562[213] = 0.0;
   out_3458255515657359562[214] = 0.0;
   out_3458255515657359562[215] = 0.0;
   out_3458255515657359562[216] = 0.0;
   out_3458255515657359562[217] = 0.0;
   out_3458255515657359562[218] = 0.0;
   out_3458255515657359562[219] = 0.0;
   out_3458255515657359562[220] = 0.0;
   out_3458255515657359562[221] = 0.0;
   out_3458255515657359562[222] = 0.0;
   out_3458255515657359562[223] = 0.0;
   out_3458255515657359562[224] = 0.0;
   out_3458255515657359562[225] = 0.0;
   out_3458255515657359562[226] = 0.0;
   out_3458255515657359562[227] = 0.0;
   out_3458255515657359562[228] = 1.0;
   out_3458255515657359562[229] = 0.0;
   out_3458255515657359562[230] = 0.0;
   out_3458255515657359562[231] = 0.0;
   out_3458255515657359562[232] = 0.0;
   out_3458255515657359562[233] = 0.0;
   out_3458255515657359562[234] = 0.0;
   out_3458255515657359562[235] = 0.0;
   out_3458255515657359562[236] = 0.0;
   out_3458255515657359562[237] = 0.0;
   out_3458255515657359562[238] = 0.0;
   out_3458255515657359562[239] = 0.0;
   out_3458255515657359562[240] = 0.0;
   out_3458255515657359562[241] = 0.0;
   out_3458255515657359562[242] = 0.0;
   out_3458255515657359562[243] = 0.0;
   out_3458255515657359562[244] = 0.0;
   out_3458255515657359562[245] = 0.0;
   out_3458255515657359562[246] = 0.0;
   out_3458255515657359562[247] = 1.0;
   out_3458255515657359562[248] = 0.0;
   out_3458255515657359562[249] = 0.0;
   out_3458255515657359562[250] = 0.0;
   out_3458255515657359562[251] = 0.0;
   out_3458255515657359562[252] = 0.0;
   out_3458255515657359562[253] = 0.0;
   out_3458255515657359562[254] = 0.0;
   out_3458255515657359562[255] = 0.0;
   out_3458255515657359562[256] = 0.0;
   out_3458255515657359562[257] = 0.0;
   out_3458255515657359562[258] = 0.0;
   out_3458255515657359562[259] = 0.0;
   out_3458255515657359562[260] = 0.0;
   out_3458255515657359562[261] = 0.0;
   out_3458255515657359562[262] = 0.0;
   out_3458255515657359562[263] = 0.0;
   out_3458255515657359562[264] = 0.0;
   out_3458255515657359562[265] = 0.0;
   out_3458255515657359562[266] = 1.0;
   out_3458255515657359562[267] = 0.0;
   out_3458255515657359562[268] = 0.0;
   out_3458255515657359562[269] = 0.0;
   out_3458255515657359562[270] = 0.0;
   out_3458255515657359562[271] = 0.0;
   out_3458255515657359562[272] = 0.0;
   out_3458255515657359562[273] = 0.0;
   out_3458255515657359562[274] = 0.0;
   out_3458255515657359562[275] = 0.0;
   out_3458255515657359562[276] = 0.0;
   out_3458255515657359562[277] = 0.0;
   out_3458255515657359562[278] = 0.0;
   out_3458255515657359562[279] = 0.0;
   out_3458255515657359562[280] = 0.0;
   out_3458255515657359562[281] = 0.0;
   out_3458255515657359562[282] = 0.0;
   out_3458255515657359562[283] = 0.0;
   out_3458255515657359562[284] = 0.0;
   out_3458255515657359562[285] = 1.0;
   out_3458255515657359562[286] = 0.0;
   out_3458255515657359562[287] = 0.0;
   out_3458255515657359562[288] = 0.0;
   out_3458255515657359562[289] = 0.0;
   out_3458255515657359562[290] = 0.0;
   out_3458255515657359562[291] = 0.0;
   out_3458255515657359562[292] = 0.0;
   out_3458255515657359562[293] = 0.0;
   out_3458255515657359562[294] = 0.0;
   out_3458255515657359562[295] = 0.0;
   out_3458255515657359562[296] = 0.0;
   out_3458255515657359562[297] = 0.0;
   out_3458255515657359562[298] = 0.0;
   out_3458255515657359562[299] = 0.0;
   out_3458255515657359562[300] = 0.0;
   out_3458255515657359562[301] = 0.0;
   out_3458255515657359562[302] = 0.0;
   out_3458255515657359562[303] = 0.0;
   out_3458255515657359562[304] = 1.0;
   out_3458255515657359562[305] = 0.0;
   out_3458255515657359562[306] = 0.0;
   out_3458255515657359562[307] = 0.0;
   out_3458255515657359562[308] = 0.0;
   out_3458255515657359562[309] = 0.0;
   out_3458255515657359562[310] = 0.0;
   out_3458255515657359562[311] = 0.0;
   out_3458255515657359562[312] = 0.0;
   out_3458255515657359562[313] = 0.0;
   out_3458255515657359562[314] = 0.0;
   out_3458255515657359562[315] = 0.0;
   out_3458255515657359562[316] = 0.0;
   out_3458255515657359562[317] = 0.0;
   out_3458255515657359562[318] = 0.0;
   out_3458255515657359562[319] = 0.0;
   out_3458255515657359562[320] = 0.0;
   out_3458255515657359562[321] = 0.0;
   out_3458255515657359562[322] = 0.0;
   out_3458255515657359562[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_6718200832713248413) {
   out_6718200832713248413[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_6718200832713248413[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_6718200832713248413[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_6718200832713248413[3] = dt*state[12] + state[3];
   out_6718200832713248413[4] = dt*state[13] + state[4];
   out_6718200832713248413[5] = dt*state[14] + state[5];
   out_6718200832713248413[6] = state[6];
   out_6718200832713248413[7] = state[7];
   out_6718200832713248413[8] = state[8];
   out_6718200832713248413[9] = state[9];
   out_6718200832713248413[10] = state[10];
   out_6718200832713248413[11] = state[11];
   out_6718200832713248413[12] = state[12];
   out_6718200832713248413[13] = state[13];
   out_6718200832713248413[14] = state[14];
   out_6718200832713248413[15] = state[15];
   out_6718200832713248413[16] = state[16];
   out_6718200832713248413[17] = state[17];
}
void F_fun(double *state, double dt, double *out_4171085251818102090) {
   out_4171085251818102090[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4171085251818102090[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4171085251818102090[2] = 0;
   out_4171085251818102090[3] = 0;
   out_4171085251818102090[4] = 0;
   out_4171085251818102090[5] = 0;
   out_4171085251818102090[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4171085251818102090[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4171085251818102090[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4171085251818102090[9] = 0;
   out_4171085251818102090[10] = 0;
   out_4171085251818102090[11] = 0;
   out_4171085251818102090[12] = 0;
   out_4171085251818102090[13] = 0;
   out_4171085251818102090[14] = 0;
   out_4171085251818102090[15] = 0;
   out_4171085251818102090[16] = 0;
   out_4171085251818102090[17] = 0;
   out_4171085251818102090[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4171085251818102090[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4171085251818102090[20] = 0;
   out_4171085251818102090[21] = 0;
   out_4171085251818102090[22] = 0;
   out_4171085251818102090[23] = 0;
   out_4171085251818102090[24] = 0;
   out_4171085251818102090[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4171085251818102090[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4171085251818102090[27] = 0;
   out_4171085251818102090[28] = 0;
   out_4171085251818102090[29] = 0;
   out_4171085251818102090[30] = 0;
   out_4171085251818102090[31] = 0;
   out_4171085251818102090[32] = 0;
   out_4171085251818102090[33] = 0;
   out_4171085251818102090[34] = 0;
   out_4171085251818102090[35] = 0;
   out_4171085251818102090[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4171085251818102090[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4171085251818102090[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4171085251818102090[39] = 0;
   out_4171085251818102090[40] = 0;
   out_4171085251818102090[41] = 0;
   out_4171085251818102090[42] = 0;
   out_4171085251818102090[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4171085251818102090[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4171085251818102090[45] = 0;
   out_4171085251818102090[46] = 0;
   out_4171085251818102090[47] = 0;
   out_4171085251818102090[48] = 0;
   out_4171085251818102090[49] = 0;
   out_4171085251818102090[50] = 0;
   out_4171085251818102090[51] = 0;
   out_4171085251818102090[52] = 0;
   out_4171085251818102090[53] = 0;
   out_4171085251818102090[54] = 0;
   out_4171085251818102090[55] = 0;
   out_4171085251818102090[56] = 0;
   out_4171085251818102090[57] = 1;
   out_4171085251818102090[58] = 0;
   out_4171085251818102090[59] = 0;
   out_4171085251818102090[60] = 0;
   out_4171085251818102090[61] = 0;
   out_4171085251818102090[62] = 0;
   out_4171085251818102090[63] = 0;
   out_4171085251818102090[64] = 0;
   out_4171085251818102090[65] = 0;
   out_4171085251818102090[66] = dt;
   out_4171085251818102090[67] = 0;
   out_4171085251818102090[68] = 0;
   out_4171085251818102090[69] = 0;
   out_4171085251818102090[70] = 0;
   out_4171085251818102090[71] = 0;
   out_4171085251818102090[72] = 0;
   out_4171085251818102090[73] = 0;
   out_4171085251818102090[74] = 0;
   out_4171085251818102090[75] = 0;
   out_4171085251818102090[76] = 1;
   out_4171085251818102090[77] = 0;
   out_4171085251818102090[78] = 0;
   out_4171085251818102090[79] = 0;
   out_4171085251818102090[80] = 0;
   out_4171085251818102090[81] = 0;
   out_4171085251818102090[82] = 0;
   out_4171085251818102090[83] = 0;
   out_4171085251818102090[84] = 0;
   out_4171085251818102090[85] = dt;
   out_4171085251818102090[86] = 0;
   out_4171085251818102090[87] = 0;
   out_4171085251818102090[88] = 0;
   out_4171085251818102090[89] = 0;
   out_4171085251818102090[90] = 0;
   out_4171085251818102090[91] = 0;
   out_4171085251818102090[92] = 0;
   out_4171085251818102090[93] = 0;
   out_4171085251818102090[94] = 0;
   out_4171085251818102090[95] = 1;
   out_4171085251818102090[96] = 0;
   out_4171085251818102090[97] = 0;
   out_4171085251818102090[98] = 0;
   out_4171085251818102090[99] = 0;
   out_4171085251818102090[100] = 0;
   out_4171085251818102090[101] = 0;
   out_4171085251818102090[102] = 0;
   out_4171085251818102090[103] = 0;
   out_4171085251818102090[104] = dt;
   out_4171085251818102090[105] = 0;
   out_4171085251818102090[106] = 0;
   out_4171085251818102090[107] = 0;
   out_4171085251818102090[108] = 0;
   out_4171085251818102090[109] = 0;
   out_4171085251818102090[110] = 0;
   out_4171085251818102090[111] = 0;
   out_4171085251818102090[112] = 0;
   out_4171085251818102090[113] = 0;
   out_4171085251818102090[114] = 1;
   out_4171085251818102090[115] = 0;
   out_4171085251818102090[116] = 0;
   out_4171085251818102090[117] = 0;
   out_4171085251818102090[118] = 0;
   out_4171085251818102090[119] = 0;
   out_4171085251818102090[120] = 0;
   out_4171085251818102090[121] = 0;
   out_4171085251818102090[122] = 0;
   out_4171085251818102090[123] = 0;
   out_4171085251818102090[124] = 0;
   out_4171085251818102090[125] = 0;
   out_4171085251818102090[126] = 0;
   out_4171085251818102090[127] = 0;
   out_4171085251818102090[128] = 0;
   out_4171085251818102090[129] = 0;
   out_4171085251818102090[130] = 0;
   out_4171085251818102090[131] = 0;
   out_4171085251818102090[132] = 0;
   out_4171085251818102090[133] = 1;
   out_4171085251818102090[134] = 0;
   out_4171085251818102090[135] = 0;
   out_4171085251818102090[136] = 0;
   out_4171085251818102090[137] = 0;
   out_4171085251818102090[138] = 0;
   out_4171085251818102090[139] = 0;
   out_4171085251818102090[140] = 0;
   out_4171085251818102090[141] = 0;
   out_4171085251818102090[142] = 0;
   out_4171085251818102090[143] = 0;
   out_4171085251818102090[144] = 0;
   out_4171085251818102090[145] = 0;
   out_4171085251818102090[146] = 0;
   out_4171085251818102090[147] = 0;
   out_4171085251818102090[148] = 0;
   out_4171085251818102090[149] = 0;
   out_4171085251818102090[150] = 0;
   out_4171085251818102090[151] = 0;
   out_4171085251818102090[152] = 1;
   out_4171085251818102090[153] = 0;
   out_4171085251818102090[154] = 0;
   out_4171085251818102090[155] = 0;
   out_4171085251818102090[156] = 0;
   out_4171085251818102090[157] = 0;
   out_4171085251818102090[158] = 0;
   out_4171085251818102090[159] = 0;
   out_4171085251818102090[160] = 0;
   out_4171085251818102090[161] = 0;
   out_4171085251818102090[162] = 0;
   out_4171085251818102090[163] = 0;
   out_4171085251818102090[164] = 0;
   out_4171085251818102090[165] = 0;
   out_4171085251818102090[166] = 0;
   out_4171085251818102090[167] = 0;
   out_4171085251818102090[168] = 0;
   out_4171085251818102090[169] = 0;
   out_4171085251818102090[170] = 0;
   out_4171085251818102090[171] = 1;
   out_4171085251818102090[172] = 0;
   out_4171085251818102090[173] = 0;
   out_4171085251818102090[174] = 0;
   out_4171085251818102090[175] = 0;
   out_4171085251818102090[176] = 0;
   out_4171085251818102090[177] = 0;
   out_4171085251818102090[178] = 0;
   out_4171085251818102090[179] = 0;
   out_4171085251818102090[180] = 0;
   out_4171085251818102090[181] = 0;
   out_4171085251818102090[182] = 0;
   out_4171085251818102090[183] = 0;
   out_4171085251818102090[184] = 0;
   out_4171085251818102090[185] = 0;
   out_4171085251818102090[186] = 0;
   out_4171085251818102090[187] = 0;
   out_4171085251818102090[188] = 0;
   out_4171085251818102090[189] = 0;
   out_4171085251818102090[190] = 1;
   out_4171085251818102090[191] = 0;
   out_4171085251818102090[192] = 0;
   out_4171085251818102090[193] = 0;
   out_4171085251818102090[194] = 0;
   out_4171085251818102090[195] = 0;
   out_4171085251818102090[196] = 0;
   out_4171085251818102090[197] = 0;
   out_4171085251818102090[198] = 0;
   out_4171085251818102090[199] = 0;
   out_4171085251818102090[200] = 0;
   out_4171085251818102090[201] = 0;
   out_4171085251818102090[202] = 0;
   out_4171085251818102090[203] = 0;
   out_4171085251818102090[204] = 0;
   out_4171085251818102090[205] = 0;
   out_4171085251818102090[206] = 0;
   out_4171085251818102090[207] = 0;
   out_4171085251818102090[208] = 0;
   out_4171085251818102090[209] = 1;
   out_4171085251818102090[210] = 0;
   out_4171085251818102090[211] = 0;
   out_4171085251818102090[212] = 0;
   out_4171085251818102090[213] = 0;
   out_4171085251818102090[214] = 0;
   out_4171085251818102090[215] = 0;
   out_4171085251818102090[216] = 0;
   out_4171085251818102090[217] = 0;
   out_4171085251818102090[218] = 0;
   out_4171085251818102090[219] = 0;
   out_4171085251818102090[220] = 0;
   out_4171085251818102090[221] = 0;
   out_4171085251818102090[222] = 0;
   out_4171085251818102090[223] = 0;
   out_4171085251818102090[224] = 0;
   out_4171085251818102090[225] = 0;
   out_4171085251818102090[226] = 0;
   out_4171085251818102090[227] = 0;
   out_4171085251818102090[228] = 1;
   out_4171085251818102090[229] = 0;
   out_4171085251818102090[230] = 0;
   out_4171085251818102090[231] = 0;
   out_4171085251818102090[232] = 0;
   out_4171085251818102090[233] = 0;
   out_4171085251818102090[234] = 0;
   out_4171085251818102090[235] = 0;
   out_4171085251818102090[236] = 0;
   out_4171085251818102090[237] = 0;
   out_4171085251818102090[238] = 0;
   out_4171085251818102090[239] = 0;
   out_4171085251818102090[240] = 0;
   out_4171085251818102090[241] = 0;
   out_4171085251818102090[242] = 0;
   out_4171085251818102090[243] = 0;
   out_4171085251818102090[244] = 0;
   out_4171085251818102090[245] = 0;
   out_4171085251818102090[246] = 0;
   out_4171085251818102090[247] = 1;
   out_4171085251818102090[248] = 0;
   out_4171085251818102090[249] = 0;
   out_4171085251818102090[250] = 0;
   out_4171085251818102090[251] = 0;
   out_4171085251818102090[252] = 0;
   out_4171085251818102090[253] = 0;
   out_4171085251818102090[254] = 0;
   out_4171085251818102090[255] = 0;
   out_4171085251818102090[256] = 0;
   out_4171085251818102090[257] = 0;
   out_4171085251818102090[258] = 0;
   out_4171085251818102090[259] = 0;
   out_4171085251818102090[260] = 0;
   out_4171085251818102090[261] = 0;
   out_4171085251818102090[262] = 0;
   out_4171085251818102090[263] = 0;
   out_4171085251818102090[264] = 0;
   out_4171085251818102090[265] = 0;
   out_4171085251818102090[266] = 1;
   out_4171085251818102090[267] = 0;
   out_4171085251818102090[268] = 0;
   out_4171085251818102090[269] = 0;
   out_4171085251818102090[270] = 0;
   out_4171085251818102090[271] = 0;
   out_4171085251818102090[272] = 0;
   out_4171085251818102090[273] = 0;
   out_4171085251818102090[274] = 0;
   out_4171085251818102090[275] = 0;
   out_4171085251818102090[276] = 0;
   out_4171085251818102090[277] = 0;
   out_4171085251818102090[278] = 0;
   out_4171085251818102090[279] = 0;
   out_4171085251818102090[280] = 0;
   out_4171085251818102090[281] = 0;
   out_4171085251818102090[282] = 0;
   out_4171085251818102090[283] = 0;
   out_4171085251818102090[284] = 0;
   out_4171085251818102090[285] = 1;
   out_4171085251818102090[286] = 0;
   out_4171085251818102090[287] = 0;
   out_4171085251818102090[288] = 0;
   out_4171085251818102090[289] = 0;
   out_4171085251818102090[290] = 0;
   out_4171085251818102090[291] = 0;
   out_4171085251818102090[292] = 0;
   out_4171085251818102090[293] = 0;
   out_4171085251818102090[294] = 0;
   out_4171085251818102090[295] = 0;
   out_4171085251818102090[296] = 0;
   out_4171085251818102090[297] = 0;
   out_4171085251818102090[298] = 0;
   out_4171085251818102090[299] = 0;
   out_4171085251818102090[300] = 0;
   out_4171085251818102090[301] = 0;
   out_4171085251818102090[302] = 0;
   out_4171085251818102090[303] = 0;
   out_4171085251818102090[304] = 1;
   out_4171085251818102090[305] = 0;
   out_4171085251818102090[306] = 0;
   out_4171085251818102090[307] = 0;
   out_4171085251818102090[308] = 0;
   out_4171085251818102090[309] = 0;
   out_4171085251818102090[310] = 0;
   out_4171085251818102090[311] = 0;
   out_4171085251818102090[312] = 0;
   out_4171085251818102090[313] = 0;
   out_4171085251818102090[314] = 0;
   out_4171085251818102090[315] = 0;
   out_4171085251818102090[316] = 0;
   out_4171085251818102090[317] = 0;
   out_4171085251818102090[318] = 0;
   out_4171085251818102090[319] = 0;
   out_4171085251818102090[320] = 0;
   out_4171085251818102090[321] = 0;
   out_4171085251818102090[322] = 0;
   out_4171085251818102090[323] = 1;
}
void h_4(double *state, double *unused, double *out_2230213775387620936) {
   out_2230213775387620936[0] = state[6] + state[9];
   out_2230213775387620936[1] = state[7] + state[10];
   out_2230213775387620936[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_4513768065994915287) {
   out_4513768065994915287[0] = 0;
   out_4513768065994915287[1] = 0;
   out_4513768065994915287[2] = 0;
   out_4513768065994915287[3] = 0;
   out_4513768065994915287[4] = 0;
   out_4513768065994915287[5] = 0;
   out_4513768065994915287[6] = 1;
   out_4513768065994915287[7] = 0;
   out_4513768065994915287[8] = 0;
   out_4513768065994915287[9] = 1;
   out_4513768065994915287[10] = 0;
   out_4513768065994915287[11] = 0;
   out_4513768065994915287[12] = 0;
   out_4513768065994915287[13] = 0;
   out_4513768065994915287[14] = 0;
   out_4513768065994915287[15] = 0;
   out_4513768065994915287[16] = 0;
   out_4513768065994915287[17] = 0;
   out_4513768065994915287[18] = 0;
   out_4513768065994915287[19] = 0;
   out_4513768065994915287[20] = 0;
   out_4513768065994915287[21] = 0;
   out_4513768065994915287[22] = 0;
   out_4513768065994915287[23] = 0;
   out_4513768065994915287[24] = 0;
   out_4513768065994915287[25] = 1;
   out_4513768065994915287[26] = 0;
   out_4513768065994915287[27] = 0;
   out_4513768065994915287[28] = 1;
   out_4513768065994915287[29] = 0;
   out_4513768065994915287[30] = 0;
   out_4513768065994915287[31] = 0;
   out_4513768065994915287[32] = 0;
   out_4513768065994915287[33] = 0;
   out_4513768065994915287[34] = 0;
   out_4513768065994915287[35] = 0;
   out_4513768065994915287[36] = 0;
   out_4513768065994915287[37] = 0;
   out_4513768065994915287[38] = 0;
   out_4513768065994915287[39] = 0;
   out_4513768065994915287[40] = 0;
   out_4513768065994915287[41] = 0;
   out_4513768065994915287[42] = 0;
   out_4513768065994915287[43] = 0;
   out_4513768065994915287[44] = 1;
   out_4513768065994915287[45] = 0;
   out_4513768065994915287[46] = 0;
   out_4513768065994915287[47] = 1;
   out_4513768065994915287[48] = 0;
   out_4513768065994915287[49] = 0;
   out_4513768065994915287[50] = 0;
   out_4513768065994915287[51] = 0;
   out_4513768065994915287[52] = 0;
   out_4513768065994915287[53] = 0;
}
void h_10(double *state, double *unused, double *out_267891315579336803) {
   out_267891315579336803[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_267891315579336803[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_267891315579336803[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_1987999401280674496) {
   out_1987999401280674496[0] = 0;
   out_1987999401280674496[1] = 9.8100000000000005*cos(state[1]);
   out_1987999401280674496[2] = 0;
   out_1987999401280674496[3] = 0;
   out_1987999401280674496[4] = -state[8];
   out_1987999401280674496[5] = state[7];
   out_1987999401280674496[6] = 0;
   out_1987999401280674496[7] = state[5];
   out_1987999401280674496[8] = -state[4];
   out_1987999401280674496[9] = 0;
   out_1987999401280674496[10] = 0;
   out_1987999401280674496[11] = 0;
   out_1987999401280674496[12] = 1;
   out_1987999401280674496[13] = 0;
   out_1987999401280674496[14] = 0;
   out_1987999401280674496[15] = 1;
   out_1987999401280674496[16] = 0;
   out_1987999401280674496[17] = 0;
   out_1987999401280674496[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_1987999401280674496[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_1987999401280674496[20] = 0;
   out_1987999401280674496[21] = state[8];
   out_1987999401280674496[22] = 0;
   out_1987999401280674496[23] = -state[6];
   out_1987999401280674496[24] = -state[5];
   out_1987999401280674496[25] = 0;
   out_1987999401280674496[26] = state[3];
   out_1987999401280674496[27] = 0;
   out_1987999401280674496[28] = 0;
   out_1987999401280674496[29] = 0;
   out_1987999401280674496[30] = 0;
   out_1987999401280674496[31] = 1;
   out_1987999401280674496[32] = 0;
   out_1987999401280674496[33] = 0;
   out_1987999401280674496[34] = 1;
   out_1987999401280674496[35] = 0;
   out_1987999401280674496[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_1987999401280674496[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_1987999401280674496[38] = 0;
   out_1987999401280674496[39] = -state[7];
   out_1987999401280674496[40] = state[6];
   out_1987999401280674496[41] = 0;
   out_1987999401280674496[42] = state[4];
   out_1987999401280674496[43] = -state[3];
   out_1987999401280674496[44] = 0;
   out_1987999401280674496[45] = 0;
   out_1987999401280674496[46] = 0;
   out_1987999401280674496[47] = 0;
   out_1987999401280674496[48] = 0;
   out_1987999401280674496[49] = 0;
   out_1987999401280674496[50] = 1;
   out_1987999401280674496[51] = 0;
   out_1987999401280674496[52] = 0;
   out_1987999401280674496[53] = 1;
}
void h_13(double *state, double *unused, double *out_4387184384396035649) {
   out_4387184384396035649[0] = state[3];
   out_4387184384396035649[1] = state[4];
   out_4387184384396035649[2] = state[5];
}
void H_13(double *state, double *unused, double *out_3096863142321785642) {
   out_3096863142321785642[0] = 0;
   out_3096863142321785642[1] = 0;
   out_3096863142321785642[2] = 0;
   out_3096863142321785642[3] = 1;
   out_3096863142321785642[4] = 0;
   out_3096863142321785642[5] = 0;
   out_3096863142321785642[6] = 0;
   out_3096863142321785642[7] = 0;
   out_3096863142321785642[8] = 0;
   out_3096863142321785642[9] = 0;
   out_3096863142321785642[10] = 0;
   out_3096863142321785642[11] = 0;
   out_3096863142321785642[12] = 0;
   out_3096863142321785642[13] = 0;
   out_3096863142321785642[14] = 0;
   out_3096863142321785642[15] = 0;
   out_3096863142321785642[16] = 0;
   out_3096863142321785642[17] = 0;
   out_3096863142321785642[18] = 0;
   out_3096863142321785642[19] = 0;
   out_3096863142321785642[20] = 0;
   out_3096863142321785642[21] = 0;
   out_3096863142321785642[22] = 1;
   out_3096863142321785642[23] = 0;
   out_3096863142321785642[24] = 0;
   out_3096863142321785642[25] = 0;
   out_3096863142321785642[26] = 0;
   out_3096863142321785642[27] = 0;
   out_3096863142321785642[28] = 0;
   out_3096863142321785642[29] = 0;
   out_3096863142321785642[30] = 0;
   out_3096863142321785642[31] = 0;
   out_3096863142321785642[32] = 0;
   out_3096863142321785642[33] = 0;
   out_3096863142321785642[34] = 0;
   out_3096863142321785642[35] = 0;
   out_3096863142321785642[36] = 0;
   out_3096863142321785642[37] = 0;
   out_3096863142321785642[38] = 0;
   out_3096863142321785642[39] = 0;
   out_3096863142321785642[40] = 0;
   out_3096863142321785642[41] = 1;
   out_3096863142321785642[42] = 0;
   out_3096863142321785642[43] = 0;
   out_3096863142321785642[44] = 0;
   out_3096863142321785642[45] = 0;
   out_3096863142321785642[46] = 0;
   out_3096863142321785642[47] = 0;
   out_3096863142321785642[48] = 0;
   out_3096863142321785642[49] = 0;
   out_3096863142321785642[50] = 0;
   out_3096863142321785642[51] = 0;
   out_3096863142321785642[52] = 0;
   out_3096863142321785642[53] = 0;
}
void h_14(double *state, double *unused, double *out_1943727717146918045) {
   out_1943727717146918045[0] = state[6];
   out_1943727717146918045[1] = state[7];
   out_1943727717146918045[2] = state[8];
}
void H_14(double *state, double *unused, double *out_7596556498290287583) {
   out_7596556498290287583[0] = 0;
   out_7596556498290287583[1] = 0;
   out_7596556498290287583[2] = 0;
   out_7596556498290287583[3] = 0;
   out_7596556498290287583[4] = 0;
   out_7596556498290287583[5] = 0;
   out_7596556498290287583[6] = 1;
   out_7596556498290287583[7] = 0;
   out_7596556498290287583[8] = 0;
   out_7596556498290287583[9] = 0;
   out_7596556498290287583[10] = 0;
   out_7596556498290287583[11] = 0;
   out_7596556498290287583[12] = 0;
   out_7596556498290287583[13] = 0;
   out_7596556498290287583[14] = 0;
   out_7596556498290287583[15] = 0;
   out_7596556498290287583[16] = 0;
   out_7596556498290287583[17] = 0;
   out_7596556498290287583[18] = 0;
   out_7596556498290287583[19] = 0;
   out_7596556498290287583[20] = 0;
   out_7596556498290287583[21] = 0;
   out_7596556498290287583[22] = 0;
   out_7596556498290287583[23] = 0;
   out_7596556498290287583[24] = 0;
   out_7596556498290287583[25] = 1;
   out_7596556498290287583[26] = 0;
   out_7596556498290287583[27] = 0;
   out_7596556498290287583[28] = 0;
   out_7596556498290287583[29] = 0;
   out_7596556498290287583[30] = 0;
   out_7596556498290287583[31] = 0;
   out_7596556498290287583[32] = 0;
   out_7596556498290287583[33] = 0;
   out_7596556498290287583[34] = 0;
   out_7596556498290287583[35] = 0;
   out_7596556498290287583[36] = 0;
   out_7596556498290287583[37] = 0;
   out_7596556498290287583[38] = 0;
   out_7596556498290287583[39] = 0;
   out_7596556498290287583[40] = 0;
   out_7596556498290287583[41] = 0;
   out_7596556498290287583[42] = 0;
   out_7596556498290287583[43] = 0;
   out_7596556498290287583[44] = 1;
   out_7596556498290287583[45] = 0;
   out_7596556498290287583[46] = 0;
   out_7596556498290287583[47] = 0;
   out_7596556498290287583[48] = 0;
   out_7596556498290287583[49] = 0;
   out_7596556498290287583[50] = 0;
   out_7596556498290287583[51] = 0;
   out_7596556498290287583[52] = 0;
   out_7596556498290287583[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_956338883623171542) {
  err_fun(nom_x, delta_x, out_956338883623171542);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5695863910298871921) {
  inv_err_fun(nom_x, true_x, out_5695863910298871921);
}
void pose_H_mod_fun(double *state, double *out_3458255515657359562) {
  H_mod_fun(state, out_3458255515657359562);
}
void pose_f_fun(double *state, double dt, double *out_6718200832713248413) {
  f_fun(state,  dt, out_6718200832713248413);
}
void pose_F_fun(double *state, double dt, double *out_4171085251818102090) {
  F_fun(state,  dt, out_4171085251818102090);
}
void pose_h_4(double *state, double *unused, double *out_2230213775387620936) {
  h_4(state, unused, out_2230213775387620936);
}
void pose_H_4(double *state, double *unused, double *out_4513768065994915287) {
  H_4(state, unused, out_4513768065994915287);
}
void pose_h_10(double *state, double *unused, double *out_267891315579336803) {
  h_10(state, unused, out_267891315579336803);
}
void pose_H_10(double *state, double *unused, double *out_1987999401280674496) {
  H_10(state, unused, out_1987999401280674496);
}
void pose_h_13(double *state, double *unused, double *out_4387184384396035649) {
  h_13(state, unused, out_4387184384396035649);
}
void pose_H_13(double *state, double *unused, double *out_3096863142321785642) {
  H_13(state, unused, out_3096863142321785642);
}
void pose_h_14(double *state, double *unused, double *out_1943727717146918045) {
  h_14(state, unused, out_1943727717146918045);
}
void pose_H_14(double *state, double *unused, double *out_7596556498290287583) {
  H_14(state, unused, out_7596556498290287583);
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
