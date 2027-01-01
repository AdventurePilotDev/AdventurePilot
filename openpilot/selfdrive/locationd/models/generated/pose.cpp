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
void err_fun(double *nom_x, double *delta_x, double *out_3450530107541929007) {
   out_3450530107541929007[0] = delta_x[0] + nom_x[0];
   out_3450530107541929007[1] = delta_x[1] + nom_x[1];
   out_3450530107541929007[2] = delta_x[2] + nom_x[2];
   out_3450530107541929007[3] = delta_x[3] + nom_x[3];
   out_3450530107541929007[4] = delta_x[4] + nom_x[4];
   out_3450530107541929007[5] = delta_x[5] + nom_x[5];
   out_3450530107541929007[6] = delta_x[6] + nom_x[6];
   out_3450530107541929007[7] = delta_x[7] + nom_x[7];
   out_3450530107541929007[8] = delta_x[8] + nom_x[8];
   out_3450530107541929007[9] = delta_x[9] + nom_x[9];
   out_3450530107541929007[10] = delta_x[10] + nom_x[10];
   out_3450530107541929007[11] = delta_x[11] + nom_x[11];
   out_3450530107541929007[12] = delta_x[12] + nom_x[12];
   out_3450530107541929007[13] = delta_x[13] + nom_x[13];
   out_3450530107541929007[14] = delta_x[14] + nom_x[14];
   out_3450530107541929007[15] = delta_x[15] + nom_x[15];
   out_3450530107541929007[16] = delta_x[16] + nom_x[16];
   out_3450530107541929007[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7907420861793020427) {
   out_7907420861793020427[0] = -nom_x[0] + true_x[0];
   out_7907420861793020427[1] = -nom_x[1] + true_x[1];
   out_7907420861793020427[2] = -nom_x[2] + true_x[2];
   out_7907420861793020427[3] = -nom_x[3] + true_x[3];
   out_7907420861793020427[4] = -nom_x[4] + true_x[4];
   out_7907420861793020427[5] = -nom_x[5] + true_x[5];
   out_7907420861793020427[6] = -nom_x[6] + true_x[6];
   out_7907420861793020427[7] = -nom_x[7] + true_x[7];
   out_7907420861793020427[8] = -nom_x[8] + true_x[8];
   out_7907420861793020427[9] = -nom_x[9] + true_x[9];
   out_7907420861793020427[10] = -nom_x[10] + true_x[10];
   out_7907420861793020427[11] = -nom_x[11] + true_x[11];
   out_7907420861793020427[12] = -nom_x[12] + true_x[12];
   out_7907420861793020427[13] = -nom_x[13] + true_x[13];
   out_7907420861793020427[14] = -nom_x[14] + true_x[14];
   out_7907420861793020427[15] = -nom_x[15] + true_x[15];
   out_7907420861793020427[16] = -nom_x[16] + true_x[16];
   out_7907420861793020427[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_1085745171077018156) {
   out_1085745171077018156[0] = 1.0;
   out_1085745171077018156[1] = 0.0;
   out_1085745171077018156[2] = 0.0;
   out_1085745171077018156[3] = 0.0;
   out_1085745171077018156[4] = 0.0;
   out_1085745171077018156[5] = 0.0;
   out_1085745171077018156[6] = 0.0;
   out_1085745171077018156[7] = 0.0;
   out_1085745171077018156[8] = 0.0;
   out_1085745171077018156[9] = 0.0;
   out_1085745171077018156[10] = 0.0;
   out_1085745171077018156[11] = 0.0;
   out_1085745171077018156[12] = 0.0;
   out_1085745171077018156[13] = 0.0;
   out_1085745171077018156[14] = 0.0;
   out_1085745171077018156[15] = 0.0;
   out_1085745171077018156[16] = 0.0;
   out_1085745171077018156[17] = 0.0;
   out_1085745171077018156[18] = 0.0;
   out_1085745171077018156[19] = 1.0;
   out_1085745171077018156[20] = 0.0;
   out_1085745171077018156[21] = 0.0;
   out_1085745171077018156[22] = 0.0;
   out_1085745171077018156[23] = 0.0;
   out_1085745171077018156[24] = 0.0;
   out_1085745171077018156[25] = 0.0;
   out_1085745171077018156[26] = 0.0;
   out_1085745171077018156[27] = 0.0;
   out_1085745171077018156[28] = 0.0;
   out_1085745171077018156[29] = 0.0;
   out_1085745171077018156[30] = 0.0;
   out_1085745171077018156[31] = 0.0;
   out_1085745171077018156[32] = 0.0;
   out_1085745171077018156[33] = 0.0;
   out_1085745171077018156[34] = 0.0;
   out_1085745171077018156[35] = 0.0;
   out_1085745171077018156[36] = 0.0;
   out_1085745171077018156[37] = 0.0;
   out_1085745171077018156[38] = 1.0;
   out_1085745171077018156[39] = 0.0;
   out_1085745171077018156[40] = 0.0;
   out_1085745171077018156[41] = 0.0;
   out_1085745171077018156[42] = 0.0;
   out_1085745171077018156[43] = 0.0;
   out_1085745171077018156[44] = 0.0;
   out_1085745171077018156[45] = 0.0;
   out_1085745171077018156[46] = 0.0;
   out_1085745171077018156[47] = 0.0;
   out_1085745171077018156[48] = 0.0;
   out_1085745171077018156[49] = 0.0;
   out_1085745171077018156[50] = 0.0;
   out_1085745171077018156[51] = 0.0;
   out_1085745171077018156[52] = 0.0;
   out_1085745171077018156[53] = 0.0;
   out_1085745171077018156[54] = 0.0;
   out_1085745171077018156[55] = 0.0;
   out_1085745171077018156[56] = 0.0;
   out_1085745171077018156[57] = 1.0;
   out_1085745171077018156[58] = 0.0;
   out_1085745171077018156[59] = 0.0;
   out_1085745171077018156[60] = 0.0;
   out_1085745171077018156[61] = 0.0;
   out_1085745171077018156[62] = 0.0;
   out_1085745171077018156[63] = 0.0;
   out_1085745171077018156[64] = 0.0;
   out_1085745171077018156[65] = 0.0;
   out_1085745171077018156[66] = 0.0;
   out_1085745171077018156[67] = 0.0;
   out_1085745171077018156[68] = 0.0;
   out_1085745171077018156[69] = 0.0;
   out_1085745171077018156[70] = 0.0;
   out_1085745171077018156[71] = 0.0;
   out_1085745171077018156[72] = 0.0;
   out_1085745171077018156[73] = 0.0;
   out_1085745171077018156[74] = 0.0;
   out_1085745171077018156[75] = 0.0;
   out_1085745171077018156[76] = 1.0;
   out_1085745171077018156[77] = 0.0;
   out_1085745171077018156[78] = 0.0;
   out_1085745171077018156[79] = 0.0;
   out_1085745171077018156[80] = 0.0;
   out_1085745171077018156[81] = 0.0;
   out_1085745171077018156[82] = 0.0;
   out_1085745171077018156[83] = 0.0;
   out_1085745171077018156[84] = 0.0;
   out_1085745171077018156[85] = 0.0;
   out_1085745171077018156[86] = 0.0;
   out_1085745171077018156[87] = 0.0;
   out_1085745171077018156[88] = 0.0;
   out_1085745171077018156[89] = 0.0;
   out_1085745171077018156[90] = 0.0;
   out_1085745171077018156[91] = 0.0;
   out_1085745171077018156[92] = 0.0;
   out_1085745171077018156[93] = 0.0;
   out_1085745171077018156[94] = 0.0;
   out_1085745171077018156[95] = 1.0;
   out_1085745171077018156[96] = 0.0;
   out_1085745171077018156[97] = 0.0;
   out_1085745171077018156[98] = 0.0;
   out_1085745171077018156[99] = 0.0;
   out_1085745171077018156[100] = 0.0;
   out_1085745171077018156[101] = 0.0;
   out_1085745171077018156[102] = 0.0;
   out_1085745171077018156[103] = 0.0;
   out_1085745171077018156[104] = 0.0;
   out_1085745171077018156[105] = 0.0;
   out_1085745171077018156[106] = 0.0;
   out_1085745171077018156[107] = 0.0;
   out_1085745171077018156[108] = 0.0;
   out_1085745171077018156[109] = 0.0;
   out_1085745171077018156[110] = 0.0;
   out_1085745171077018156[111] = 0.0;
   out_1085745171077018156[112] = 0.0;
   out_1085745171077018156[113] = 0.0;
   out_1085745171077018156[114] = 1.0;
   out_1085745171077018156[115] = 0.0;
   out_1085745171077018156[116] = 0.0;
   out_1085745171077018156[117] = 0.0;
   out_1085745171077018156[118] = 0.0;
   out_1085745171077018156[119] = 0.0;
   out_1085745171077018156[120] = 0.0;
   out_1085745171077018156[121] = 0.0;
   out_1085745171077018156[122] = 0.0;
   out_1085745171077018156[123] = 0.0;
   out_1085745171077018156[124] = 0.0;
   out_1085745171077018156[125] = 0.0;
   out_1085745171077018156[126] = 0.0;
   out_1085745171077018156[127] = 0.0;
   out_1085745171077018156[128] = 0.0;
   out_1085745171077018156[129] = 0.0;
   out_1085745171077018156[130] = 0.0;
   out_1085745171077018156[131] = 0.0;
   out_1085745171077018156[132] = 0.0;
   out_1085745171077018156[133] = 1.0;
   out_1085745171077018156[134] = 0.0;
   out_1085745171077018156[135] = 0.0;
   out_1085745171077018156[136] = 0.0;
   out_1085745171077018156[137] = 0.0;
   out_1085745171077018156[138] = 0.0;
   out_1085745171077018156[139] = 0.0;
   out_1085745171077018156[140] = 0.0;
   out_1085745171077018156[141] = 0.0;
   out_1085745171077018156[142] = 0.0;
   out_1085745171077018156[143] = 0.0;
   out_1085745171077018156[144] = 0.0;
   out_1085745171077018156[145] = 0.0;
   out_1085745171077018156[146] = 0.0;
   out_1085745171077018156[147] = 0.0;
   out_1085745171077018156[148] = 0.0;
   out_1085745171077018156[149] = 0.0;
   out_1085745171077018156[150] = 0.0;
   out_1085745171077018156[151] = 0.0;
   out_1085745171077018156[152] = 1.0;
   out_1085745171077018156[153] = 0.0;
   out_1085745171077018156[154] = 0.0;
   out_1085745171077018156[155] = 0.0;
   out_1085745171077018156[156] = 0.0;
   out_1085745171077018156[157] = 0.0;
   out_1085745171077018156[158] = 0.0;
   out_1085745171077018156[159] = 0.0;
   out_1085745171077018156[160] = 0.0;
   out_1085745171077018156[161] = 0.0;
   out_1085745171077018156[162] = 0.0;
   out_1085745171077018156[163] = 0.0;
   out_1085745171077018156[164] = 0.0;
   out_1085745171077018156[165] = 0.0;
   out_1085745171077018156[166] = 0.0;
   out_1085745171077018156[167] = 0.0;
   out_1085745171077018156[168] = 0.0;
   out_1085745171077018156[169] = 0.0;
   out_1085745171077018156[170] = 0.0;
   out_1085745171077018156[171] = 1.0;
   out_1085745171077018156[172] = 0.0;
   out_1085745171077018156[173] = 0.0;
   out_1085745171077018156[174] = 0.0;
   out_1085745171077018156[175] = 0.0;
   out_1085745171077018156[176] = 0.0;
   out_1085745171077018156[177] = 0.0;
   out_1085745171077018156[178] = 0.0;
   out_1085745171077018156[179] = 0.0;
   out_1085745171077018156[180] = 0.0;
   out_1085745171077018156[181] = 0.0;
   out_1085745171077018156[182] = 0.0;
   out_1085745171077018156[183] = 0.0;
   out_1085745171077018156[184] = 0.0;
   out_1085745171077018156[185] = 0.0;
   out_1085745171077018156[186] = 0.0;
   out_1085745171077018156[187] = 0.0;
   out_1085745171077018156[188] = 0.0;
   out_1085745171077018156[189] = 0.0;
   out_1085745171077018156[190] = 1.0;
   out_1085745171077018156[191] = 0.0;
   out_1085745171077018156[192] = 0.0;
   out_1085745171077018156[193] = 0.0;
   out_1085745171077018156[194] = 0.0;
   out_1085745171077018156[195] = 0.0;
   out_1085745171077018156[196] = 0.0;
   out_1085745171077018156[197] = 0.0;
   out_1085745171077018156[198] = 0.0;
   out_1085745171077018156[199] = 0.0;
   out_1085745171077018156[200] = 0.0;
   out_1085745171077018156[201] = 0.0;
   out_1085745171077018156[202] = 0.0;
   out_1085745171077018156[203] = 0.0;
   out_1085745171077018156[204] = 0.0;
   out_1085745171077018156[205] = 0.0;
   out_1085745171077018156[206] = 0.0;
   out_1085745171077018156[207] = 0.0;
   out_1085745171077018156[208] = 0.0;
   out_1085745171077018156[209] = 1.0;
   out_1085745171077018156[210] = 0.0;
   out_1085745171077018156[211] = 0.0;
   out_1085745171077018156[212] = 0.0;
   out_1085745171077018156[213] = 0.0;
   out_1085745171077018156[214] = 0.0;
   out_1085745171077018156[215] = 0.0;
   out_1085745171077018156[216] = 0.0;
   out_1085745171077018156[217] = 0.0;
   out_1085745171077018156[218] = 0.0;
   out_1085745171077018156[219] = 0.0;
   out_1085745171077018156[220] = 0.0;
   out_1085745171077018156[221] = 0.0;
   out_1085745171077018156[222] = 0.0;
   out_1085745171077018156[223] = 0.0;
   out_1085745171077018156[224] = 0.0;
   out_1085745171077018156[225] = 0.0;
   out_1085745171077018156[226] = 0.0;
   out_1085745171077018156[227] = 0.0;
   out_1085745171077018156[228] = 1.0;
   out_1085745171077018156[229] = 0.0;
   out_1085745171077018156[230] = 0.0;
   out_1085745171077018156[231] = 0.0;
   out_1085745171077018156[232] = 0.0;
   out_1085745171077018156[233] = 0.0;
   out_1085745171077018156[234] = 0.0;
   out_1085745171077018156[235] = 0.0;
   out_1085745171077018156[236] = 0.0;
   out_1085745171077018156[237] = 0.0;
   out_1085745171077018156[238] = 0.0;
   out_1085745171077018156[239] = 0.0;
   out_1085745171077018156[240] = 0.0;
   out_1085745171077018156[241] = 0.0;
   out_1085745171077018156[242] = 0.0;
   out_1085745171077018156[243] = 0.0;
   out_1085745171077018156[244] = 0.0;
   out_1085745171077018156[245] = 0.0;
   out_1085745171077018156[246] = 0.0;
   out_1085745171077018156[247] = 1.0;
   out_1085745171077018156[248] = 0.0;
   out_1085745171077018156[249] = 0.0;
   out_1085745171077018156[250] = 0.0;
   out_1085745171077018156[251] = 0.0;
   out_1085745171077018156[252] = 0.0;
   out_1085745171077018156[253] = 0.0;
   out_1085745171077018156[254] = 0.0;
   out_1085745171077018156[255] = 0.0;
   out_1085745171077018156[256] = 0.0;
   out_1085745171077018156[257] = 0.0;
   out_1085745171077018156[258] = 0.0;
   out_1085745171077018156[259] = 0.0;
   out_1085745171077018156[260] = 0.0;
   out_1085745171077018156[261] = 0.0;
   out_1085745171077018156[262] = 0.0;
   out_1085745171077018156[263] = 0.0;
   out_1085745171077018156[264] = 0.0;
   out_1085745171077018156[265] = 0.0;
   out_1085745171077018156[266] = 1.0;
   out_1085745171077018156[267] = 0.0;
   out_1085745171077018156[268] = 0.0;
   out_1085745171077018156[269] = 0.0;
   out_1085745171077018156[270] = 0.0;
   out_1085745171077018156[271] = 0.0;
   out_1085745171077018156[272] = 0.0;
   out_1085745171077018156[273] = 0.0;
   out_1085745171077018156[274] = 0.0;
   out_1085745171077018156[275] = 0.0;
   out_1085745171077018156[276] = 0.0;
   out_1085745171077018156[277] = 0.0;
   out_1085745171077018156[278] = 0.0;
   out_1085745171077018156[279] = 0.0;
   out_1085745171077018156[280] = 0.0;
   out_1085745171077018156[281] = 0.0;
   out_1085745171077018156[282] = 0.0;
   out_1085745171077018156[283] = 0.0;
   out_1085745171077018156[284] = 0.0;
   out_1085745171077018156[285] = 1.0;
   out_1085745171077018156[286] = 0.0;
   out_1085745171077018156[287] = 0.0;
   out_1085745171077018156[288] = 0.0;
   out_1085745171077018156[289] = 0.0;
   out_1085745171077018156[290] = 0.0;
   out_1085745171077018156[291] = 0.0;
   out_1085745171077018156[292] = 0.0;
   out_1085745171077018156[293] = 0.0;
   out_1085745171077018156[294] = 0.0;
   out_1085745171077018156[295] = 0.0;
   out_1085745171077018156[296] = 0.0;
   out_1085745171077018156[297] = 0.0;
   out_1085745171077018156[298] = 0.0;
   out_1085745171077018156[299] = 0.0;
   out_1085745171077018156[300] = 0.0;
   out_1085745171077018156[301] = 0.0;
   out_1085745171077018156[302] = 0.0;
   out_1085745171077018156[303] = 0.0;
   out_1085745171077018156[304] = 1.0;
   out_1085745171077018156[305] = 0.0;
   out_1085745171077018156[306] = 0.0;
   out_1085745171077018156[307] = 0.0;
   out_1085745171077018156[308] = 0.0;
   out_1085745171077018156[309] = 0.0;
   out_1085745171077018156[310] = 0.0;
   out_1085745171077018156[311] = 0.0;
   out_1085745171077018156[312] = 0.0;
   out_1085745171077018156[313] = 0.0;
   out_1085745171077018156[314] = 0.0;
   out_1085745171077018156[315] = 0.0;
   out_1085745171077018156[316] = 0.0;
   out_1085745171077018156[317] = 0.0;
   out_1085745171077018156[318] = 0.0;
   out_1085745171077018156[319] = 0.0;
   out_1085745171077018156[320] = 0.0;
   out_1085745171077018156[321] = 0.0;
   out_1085745171077018156[322] = 0.0;
   out_1085745171077018156[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_5705408770603274819) {
   out_5705408770603274819[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_5705408770603274819[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_5705408770603274819[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_5705408770603274819[3] = dt*state[12] + state[3];
   out_5705408770603274819[4] = dt*state[13] + state[4];
   out_5705408770603274819[5] = dt*state[14] + state[5];
   out_5705408770603274819[6] = state[6];
   out_5705408770603274819[7] = state[7];
   out_5705408770603274819[8] = state[8];
   out_5705408770603274819[9] = state[9];
   out_5705408770603274819[10] = state[10];
   out_5705408770603274819[11] = state[11];
   out_5705408770603274819[12] = state[12];
   out_5705408770603274819[13] = state[13];
   out_5705408770603274819[14] = state[14];
   out_5705408770603274819[15] = state[15];
   out_5705408770603274819[16] = state[16];
   out_5705408770603274819[17] = state[17];
}
void F_fun(double *state, double dt, double *out_2099233965434766268) {
   out_2099233965434766268[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2099233965434766268[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2099233965434766268[2] = 0;
   out_2099233965434766268[3] = 0;
   out_2099233965434766268[4] = 0;
   out_2099233965434766268[5] = 0;
   out_2099233965434766268[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2099233965434766268[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2099233965434766268[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2099233965434766268[9] = 0;
   out_2099233965434766268[10] = 0;
   out_2099233965434766268[11] = 0;
   out_2099233965434766268[12] = 0;
   out_2099233965434766268[13] = 0;
   out_2099233965434766268[14] = 0;
   out_2099233965434766268[15] = 0;
   out_2099233965434766268[16] = 0;
   out_2099233965434766268[17] = 0;
   out_2099233965434766268[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2099233965434766268[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2099233965434766268[20] = 0;
   out_2099233965434766268[21] = 0;
   out_2099233965434766268[22] = 0;
   out_2099233965434766268[23] = 0;
   out_2099233965434766268[24] = 0;
   out_2099233965434766268[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2099233965434766268[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2099233965434766268[27] = 0;
   out_2099233965434766268[28] = 0;
   out_2099233965434766268[29] = 0;
   out_2099233965434766268[30] = 0;
   out_2099233965434766268[31] = 0;
   out_2099233965434766268[32] = 0;
   out_2099233965434766268[33] = 0;
   out_2099233965434766268[34] = 0;
   out_2099233965434766268[35] = 0;
   out_2099233965434766268[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2099233965434766268[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2099233965434766268[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2099233965434766268[39] = 0;
   out_2099233965434766268[40] = 0;
   out_2099233965434766268[41] = 0;
   out_2099233965434766268[42] = 0;
   out_2099233965434766268[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2099233965434766268[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2099233965434766268[45] = 0;
   out_2099233965434766268[46] = 0;
   out_2099233965434766268[47] = 0;
   out_2099233965434766268[48] = 0;
   out_2099233965434766268[49] = 0;
   out_2099233965434766268[50] = 0;
   out_2099233965434766268[51] = 0;
   out_2099233965434766268[52] = 0;
   out_2099233965434766268[53] = 0;
   out_2099233965434766268[54] = 0;
   out_2099233965434766268[55] = 0;
   out_2099233965434766268[56] = 0;
   out_2099233965434766268[57] = 1;
   out_2099233965434766268[58] = 0;
   out_2099233965434766268[59] = 0;
   out_2099233965434766268[60] = 0;
   out_2099233965434766268[61] = 0;
   out_2099233965434766268[62] = 0;
   out_2099233965434766268[63] = 0;
   out_2099233965434766268[64] = 0;
   out_2099233965434766268[65] = 0;
   out_2099233965434766268[66] = dt;
   out_2099233965434766268[67] = 0;
   out_2099233965434766268[68] = 0;
   out_2099233965434766268[69] = 0;
   out_2099233965434766268[70] = 0;
   out_2099233965434766268[71] = 0;
   out_2099233965434766268[72] = 0;
   out_2099233965434766268[73] = 0;
   out_2099233965434766268[74] = 0;
   out_2099233965434766268[75] = 0;
   out_2099233965434766268[76] = 1;
   out_2099233965434766268[77] = 0;
   out_2099233965434766268[78] = 0;
   out_2099233965434766268[79] = 0;
   out_2099233965434766268[80] = 0;
   out_2099233965434766268[81] = 0;
   out_2099233965434766268[82] = 0;
   out_2099233965434766268[83] = 0;
   out_2099233965434766268[84] = 0;
   out_2099233965434766268[85] = dt;
   out_2099233965434766268[86] = 0;
   out_2099233965434766268[87] = 0;
   out_2099233965434766268[88] = 0;
   out_2099233965434766268[89] = 0;
   out_2099233965434766268[90] = 0;
   out_2099233965434766268[91] = 0;
   out_2099233965434766268[92] = 0;
   out_2099233965434766268[93] = 0;
   out_2099233965434766268[94] = 0;
   out_2099233965434766268[95] = 1;
   out_2099233965434766268[96] = 0;
   out_2099233965434766268[97] = 0;
   out_2099233965434766268[98] = 0;
   out_2099233965434766268[99] = 0;
   out_2099233965434766268[100] = 0;
   out_2099233965434766268[101] = 0;
   out_2099233965434766268[102] = 0;
   out_2099233965434766268[103] = 0;
   out_2099233965434766268[104] = dt;
   out_2099233965434766268[105] = 0;
   out_2099233965434766268[106] = 0;
   out_2099233965434766268[107] = 0;
   out_2099233965434766268[108] = 0;
   out_2099233965434766268[109] = 0;
   out_2099233965434766268[110] = 0;
   out_2099233965434766268[111] = 0;
   out_2099233965434766268[112] = 0;
   out_2099233965434766268[113] = 0;
   out_2099233965434766268[114] = 1;
   out_2099233965434766268[115] = 0;
   out_2099233965434766268[116] = 0;
   out_2099233965434766268[117] = 0;
   out_2099233965434766268[118] = 0;
   out_2099233965434766268[119] = 0;
   out_2099233965434766268[120] = 0;
   out_2099233965434766268[121] = 0;
   out_2099233965434766268[122] = 0;
   out_2099233965434766268[123] = 0;
   out_2099233965434766268[124] = 0;
   out_2099233965434766268[125] = 0;
   out_2099233965434766268[126] = 0;
   out_2099233965434766268[127] = 0;
   out_2099233965434766268[128] = 0;
   out_2099233965434766268[129] = 0;
   out_2099233965434766268[130] = 0;
   out_2099233965434766268[131] = 0;
   out_2099233965434766268[132] = 0;
   out_2099233965434766268[133] = 1;
   out_2099233965434766268[134] = 0;
   out_2099233965434766268[135] = 0;
   out_2099233965434766268[136] = 0;
   out_2099233965434766268[137] = 0;
   out_2099233965434766268[138] = 0;
   out_2099233965434766268[139] = 0;
   out_2099233965434766268[140] = 0;
   out_2099233965434766268[141] = 0;
   out_2099233965434766268[142] = 0;
   out_2099233965434766268[143] = 0;
   out_2099233965434766268[144] = 0;
   out_2099233965434766268[145] = 0;
   out_2099233965434766268[146] = 0;
   out_2099233965434766268[147] = 0;
   out_2099233965434766268[148] = 0;
   out_2099233965434766268[149] = 0;
   out_2099233965434766268[150] = 0;
   out_2099233965434766268[151] = 0;
   out_2099233965434766268[152] = 1;
   out_2099233965434766268[153] = 0;
   out_2099233965434766268[154] = 0;
   out_2099233965434766268[155] = 0;
   out_2099233965434766268[156] = 0;
   out_2099233965434766268[157] = 0;
   out_2099233965434766268[158] = 0;
   out_2099233965434766268[159] = 0;
   out_2099233965434766268[160] = 0;
   out_2099233965434766268[161] = 0;
   out_2099233965434766268[162] = 0;
   out_2099233965434766268[163] = 0;
   out_2099233965434766268[164] = 0;
   out_2099233965434766268[165] = 0;
   out_2099233965434766268[166] = 0;
   out_2099233965434766268[167] = 0;
   out_2099233965434766268[168] = 0;
   out_2099233965434766268[169] = 0;
   out_2099233965434766268[170] = 0;
   out_2099233965434766268[171] = 1;
   out_2099233965434766268[172] = 0;
   out_2099233965434766268[173] = 0;
   out_2099233965434766268[174] = 0;
   out_2099233965434766268[175] = 0;
   out_2099233965434766268[176] = 0;
   out_2099233965434766268[177] = 0;
   out_2099233965434766268[178] = 0;
   out_2099233965434766268[179] = 0;
   out_2099233965434766268[180] = 0;
   out_2099233965434766268[181] = 0;
   out_2099233965434766268[182] = 0;
   out_2099233965434766268[183] = 0;
   out_2099233965434766268[184] = 0;
   out_2099233965434766268[185] = 0;
   out_2099233965434766268[186] = 0;
   out_2099233965434766268[187] = 0;
   out_2099233965434766268[188] = 0;
   out_2099233965434766268[189] = 0;
   out_2099233965434766268[190] = 1;
   out_2099233965434766268[191] = 0;
   out_2099233965434766268[192] = 0;
   out_2099233965434766268[193] = 0;
   out_2099233965434766268[194] = 0;
   out_2099233965434766268[195] = 0;
   out_2099233965434766268[196] = 0;
   out_2099233965434766268[197] = 0;
   out_2099233965434766268[198] = 0;
   out_2099233965434766268[199] = 0;
   out_2099233965434766268[200] = 0;
   out_2099233965434766268[201] = 0;
   out_2099233965434766268[202] = 0;
   out_2099233965434766268[203] = 0;
   out_2099233965434766268[204] = 0;
   out_2099233965434766268[205] = 0;
   out_2099233965434766268[206] = 0;
   out_2099233965434766268[207] = 0;
   out_2099233965434766268[208] = 0;
   out_2099233965434766268[209] = 1;
   out_2099233965434766268[210] = 0;
   out_2099233965434766268[211] = 0;
   out_2099233965434766268[212] = 0;
   out_2099233965434766268[213] = 0;
   out_2099233965434766268[214] = 0;
   out_2099233965434766268[215] = 0;
   out_2099233965434766268[216] = 0;
   out_2099233965434766268[217] = 0;
   out_2099233965434766268[218] = 0;
   out_2099233965434766268[219] = 0;
   out_2099233965434766268[220] = 0;
   out_2099233965434766268[221] = 0;
   out_2099233965434766268[222] = 0;
   out_2099233965434766268[223] = 0;
   out_2099233965434766268[224] = 0;
   out_2099233965434766268[225] = 0;
   out_2099233965434766268[226] = 0;
   out_2099233965434766268[227] = 0;
   out_2099233965434766268[228] = 1;
   out_2099233965434766268[229] = 0;
   out_2099233965434766268[230] = 0;
   out_2099233965434766268[231] = 0;
   out_2099233965434766268[232] = 0;
   out_2099233965434766268[233] = 0;
   out_2099233965434766268[234] = 0;
   out_2099233965434766268[235] = 0;
   out_2099233965434766268[236] = 0;
   out_2099233965434766268[237] = 0;
   out_2099233965434766268[238] = 0;
   out_2099233965434766268[239] = 0;
   out_2099233965434766268[240] = 0;
   out_2099233965434766268[241] = 0;
   out_2099233965434766268[242] = 0;
   out_2099233965434766268[243] = 0;
   out_2099233965434766268[244] = 0;
   out_2099233965434766268[245] = 0;
   out_2099233965434766268[246] = 0;
   out_2099233965434766268[247] = 1;
   out_2099233965434766268[248] = 0;
   out_2099233965434766268[249] = 0;
   out_2099233965434766268[250] = 0;
   out_2099233965434766268[251] = 0;
   out_2099233965434766268[252] = 0;
   out_2099233965434766268[253] = 0;
   out_2099233965434766268[254] = 0;
   out_2099233965434766268[255] = 0;
   out_2099233965434766268[256] = 0;
   out_2099233965434766268[257] = 0;
   out_2099233965434766268[258] = 0;
   out_2099233965434766268[259] = 0;
   out_2099233965434766268[260] = 0;
   out_2099233965434766268[261] = 0;
   out_2099233965434766268[262] = 0;
   out_2099233965434766268[263] = 0;
   out_2099233965434766268[264] = 0;
   out_2099233965434766268[265] = 0;
   out_2099233965434766268[266] = 1;
   out_2099233965434766268[267] = 0;
   out_2099233965434766268[268] = 0;
   out_2099233965434766268[269] = 0;
   out_2099233965434766268[270] = 0;
   out_2099233965434766268[271] = 0;
   out_2099233965434766268[272] = 0;
   out_2099233965434766268[273] = 0;
   out_2099233965434766268[274] = 0;
   out_2099233965434766268[275] = 0;
   out_2099233965434766268[276] = 0;
   out_2099233965434766268[277] = 0;
   out_2099233965434766268[278] = 0;
   out_2099233965434766268[279] = 0;
   out_2099233965434766268[280] = 0;
   out_2099233965434766268[281] = 0;
   out_2099233965434766268[282] = 0;
   out_2099233965434766268[283] = 0;
   out_2099233965434766268[284] = 0;
   out_2099233965434766268[285] = 1;
   out_2099233965434766268[286] = 0;
   out_2099233965434766268[287] = 0;
   out_2099233965434766268[288] = 0;
   out_2099233965434766268[289] = 0;
   out_2099233965434766268[290] = 0;
   out_2099233965434766268[291] = 0;
   out_2099233965434766268[292] = 0;
   out_2099233965434766268[293] = 0;
   out_2099233965434766268[294] = 0;
   out_2099233965434766268[295] = 0;
   out_2099233965434766268[296] = 0;
   out_2099233965434766268[297] = 0;
   out_2099233965434766268[298] = 0;
   out_2099233965434766268[299] = 0;
   out_2099233965434766268[300] = 0;
   out_2099233965434766268[301] = 0;
   out_2099233965434766268[302] = 0;
   out_2099233965434766268[303] = 0;
   out_2099233965434766268[304] = 1;
   out_2099233965434766268[305] = 0;
   out_2099233965434766268[306] = 0;
   out_2099233965434766268[307] = 0;
   out_2099233965434766268[308] = 0;
   out_2099233965434766268[309] = 0;
   out_2099233965434766268[310] = 0;
   out_2099233965434766268[311] = 0;
   out_2099233965434766268[312] = 0;
   out_2099233965434766268[313] = 0;
   out_2099233965434766268[314] = 0;
   out_2099233965434766268[315] = 0;
   out_2099233965434766268[316] = 0;
   out_2099233965434766268[317] = 0;
   out_2099233965434766268[318] = 0;
   out_2099233965434766268[319] = 0;
   out_2099233965434766268[320] = 0;
   out_2099233965434766268[321] = 0;
   out_2099233965434766268[322] = 0;
   out_2099233965434766268[323] = 1;
}
void h_4(double *state, double *unused, double *out_2396112764309677885) {
   out_2396112764309677885[0] = state[6] + state[9];
   out_2396112764309677885[1] = state[7] + state[10];
   out_2396112764309677885[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_1370607947939855293) {
   out_1370607947939855293[0] = 0;
   out_1370607947939855293[1] = 0;
   out_1370607947939855293[2] = 0;
   out_1370607947939855293[3] = 0;
   out_1370607947939855293[4] = 0;
   out_1370607947939855293[5] = 0;
   out_1370607947939855293[6] = 1;
   out_1370607947939855293[7] = 0;
   out_1370607947939855293[8] = 0;
   out_1370607947939855293[9] = 1;
   out_1370607947939855293[10] = 0;
   out_1370607947939855293[11] = 0;
   out_1370607947939855293[12] = 0;
   out_1370607947939855293[13] = 0;
   out_1370607947939855293[14] = 0;
   out_1370607947939855293[15] = 0;
   out_1370607947939855293[16] = 0;
   out_1370607947939855293[17] = 0;
   out_1370607947939855293[18] = 0;
   out_1370607947939855293[19] = 0;
   out_1370607947939855293[20] = 0;
   out_1370607947939855293[21] = 0;
   out_1370607947939855293[22] = 0;
   out_1370607947939855293[23] = 0;
   out_1370607947939855293[24] = 0;
   out_1370607947939855293[25] = 1;
   out_1370607947939855293[26] = 0;
   out_1370607947939855293[27] = 0;
   out_1370607947939855293[28] = 1;
   out_1370607947939855293[29] = 0;
   out_1370607947939855293[30] = 0;
   out_1370607947939855293[31] = 0;
   out_1370607947939855293[32] = 0;
   out_1370607947939855293[33] = 0;
   out_1370607947939855293[34] = 0;
   out_1370607947939855293[35] = 0;
   out_1370607947939855293[36] = 0;
   out_1370607947939855293[37] = 0;
   out_1370607947939855293[38] = 0;
   out_1370607947939855293[39] = 0;
   out_1370607947939855293[40] = 0;
   out_1370607947939855293[41] = 0;
   out_1370607947939855293[42] = 0;
   out_1370607947939855293[43] = 0;
   out_1370607947939855293[44] = 1;
   out_1370607947939855293[45] = 0;
   out_1370607947939855293[46] = 0;
   out_1370607947939855293[47] = 1;
   out_1370607947939855293[48] = 0;
   out_1370607947939855293[49] = 0;
   out_1370607947939855293[50] = 0;
   out_1370607947939855293[51] = 0;
   out_1370607947939855293[52] = 0;
   out_1370607947939855293[53] = 0;
}
void h_10(double *state, double *unused, double *out_2718025736619349843) {
   out_2718025736619349843[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_2718025736619349843[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_2718025736619349843[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_6956036317130412424) {
   out_6956036317130412424[0] = 0;
   out_6956036317130412424[1] = 9.8100000000000005*cos(state[1]);
   out_6956036317130412424[2] = 0;
   out_6956036317130412424[3] = 0;
   out_6956036317130412424[4] = -state[8];
   out_6956036317130412424[5] = state[7];
   out_6956036317130412424[6] = 0;
   out_6956036317130412424[7] = state[5];
   out_6956036317130412424[8] = -state[4];
   out_6956036317130412424[9] = 0;
   out_6956036317130412424[10] = 0;
   out_6956036317130412424[11] = 0;
   out_6956036317130412424[12] = 1;
   out_6956036317130412424[13] = 0;
   out_6956036317130412424[14] = 0;
   out_6956036317130412424[15] = 1;
   out_6956036317130412424[16] = 0;
   out_6956036317130412424[17] = 0;
   out_6956036317130412424[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_6956036317130412424[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_6956036317130412424[20] = 0;
   out_6956036317130412424[21] = state[8];
   out_6956036317130412424[22] = 0;
   out_6956036317130412424[23] = -state[6];
   out_6956036317130412424[24] = -state[5];
   out_6956036317130412424[25] = 0;
   out_6956036317130412424[26] = state[3];
   out_6956036317130412424[27] = 0;
   out_6956036317130412424[28] = 0;
   out_6956036317130412424[29] = 0;
   out_6956036317130412424[30] = 0;
   out_6956036317130412424[31] = 1;
   out_6956036317130412424[32] = 0;
   out_6956036317130412424[33] = 0;
   out_6956036317130412424[34] = 1;
   out_6956036317130412424[35] = 0;
   out_6956036317130412424[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_6956036317130412424[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_6956036317130412424[38] = 0;
   out_6956036317130412424[39] = -state[7];
   out_6956036317130412424[40] = state[6];
   out_6956036317130412424[41] = 0;
   out_6956036317130412424[42] = state[4];
   out_6956036317130412424[43] = -state[3];
   out_6956036317130412424[44] = 0;
   out_6956036317130412424[45] = 0;
   out_6956036317130412424[46] = 0;
   out_6956036317130412424[47] = 0;
   out_6956036317130412424[48] = 0;
   out_6956036317130412424[49] = 0;
   out_6956036317130412424[50] = 1;
   out_6956036317130412424[51] = 0;
   out_6956036317130412424[52] = 0;
   out_6956036317130412424[53] = 1;
}
void h_13(double *state, double *unused, double *out_145433289936112668) {
   out_145433289936112668[0] = state[3];
   out_145433289936112668[1] = state[4];
   out_145433289936112668[2] = state[5];
}
void H_13(double *state, double *unused, double *out_4582881773272188094) {
   out_4582881773272188094[0] = 0;
   out_4582881773272188094[1] = 0;
   out_4582881773272188094[2] = 0;
   out_4582881773272188094[3] = 1;
   out_4582881773272188094[4] = 0;
   out_4582881773272188094[5] = 0;
   out_4582881773272188094[6] = 0;
   out_4582881773272188094[7] = 0;
   out_4582881773272188094[8] = 0;
   out_4582881773272188094[9] = 0;
   out_4582881773272188094[10] = 0;
   out_4582881773272188094[11] = 0;
   out_4582881773272188094[12] = 0;
   out_4582881773272188094[13] = 0;
   out_4582881773272188094[14] = 0;
   out_4582881773272188094[15] = 0;
   out_4582881773272188094[16] = 0;
   out_4582881773272188094[17] = 0;
   out_4582881773272188094[18] = 0;
   out_4582881773272188094[19] = 0;
   out_4582881773272188094[20] = 0;
   out_4582881773272188094[21] = 0;
   out_4582881773272188094[22] = 1;
   out_4582881773272188094[23] = 0;
   out_4582881773272188094[24] = 0;
   out_4582881773272188094[25] = 0;
   out_4582881773272188094[26] = 0;
   out_4582881773272188094[27] = 0;
   out_4582881773272188094[28] = 0;
   out_4582881773272188094[29] = 0;
   out_4582881773272188094[30] = 0;
   out_4582881773272188094[31] = 0;
   out_4582881773272188094[32] = 0;
   out_4582881773272188094[33] = 0;
   out_4582881773272188094[34] = 0;
   out_4582881773272188094[35] = 0;
   out_4582881773272188094[36] = 0;
   out_4582881773272188094[37] = 0;
   out_4582881773272188094[38] = 0;
   out_4582881773272188094[39] = 0;
   out_4582881773272188094[40] = 0;
   out_4582881773272188094[41] = 1;
   out_4582881773272188094[42] = 0;
   out_4582881773272188094[43] = 0;
   out_4582881773272188094[44] = 0;
   out_4582881773272188094[45] = 0;
   out_4582881773272188094[46] = 0;
   out_4582881773272188094[47] = 0;
   out_4582881773272188094[48] = 0;
   out_4582881773272188094[49] = 0;
   out_4582881773272188094[50] = 0;
   out_4582881773272188094[51] = 0;
   out_4582881773272188094[52] = 0;
   out_4582881773272188094[53] = 0;
}
void h_14(double *state, double *unused, double *out_4656532735882401130) {
   out_4656532735882401130[0] = state[6];
   out_4656532735882401130[1] = state[7];
   out_4656532735882401130[2] = state[8];
}
void H_14(double *state, double *unused, double *out_5333848804279339822) {
   out_5333848804279339822[0] = 0;
   out_5333848804279339822[1] = 0;
   out_5333848804279339822[2] = 0;
   out_5333848804279339822[3] = 0;
   out_5333848804279339822[4] = 0;
   out_5333848804279339822[5] = 0;
   out_5333848804279339822[6] = 1;
   out_5333848804279339822[7] = 0;
   out_5333848804279339822[8] = 0;
   out_5333848804279339822[9] = 0;
   out_5333848804279339822[10] = 0;
   out_5333848804279339822[11] = 0;
   out_5333848804279339822[12] = 0;
   out_5333848804279339822[13] = 0;
   out_5333848804279339822[14] = 0;
   out_5333848804279339822[15] = 0;
   out_5333848804279339822[16] = 0;
   out_5333848804279339822[17] = 0;
   out_5333848804279339822[18] = 0;
   out_5333848804279339822[19] = 0;
   out_5333848804279339822[20] = 0;
   out_5333848804279339822[21] = 0;
   out_5333848804279339822[22] = 0;
   out_5333848804279339822[23] = 0;
   out_5333848804279339822[24] = 0;
   out_5333848804279339822[25] = 1;
   out_5333848804279339822[26] = 0;
   out_5333848804279339822[27] = 0;
   out_5333848804279339822[28] = 0;
   out_5333848804279339822[29] = 0;
   out_5333848804279339822[30] = 0;
   out_5333848804279339822[31] = 0;
   out_5333848804279339822[32] = 0;
   out_5333848804279339822[33] = 0;
   out_5333848804279339822[34] = 0;
   out_5333848804279339822[35] = 0;
   out_5333848804279339822[36] = 0;
   out_5333848804279339822[37] = 0;
   out_5333848804279339822[38] = 0;
   out_5333848804279339822[39] = 0;
   out_5333848804279339822[40] = 0;
   out_5333848804279339822[41] = 0;
   out_5333848804279339822[42] = 0;
   out_5333848804279339822[43] = 0;
   out_5333848804279339822[44] = 1;
   out_5333848804279339822[45] = 0;
   out_5333848804279339822[46] = 0;
   out_5333848804279339822[47] = 0;
   out_5333848804279339822[48] = 0;
   out_5333848804279339822[49] = 0;
   out_5333848804279339822[50] = 0;
   out_5333848804279339822[51] = 0;
   out_5333848804279339822[52] = 0;
   out_5333848804279339822[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_3450530107541929007) {
  err_fun(nom_x, delta_x, out_3450530107541929007);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7907420861793020427) {
  inv_err_fun(nom_x, true_x, out_7907420861793020427);
}
void pose_H_mod_fun(double *state, double *out_1085745171077018156) {
  H_mod_fun(state, out_1085745171077018156);
}
void pose_f_fun(double *state, double dt, double *out_5705408770603274819) {
  f_fun(state,  dt, out_5705408770603274819);
}
void pose_F_fun(double *state, double dt, double *out_2099233965434766268) {
  F_fun(state,  dt, out_2099233965434766268);
}
void pose_h_4(double *state, double *unused, double *out_2396112764309677885) {
  h_4(state, unused, out_2396112764309677885);
}
void pose_H_4(double *state, double *unused, double *out_1370607947939855293) {
  H_4(state, unused, out_1370607947939855293);
}
void pose_h_10(double *state, double *unused, double *out_2718025736619349843) {
  h_10(state, unused, out_2718025736619349843);
}
void pose_H_10(double *state, double *unused, double *out_6956036317130412424) {
  H_10(state, unused, out_6956036317130412424);
}
void pose_h_13(double *state, double *unused, double *out_145433289936112668) {
  h_13(state, unused, out_145433289936112668);
}
void pose_H_13(double *state, double *unused, double *out_4582881773272188094) {
  H_13(state, unused, out_4582881773272188094);
}
void pose_h_14(double *state, double *unused, double *out_4656532735882401130) {
  h_14(state, unused, out_4656532735882401130);
}
void pose_H_14(double *state, double *unused, double *out_5333848804279339822) {
  H_14(state, unused, out_5333848804279339822);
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
