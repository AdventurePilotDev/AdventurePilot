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
void err_fun(double *nom_x, double *delta_x, double *out_7941541668268049019) {
   out_7941541668268049019[0] = delta_x[0] + nom_x[0];
   out_7941541668268049019[1] = delta_x[1] + nom_x[1];
   out_7941541668268049019[2] = delta_x[2] + nom_x[2];
   out_7941541668268049019[3] = delta_x[3] + nom_x[3];
   out_7941541668268049019[4] = delta_x[4] + nom_x[4];
   out_7941541668268049019[5] = delta_x[5] + nom_x[5];
   out_7941541668268049019[6] = delta_x[6] + nom_x[6];
   out_7941541668268049019[7] = delta_x[7] + nom_x[7];
   out_7941541668268049019[8] = delta_x[8] + nom_x[8];
   out_7941541668268049019[9] = delta_x[9] + nom_x[9];
   out_7941541668268049019[10] = delta_x[10] + nom_x[10];
   out_7941541668268049019[11] = delta_x[11] + nom_x[11];
   out_7941541668268049019[12] = delta_x[12] + nom_x[12];
   out_7941541668268049019[13] = delta_x[13] + nom_x[13];
   out_7941541668268049019[14] = delta_x[14] + nom_x[14];
   out_7941541668268049019[15] = delta_x[15] + nom_x[15];
   out_7941541668268049019[16] = delta_x[16] + nom_x[16];
   out_7941541668268049019[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_1965527658174404914) {
   out_1965527658174404914[0] = -nom_x[0] + true_x[0];
   out_1965527658174404914[1] = -nom_x[1] + true_x[1];
   out_1965527658174404914[2] = -nom_x[2] + true_x[2];
   out_1965527658174404914[3] = -nom_x[3] + true_x[3];
   out_1965527658174404914[4] = -nom_x[4] + true_x[4];
   out_1965527658174404914[5] = -nom_x[5] + true_x[5];
   out_1965527658174404914[6] = -nom_x[6] + true_x[6];
   out_1965527658174404914[7] = -nom_x[7] + true_x[7];
   out_1965527658174404914[8] = -nom_x[8] + true_x[8];
   out_1965527658174404914[9] = -nom_x[9] + true_x[9];
   out_1965527658174404914[10] = -nom_x[10] + true_x[10];
   out_1965527658174404914[11] = -nom_x[11] + true_x[11];
   out_1965527658174404914[12] = -nom_x[12] + true_x[12];
   out_1965527658174404914[13] = -nom_x[13] + true_x[13];
   out_1965527658174404914[14] = -nom_x[14] + true_x[14];
   out_1965527658174404914[15] = -nom_x[15] + true_x[15];
   out_1965527658174404914[16] = -nom_x[16] + true_x[16];
   out_1965527658174404914[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_3326106899140045661) {
   out_3326106899140045661[0] = 1.0;
   out_3326106899140045661[1] = 0.0;
   out_3326106899140045661[2] = 0.0;
   out_3326106899140045661[3] = 0.0;
   out_3326106899140045661[4] = 0.0;
   out_3326106899140045661[5] = 0.0;
   out_3326106899140045661[6] = 0.0;
   out_3326106899140045661[7] = 0.0;
   out_3326106899140045661[8] = 0.0;
   out_3326106899140045661[9] = 0.0;
   out_3326106899140045661[10] = 0.0;
   out_3326106899140045661[11] = 0.0;
   out_3326106899140045661[12] = 0.0;
   out_3326106899140045661[13] = 0.0;
   out_3326106899140045661[14] = 0.0;
   out_3326106899140045661[15] = 0.0;
   out_3326106899140045661[16] = 0.0;
   out_3326106899140045661[17] = 0.0;
   out_3326106899140045661[18] = 0.0;
   out_3326106899140045661[19] = 1.0;
   out_3326106899140045661[20] = 0.0;
   out_3326106899140045661[21] = 0.0;
   out_3326106899140045661[22] = 0.0;
   out_3326106899140045661[23] = 0.0;
   out_3326106899140045661[24] = 0.0;
   out_3326106899140045661[25] = 0.0;
   out_3326106899140045661[26] = 0.0;
   out_3326106899140045661[27] = 0.0;
   out_3326106899140045661[28] = 0.0;
   out_3326106899140045661[29] = 0.0;
   out_3326106899140045661[30] = 0.0;
   out_3326106899140045661[31] = 0.0;
   out_3326106899140045661[32] = 0.0;
   out_3326106899140045661[33] = 0.0;
   out_3326106899140045661[34] = 0.0;
   out_3326106899140045661[35] = 0.0;
   out_3326106899140045661[36] = 0.0;
   out_3326106899140045661[37] = 0.0;
   out_3326106899140045661[38] = 1.0;
   out_3326106899140045661[39] = 0.0;
   out_3326106899140045661[40] = 0.0;
   out_3326106899140045661[41] = 0.0;
   out_3326106899140045661[42] = 0.0;
   out_3326106899140045661[43] = 0.0;
   out_3326106899140045661[44] = 0.0;
   out_3326106899140045661[45] = 0.0;
   out_3326106899140045661[46] = 0.0;
   out_3326106899140045661[47] = 0.0;
   out_3326106899140045661[48] = 0.0;
   out_3326106899140045661[49] = 0.0;
   out_3326106899140045661[50] = 0.0;
   out_3326106899140045661[51] = 0.0;
   out_3326106899140045661[52] = 0.0;
   out_3326106899140045661[53] = 0.0;
   out_3326106899140045661[54] = 0.0;
   out_3326106899140045661[55] = 0.0;
   out_3326106899140045661[56] = 0.0;
   out_3326106899140045661[57] = 1.0;
   out_3326106899140045661[58] = 0.0;
   out_3326106899140045661[59] = 0.0;
   out_3326106899140045661[60] = 0.0;
   out_3326106899140045661[61] = 0.0;
   out_3326106899140045661[62] = 0.0;
   out_3326106899140045661[63] = 0.0;
   out_3326106899140045661[64] = 0.0;
   out_3326106899140045661[65] = 0.0;
   out_3326106899140045661[66] = 0.0;
   out_3326106899140045661[67] = 0.0;
   out_3326106899140045661[68] = 0.0;
   out_3326106899140045661[69] = 0.0;
   out_3326106899140045661[70] = 0.0;
   out_3326106899140045661[71] = 0.0;
   out_3326106899140045661[72] = 0.0;
   out_3326106899140045661[73] = 0.0;
   out_3326106899140045661[74] = 0.0;
   out_3326106899140045661[75] = 0.0;
   out_3326106899140045661[76] = 1.0;
   out_3326106899140045661[77] = 0.0;
   out_3326106899140045661[78] = 0.0;
   out_3326106899140045661[79] = 0.0;
   out_3326106899140045661[80] = 0.0;
   out_3326106899140045661[81] = 0.0;
   out_3326106899140045661[82] = 0.0;
   out_3326106899140045661[83] = 0.0;
   out_3326106899140045661[84] = 0.0;
   out_3326106899140045661[85] = 0.0;
   out_3326106899140045661[86] = 0.0;
   out_3326106899140045661[87] = 0.0;
   out_3326106899140045661[88] = 0.0;
   out_3326106899140045661[89] = 0.0;
   out_3326106899140045661[90] = 0.0;
   out_3326106899140045661[91] = 0.0;
   out_3326106899140045661[92] = 0.0;
   out_3326106899140045661[93] = 0.0;
   out_3326106899140045661[94] = 0.0;
   out_3326106899140045661[95] = 1.0;
   out_3326106899140045661[96] = 0.0;
   out_3326106899140045661[97] = 0.0;
   out_3326106899140045661[98] = 0.0;
   out_3326106899140045661[99] = 0.0;
   out_3326106899140045661[100] = 0.0;
   out_3326106899140045661[101] = 0.0;
   out_3326106899140045661[102] = 0.0;
   out_3326106899140045661[103] = 0.0;
   out_3326106899140045661[104] = 0.0;
   out_3326106899140045661[105] = 0.0;
   out_3326106899140045661[106] = 0.0;
   out_3326106899140045661[107] = 0.0;
   out_3326106899140045661[108] = 0.0;
   out_3326106899140045661[109] = 0.0;
   out_3326106899140045661[110] = 0.0;
   out_3326106899140045661[111] = 0.0;
   out_3326106899140045661[112] = 0.0;
   out_3326106899140045661[113] = 0.0;
   out_3326106899140045661[114] = 1.0;
   out_3326106899140045661[115] = 0.0;
   out_3326106899140045661[116] = 0.0;
   out_3326106899140045661[117] = 0.0;
   out_3326106899140045661[118] = 0.0;
   out_3326106899140045661[119] = 0.0;
   out_3326106899140045661[120] = 0.0;
   out_3326106899140045661[121] = 0.0;
   out_3326106899140045661[122] = 0.0;
   out_3326106899140045661[123] = 0.0;
   out_3326106899140045661[124] = 0.0;
   out_3326106899140045661[125] = 0.0;
   out_3326106899140045661[126] = 0.0;
   out_3326106899140045661[127] = 0.0;
   out_3326106899140045661[128] = 0.0;
   out_3326106899140045661[129] = 0.0;
   out_3326106899140045661[130] = 0.0;
   out_3326106899140045661[131] = 0.0;
   out_3326106899140045661[132] = 0.0;
   out_3326106899140045661[133] = 1.0;
   out_3326106899140045661[134] = 0.0;
   out_3326106899140045661[135] = 0.0;
   out_3326106899140045661[136] = 0.0;
   out_3326106899140045661[137] = 0.0;
   out_3326106899140045661[138] = 0.0;
   out_3326106899140045661[139] = 0.0;
   out_3326106899140045661[140] = 0.0;
   out_3326106899140045661[141] = 0.0;
   out_3326106899140045661[142] = 0.0;
   out_3326106899140045661[143] = 0.0;
   out_3326106899140045661[144] = 0.0;
   out_3326106899140045661[145] = 0.0;
   out_3326106899140045661[146] = 0.0;
   out_3326106899140045661[147] = 0.0;
   out_3326106899140045661[148] = 0.0;
   out_3326106899140045661[149] = 0.0;
   out_3326106899140045661[150] = 0.0;
   out_3326106899140045661[151] = 0.0;
   out_3326106899140045661[152] = 1.0;
   out_3326106899140045661[153] = 0.0;
   out_3326106899140045661[154] = 0.0;
   out_3326106899140045661[155] = 0.0;
   out_3326106899140045661[156] = 0.0;
   out_3326106899140045661[157] = 0.0;
   out_3326106899140045661[158] = 0.0;
   out_3326106899140045661[159] = 0.0;
   out_3326106899140045661[160] = 0.0;
   out_3326106899140045661[161] = 0.0;
   out_3326106899140045661[162] = 0.0;
   out_3326106899140045661[163] = 0.0;
   out_3326106899140045661[164] = 0.0;
   out_3326106899140045661[165] = 0.0;
   out_3326106899140045661[166] = 0.0;
   out_3326106899140045661[167] = 0.0;
   out_3326106899140045661[168] = 0.0;
   out_3326106899140045661[169] = 0.0;
   out_3326106899140045661[170] = 0.0;
   out_3326106899140045661[171] = 1.0;
   out_3326106899140045661[172] = 0.0;
   out_3326106899140045661[173] = 0.0;
   out_3326106899140045661[174] = 0.0;
   out_3326106899140045661[175] = 0.0;
   out_3326106899140045661[176] = 0.0;
   out_3326106899140045661[177] = 0.0;
   out_3326106899140045661[178] = 0.0;
   out_3326106899140045661[179] = 0.0;
   out_3326106899140045661[180] = 0.0;
   out_3326106899140045661[181] = 0.0;
   out_3326106899140045661[182] = 0.0;
   out_3326106899140045661[183] = 0.0;
   out_3326106899140045661[184] = 0.0;
   out_3326106899140045661[185] = 0.0;
   out_3326106899140045661[186] = 0.0;
   out_3326106899140045661[187] = 0.0;
   out_3326106899140045661[188] = 0.0;
   out_3326106899140045661[189] = 0.0;
   out_3326106899140045661[190] = 1.0;
   out_3326106899140045661[191] = 0.0;
   out_3326106899140045661[192] = 0.0;
   out_3326106899140045661[193] = 0.0;
   out_3326106899140045661[194] = 0.0;
   out_3326106899140045661[195] = 0.0;
   out_3326106899140045661[196] = 0.0;
   out_3326106899140045661[197] = 0.0;
   out_3326106899140045661[198] = 0.0;
   out_3326106899140045661[199] = 0.0;
   out_3326106899140045661[200] = 0.0;
   out_3326106899140045661[201] = 0.0;
   out_3326106899140045661[202] = 0.0;
   out_3326106899140045661[203] = 0.0;
   out_3326106899140045661[204] = 0.0;
   out_3326106899140045661[205] = 0.0;
   out_3326106899140045661[206] = 0.0;
   out_3326106899140045661[207] = 0.0;
   out_3326106899140045661[208] = 0.0;
   out_3326106899140045661[209] = 1.0;
   out_3326106899140045661[210] = 0.0;
   out_3326106899140045661[211] = 0.0;
   out_3326106899140045661[212] = 0.0;
   out_3326106899140045661[213] = 0.0;
   out_3326106899140045661[214] = 0.0;
   out_3326106899140045661[215] = 0.0;
   out_3326106899140045661[216] = 0.0;
   out_3326106899140045661[217] = 0.0;
   out_3326106899140045661[218] = 0.0;
   out_3326106899140045661[219] = 0.0;
   out_3326106899140045661[220] = 0.0;
   out_3326106899140045661[221] = 0.0;
   out_3326106899140045661[222] = 0.0;
   out_3326106899140045661[223] = 0.0;
   out_3326106899140045661[224] = 0.0;
   out_3326106899140045661[225] = 0.0;
   out_3326106899140045661[226] = 0.0;
   out_3326106899140045661[227] = 0.0;
   out_3326106899140045661[228] = 1.0;
   out_3326106899140045661[229] = 0.0;
   out_3326106899140045661[230] = 0.0;
   out_3326106899140045661[231] = 0.0;
   out_3326106899140045661[232] = 0.0;
   out_3326106899140045661[233] = 0.0;
   out_3326106899140045661[234] = 0.0;
   out_3326106899140045661[235] = 0.0;
   out_3326106899140045661[236] = 0.0;
   out_3326106899140045661[237] = 0.0;
   out_3326106899140045661[238] = 0.0;
   out_3326106899140045661[239] = 0.0;
   out_3326106899140045661[240] = 0.0;
   out_3326106899140045661[241] = 0.0;
   out_3326106899140045661[242] = 0.0;
   out_3326106899140045661[243] = 0.0;
   out_3326106899140045661[244] = 0.0;
   out_3326106899140045661[245] = 0.0;
   out_3326106899140045661[246] = 0.0;
   out_3326106899140045661[247] = 1.0;
   out_3326106899140045661[248] = 0.0;
   out_3326106899140045661[249] = 0.0;
   out_3326106899140045661[250] = 0.0;
   out_3326106899140045661[251] = 0.0;
   out_3326106899140045661[252] = 0.0;
   out_3326106899140045661[253] = 0.0;
   out_3326106899140045661[254] = 0.0;
   out_3326106899140045661[255] = 0.0;
   out_3326106899140045661[256] = 0.0;
   out_3326106899140045661[257] = 0.0;
   out_3326106899140045661[258] = 0.0;
   out_3326106899140045661[259] = 0.0;
   out_3326106899140045661[260] = 0.0;
   out_3326106899140045661[261] = 0.0;
   out_3326106899140045661[262] = 0.0;
   out_3326106899140045661[263] = 0.0;
   out_3326106899140045661[264] = 0.0;
   out_3326106899140045661[265] = 0.0;
   out_3326106899140045661[266] = 1.0;
   out_3326106899140045661[267] = 0.0;
   out_3326106899140045661[268] = 0.0;
   out_3326106899140045661[269] = 0.0;
   out_3326106899140045661[270] = 0.0;
   out_3326106899140045661[271] = 0.0;
   out_3326106899140045661[272] = 0.0;
   out_3326106899140045661[273] = 0.0;
   out_3326106899140045661[274] = 0.0;
   out_3326106899140045661[275] = 0.0;
   out_3326106899140045661[276] = 0.0;
   out_3326106899140045661[277] = 0.0;
   out_3326106899140045661[278] = 0.0;
   out_3326106899140045661[279] = 0.0;
   out_3326106899140045661[280] = 0.0;
   out_3326106899140045661[281] = 0.0;
   out_3326106899140045661[282] = 0.0;
   out_3326106899140045661[283] = 0.0;
   out_3326106899140045661[284] = 0.0;
   out_3326106899140045661[285] = 1.0;
   out_3326106899140045661[286] = 0.0;
   out_3326106899140045661[287] = 0.0;
   out_3326106899140045661[288] = 0.0;
   out_3326106899140045661[289] = 0.0;
   out_3326106899140045661[290] = 0.0;
   out_3326106899140045661[291] = 0.0;
   out_3326106899140045661[292] = 0.0;
   out_3326106899140045661[293] = 0.0;
   out_3326106899140045661[294] = 0.0;
   out_3326106899140045661[295] = 0.0;
   out_3326106899140045661[296] = 0.0;
   out_3326106899140045661[297] = 0.0;
   out_3326106899140045661[298] = 0.0;
   out_3326106899140045661[299] = 0.0;
   out_3326106899140045661[300] = 0.0;
   out_3326106899140045661[301] = 0.0;
   out_3326106899140045661[302] = 0.0;
   out_3326106899140045661[303] = 0.0;
   out_3326106899140045661[304] = 1.0;
   out_3326106899140045661[305] = 0.0;
   out_3326106899140045661[306] = 0.0;
   out_3326106899140045661[307] = 0.0;
   out_3326106899140045661[308] = 0.0;
   out_3326106899140045661[309] = 0.0;
   out_3326106899140045661[310] = 0.0;
   out_3326106899140045661[311] = 0.0;
   out_3326106899140045661[312] = 0.0;
   out_3326106899140045661[313] = 0.0;
   out_3326106899140045661[314] = 0.0;
   out_3326106899140045661[315] = 0.0;
   out_3326106899140045661[316] = 0.0;
   out_3326106899140045661[317] = 0.0;
   out_3326106899140045661[318] = 0.0;
   out_3326106899140045661[319] = 0.0;
   out_3326106899140045661[320] = 0.0;
   out_3326106899140045661[321] = 0.0;
   out_3326106899140045661[322] = 0.0;
   out_3326106899140045661[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_853816981602312558) {
   out_853816981602312558[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_853816981602312558[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_853816981602312558[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_853816981602312558[3] = dt*state[12] + state[3];
   out_853816981602312558[4] = dt*state[13] + state[4];
   out_853816981602312558[5] = dt*state[14] + state[5];
   out_853816981602312558[6] = state[6];
   out_853816981602312558[7] = state[7];
   out_853816981602312558[8] = state[8];
   out_853816981602312558[9] = state[9];
   out_853816981602312558[10] = state[10];
   out_853816981602312558[11] = state[11];
   out_853816981602312558[12] = state[12];
   out_853816981602312558[13] = state[13];
   out_853816981602312558[14] = state[14];
   out_853816981602312558[15] = state[15];
   out_853816981602312558[16] = state[16];
   out_853816981602312558[17] = state[17];
}
void F_fun(double *state, double dt, double *out_1832460529866288764) {
   out_1832460529866288764[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1832460529866288764[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1832460529866288764[2] = 0;
   out_1832460529866288764[3] = 0;
   out_1832460529866288764[4] = 0;
   out_1832460529866288764[5] = 0;
   out_1832460529866288764[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1832460529866288764[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1832460529866288764[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1832460529866288764[9] = 0;
   out_1832460529866288764[10] = 0;
   out_1832460529866288764[11] = 0;
   out_1832460529866288764[12] = 0;
   out_1832460529866288764[13] = 0;
   out_1832460529866288764[14] = 0;
   out_1832460529866288764[15] = 0;
   out_1832460529866288764[16] = 0;
   out_1832460529866288764[17] = 0;
   out_1832460529866288764[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1832460529866288764[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1832460529866288764[20] = 0;
   out_1832460529866288764[21] = 0;
   out_1832460529866288764[22] = 0;
   out_1832460529866288764[23] = 0;
   out_1832460529866288764[24] = 0;
   out_1832460529866288764[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1832460529866288764[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1832460529866288764[27] = 0;
   out_1832460529866288764[28] = 0;
   out_1832460529866288764[29] = 0;
   out_1832460529866288764[30] = 0;
   out_1832460529866288764[31] = 0;
   out_1832460529866288764[32] = 0;
   out_1832460529866288764[33] = 0;
   out_1832460529866288764[34] = 0;
   out_1832460529866288764[35] = 0;
   out_1832460529866288764[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1832460529866288764[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1832460529866288764[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1832460529866288764[39] = 0;
   out_1832460529866288764[40] = 0;
   out_1832460529866288764[41] = 0;
   out_1832460529866288764[42] = 0;
   out_1832460529866288764[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1832460529866288764[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1832460529866288764[45] = 0;
   out_1832460529866288764[46] = 0;
   out_1832460529866288764[47] = 0;
   out_1832460529866288764[48] = 0;
   out_1832460529866288764[49] = 0;
   out_1832460529866288764[50] = 0;
   out_1832460529866288764[51] = 0;
   out_1832460529866288764[52] = 0;
   out_1832460529866288764[53] = 0;
   out_1832460529866288764[54] = 0;
   out_1832460529866288764[55] = 0;
   out_1832460529866288764[56] = 0;
   out_1832460529866288764[57] = 1;
   out_1832460529866288764[58] = 0;
   out_1832460529866288764[59] = 0;
   out_1832460529866288764[60] = 0;
   out_1832460529866288764[61] = 0;
   out_1832460529866288764[62] = 0;
   out_1832460529866288764[63] = 0;
   out_1832460529866288764[64] = 0;
   out_1832460529866288764[65] = 0;
   out_1832460529866288764[66] = dt;
   out_1832460529866288764[67] = 0;
   out_1832460529866288764[68] = 0;
   out_1832460529866288764[69] = 0;
   out_1832460529866288764[70] = 0;
   out_1832460529866288764[71] = 0;
   out_1832460529866288764[72] = 0;
   out_1832460529866288764[73] = 0;
   out_1832460529866288764[74] = 0;
   out_1832460529866288764[75] = 0;
   out_1832460529866288764[76] = 1;
   out_1832460529866288764[77] = 0;
   out_1832460529866288764[78] = 0;
   out_1832460529866288764[79] = 0;
   out_1832460529866288764[80] = 0;
   out_1832460529866288764[81] = 0;
   out_1832460529866288764[82] = 0;
   out_1832460529866288764[83] = 0;
   out_1832460529866288764[84] = 0;
   out_1832460529866288764[85] = dt;
   out_1832460529866288764[86] = 0;
   out_1832460529866288764[87] = 0;
   out_1832460529866288764[88] = 0;
   out_1832460529866288764[89] = 0;
   out_1832460529866288764[90] = 0;
   out_1832460529866288764[91] = 0;
   out_1832460529866288764[92] = 0;
   out_1832460529866288764[93] = 0;
   out_1832460529866288764[94] = 0;
   out_1832460529866288764[95] = 1;
   out_1832460529866288764[96] = 0;
   out_1832460529866288764[97] = 0;
   out_1832460529866288764[98] = 0;
   out_1832460529866288764[99] = 0;
   out_1832460529866288764[100] = 0;
   out_1832460529866288764[101] = 0;
   out_1832460529866288764[102] = 0;
   out_1832460529866288764[103] = 0;
   out_1832460529866288764[104] = dt;
   out_1832460529866288764[105] = 0;
   out_1832460529866288764[106] = 0;
   out_1832460529866288764[107] = 0;
   out_1832460529866288764[108] = 0;
   out_1832460529866288764[109] = 0;
   out_1832460529866288764[110] = 0;
   out_1832460529866288764[111] = 0;
   out_1832460529866288764[112] = 0;
   out_1832460529866288764[113] = 0;
   out_1832460529866288764[114] = 1;
   out_1832460529866288764[115] = 0;
   out_1832460529866288764[116] = 0;
   out_1832460529866288764[117] = 0;
   out_1832460529866288764[118] = 0;
   out_1832460529866288764[119] = 0;
   out_1832460529866288764[120] = 0;
   out_1832460529866288764[121] = 0;
   out_1832460529866288764[122] = 0;
   out_1832460529866288764[123] = 0;
   out_1832460529866288764[124] = 0;
   out_1832460529866288764[125] = 0;
   out_1832460529866288764[126] = 0;
   out_1832460529866288764[127] = 0;
   out_1832460529866288764[128] = 0;
   out_1832460529866288764[129] = 0;
   out_1832460529866288764[130] = 0;
   out_1832460529866288764[131] = 0;
   out_1832460529866288764[132] = 0;
   out_1832460529866288764[133] = 1;
   out_1832460529866288764[134] = 0;
   out_1832460529866288764[135] = 0;
   out_1832460529866288764[136] = 0;
   out_1832460529866288764[137] = 0;
   out_1832460529866288764[138] = 0;
   out_1832460529866288764[139] = 0;
   out_1832460529866288764[140] = 0;
   out_1832460529866288764[141] = 0;
   out_1832460529866288764[142] = 0;
   out_1832460529866288764[143] = 0;
   out_1832460529866288764[144] = 0;
   out_1832460529866288764[145] = 0;
   out_1832460529866288764[146] = 0;
   out_1832460529866288764[147] = 0;
   out_1832460529866288764[148] = 0;
   out_1832460529866288764[149] = 0;
   out_1832460529866288764[150] = 0;
   out_1832460529866288764[151] = 0;
   out_1832460529866288764[152] = 1;
   out_1832460529866288764[153] = 0;
   out_1832460529866288764[154] = 0;
   out_1832460529866288764[155] = 0;
   out_1832460529866288764[156] = 0;
   out_1832460529866288764[157] = 0;
   out_1832460529866288764[158] = 0;
   out_1832460529866288764[159] = 0;
   out_1832460529866288764[160] = 0;
   out_1832460529866288764[161] = 0;
   out_1832460529866288764[162] = 0;
   out_1832460529866288764[163] = 0;
   out_1832460529866288764[164] = 0;
   out_1832460529866288764[165] = 0;
   out_1832460529866288764[166] = 0;
   out_1832460529866288764[167] = 0;
   out_1832460529866288764[168] = 0;
   out_1832460529866288764[169] = 0;
   out_1832460529866288764[170] = 0;
   out_1832460529866288764[171] = 1;
   out_1832460529866288764[172] = 0;
   out_1832460529866288764[173] = 0;
   out_1832460529866288764[174] = 0;
   out_1832460529866288764[175] = 0;
   out_1832460529866288764[176] = 0;
   out_1832460529866288764[177] = 0;
   out_1832460529866288764[178] = 0;
   out_1832460529866288764[179] = 0;
   out_1832460529866288764[180] = 0;
   out_1832460529866288764[181] = 0;
   out_1832460529866288764[182] = 0;
   out_1832460529866288764[183] = 0;
   out_1832460529866288764[184] = 0;
   out_1832460529866288764[185] = 0;
   out_1832460529866288764[186] = 0;
   out_1832460529866288764[187] = 0;
   out_1832460529866288764[188] = 0;
   out_1832460529866288764[189] = 0;
   out_1832460529866288764[190] = 1;
   out_1832460529866288764[191] = 0;
   out_1832460529866288764[192] = 0;
   out_1832460529866288764[193] = 0;
   out_1832460529866288764[194] = 0;
   out_1832460529866288764[195] = 0;
   out_1832460529866288764[196] = 0;
   out_1832460529866288764[197] = 0;
   out_1832460529866288764[198] = 0;
   out_1832460529866288764[199] = 0;
   out_1832460529866288764[200] = 0;
   out_1832460529866288764[201] = 0;
   out_1832460529866288764[202] = 0;
   out_1832460529866288764[203] = 0;
   out_1832460529866288764[204] = 0;
   out_1832460529866288764[205] = 0;
   out_1832460529866288764[206] = 0;
   out_1832460529866288764[207] = 0;
   out_1832460529866288764[208] = 0;
   out_1832460529866288764[209] = 1;
   out_1832460529866288764[210] = 0;
   out_1832460529866288764[211] = 0;
   out_1832460529866288764[212] = 0;
   out_1832460529866288764[213] = 0;
   out_1832460529866288764[214] = 0;
   out_1832460529866288764[215] = 0;
   out_1832460529866288764[216] = 0;
   out_1832460529866288764[217] = 0;
   out_1832460529866288764[218] = 0;
   out_1832460529866288764[219] = 0;
   out_1832460529866288764[220] = 0;
   out_1832460529866288764[221] = 0;
   out_1832460529866288764[222] = 0;
   out_1832460529866288764[223] = 0;
   out_1832460529866288764[224] = 0;
   out_1832460529866288764[225] = 0;
   out_1832460529866288764[226] = 0;
   out_1832460529866288764[227] = 0;
   out_1832460529866288764[228] = 1;
   out_1832460529866288764[229] = 0;
   out_1832460529866288764[230] = 0;
   out_1832460529866288764[231] = 0;
   out_1832460529866288764[232] = 0;
   out_1832460529866288764[233] = 0;
   out_1832460529866288764[234] = 0;
   out_1832460529866288764[235] = 0;
   out_1832460529866288764[236] = 0;
   out_1832460529866288764[237] = 0;
   out_1832460529866288764[238] = 0;
   out_1832460529866288764[239] = 0;
   out_1832460529866288764[240] = 0;
   out_1832460529866288764[241] = 0;
   out_1832460529866288764[242] = 0;
   out_1832460529866288764[243] = 0;
   out_1832460529866288764[244] = 0;
   out_1832460529866288764[245] = 0;
   out_1832460529866288764[246] = 0;
   out_1832460529866288764[247] = 1;
   out_1832460529866288764[248] = 0;
   out_1832460529866288764[249] = 0;
   out_1832460529866288764[250] = 0;
   out_1832460529866288764[251] = 0;
   out_1832460529866288764[252] = 0;
   out_1832460529866288764[253] = 0;
   out_1832460529866288764[254] = 0;
   out_1832460529866288764[255] = 0;
   out_1832460529866288764[256] = 0;
   out_1832460529866288764[257] = 0;
   out_1832460529866288764[258] = 0;
   out_1832460529866288764[259] = 0;
   out_1832460529866288764[260] = 0;
   out_1832460529866288764[261] = 0;
   out_1832460529866288764[262] = 0;
   out_1832460529866288764[263] = 0;
   out_1832460529866288764[264] = 0;
   out_1832460529866288764[265] = 0;
   out_1832460529866288764[266] = 1;
   out_1832460529866288764[267] = 0;
   out_1832460529866288764[268] = 0;
   out_1832460529866288764[269] = 0;
   out_1832460529866288764[270] = 0;
   out_1832460529866288764[271] = 0;
   out_1832460529866288764[272] = 0;
   out_1832460529866288764[273] = 0;
   out_1832460529866288764[274] = 0;
   out_1832460529866288764[275] = 0;
   out_1832460529866288764[276] = 0;
   out_1832460529866288764[277] = 0;
   out_1832460529866288764[278] = 0;
   out_1832460529866288764[279] = 0;
   out_1832460529866288764[280] = 0;
   out_1832460529866288764[281] = 0;
   out_1832460529866288764[282] = 0;
   out_1832460529866288764[283] = 0;
   out_1832460529866288764[284] = 0;
   out_1832460529866288764[285] = 1;
   out_1832460529866288764[286] = 0;
   out_1832460529866288764[287] = 0;
   out_1832460529866288764[288] = 0;
   out_1832460529866288764[289] = 0;
   out_1832460529866288764[290] = 0;
   out_1832460529866288764[291] = 0;
   out_1832460529866288764[292] = 0;
   out_1832460529866288764[293] = 0;
   out_1832460529866288764[294] = 0;
   out_1832460529866288764[295] = 0;
   out_1832460529866288764[296] = 0;
   out_1832460529866288764[297] = 0;
   out_1832460529866288764[298] = 0;
   out_1832460529866288764[299] = 0;
   out_1832460529866288764[300] = 0;
   out_1832460529866288764[301] = 0;
   out_1832460529866288764[302] = 0;
   out_1832460529866288764[303] = 0;
   out_1832460529866288764[304] = 1;
   out_1832460529866288764[305] = 0;
   out_1832460529866288764[306] = 0;
   out_1832460529866288764[307] = 0;
   out_1832460529866288764[308] = 0;
   out_1832460529866288764[309] = 0;
   out_1832460529866288764[310] = 0;
   out_1832460529866288764[311] = 0;
   out_1832460529866288764[312] = 0;
   out_1832460529866288764[313] = 0;
   out_1832460529866288764[314] = 0;
   out_1832460529866288764[315] = 0;
   out_1832460529866288764[316] = 0;
   out_1832460529866288764[317] = 0;
   out_1832460529866288764[318] = 0;
   out_1832460529866288764[319] = 0;
   out_1832460529866288764[320] = 0;
   out_1832460529866288764[321] = 0;
   out_1832460529866288764[322] = 0;
   out_1832460529866288764[323] = 1;
}
void h_4(double *state, double *unused, double *out_8435592646284871896) {
   out_8435592646284871896[0] = state[6] + state[9];
   out_8435592646284871896[1] = state[7] + state[10];
   out_8435592646284871896[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_125696998038575637) {
   out_125696998038575637[0] = 0;
   out_125696998038575637[1] = 0;
   out_125696998038575637[2] = 0;
   out_125696998038575637[3] = 0;
   out_125696998038575637[4] = 0;
   out_125696998038575637[5] = 0;
   out_125696998038575637[6] = 1;
   out_125696998038575637[7] = 0;
   out_125696998038575637[8] = 0;
   out_125696998038575637[9] = 1;
   out_125696998038575637[10] = 0;
   out_125696998038575637[11] = 0;
   out_125696998038575637[12] = 0;
   out_125696998038575637[13] = 0;
   out_125696998038575637[14] = 0;
   out_125696998038575637[15] = 0;
   out_125696998038575637[16] = 0;
   out_125696998038575637[17] = 0;
   out_125696998038575637[18] = 0;
   out_125696998038575637[19] = 0;
   out_125696998038575637[20] = 0;
   out_125696998038575637[21] = 0;
   out_125696998038575637[22] = 0;
   out_125696998038575637[23] = 0;
   out_125696998038575637[24] = 0;
   out_125696998038575637[25] = 1;
   out_125696998038575637[26] = 0;
   out_125696998038575637[27] = 0;
   out_125696998038575637[28] = 1;
   out_125696998038575637[29] = 0;
   out_125696998038575637[30] = 0;
   out_125696998038575637[31] = 0;
   out_125696998038575637[32] = 0;
   out_125696998038575637[33] = 0;
   out_125696998038575637[34] = 0;
   out_125696998038575637[35] = 0;
   out_125696998038575637[36] = 0;
   out_125696998038575637[37] = 0;
   out_125696998038575637[38] = 0;
   out_125696998038575637[39] = 0;
   out_125696998038575637[40] = 0;
   out_125696998038575637[41] = 0;
   out_125696998038575637[42] = 0;
   out_125696998038575637[43] = 0;
   out_125696998038575637[44] = 1;
   out_125696998038575637[45] = 0;
   out_125696998038575637[46] = 0;
   out_125696998038575637[47] = 1;
   out_125696998038575637[48] = 0;
   out_125696998038575637[49] = 0;
   out_125696998038575637[50] = 0;
   out_125696998038575637[51] = 0;
   out_125696998038575637[52] = 0;
   out_125696998038575637[53] = 0;
}
void h_10(double *state, double *unused, double *out_2622306788926920947) {
   out_2622306788926920947[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_2622306788926920947[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_2622306788926920947[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_7677876995222185641) {
   out_7677876995222185641[0] = 0;
   out_7677876995222185641[1] = 9.8100000000000005*cos(state[1]);
   out_7677876995222185641[2] = 0;
   out_7677876995222185641[3] = 0;
   out_7677876995222185641[4] = -state[8];
   out_7677876995222185641[5] = state[7];
   out_7677876995222185641[6] = 0;
   out_7677876995222185641[7] = state[5];
   out_7677876995222185641[8] = -state[4];
   out_7677876995222185641[9] = 0;
   out_7677876995222185641[10] = 0;
   out_7677876995222185641[11] = 0;
   out_7677876995222185641[12] = 1;
   out_7677876995222185641[13] = 0;
   out_7677876995222185641[14] = 0;
   out_7677876995222185641[15] = 1;
   out_7677876995222185641[16] = 0;
   out_7677876995222185641[17] = 0;
   out_7677876995222185641[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_7677876995222185641[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_7677876995222185641[20] = 0;
   out_7677876995222185641[21] = state[8];
   out_7677876995222185641[22] = 0;
   out_7677876995222185641[23] = -state[6];
   out_7677876995222185641[24] = -state[5];
   out_7677876995222185641[25] = 0;
   out_7677876995222185641[26] = state[3];
   out_7677876995222185641[27] = 0;
   out_7677876995222185641[28] = 0;
   out_7677876995222185641[29] = 0;
   out_7677876995222185641[30] = 0;
   out_7677876995222185641[31] = 1;
   out_7677876995222185641[32] = 0;
   out_7677876995222185641[33] = 0;
   out_7677876995222185641[34] = 1;
   out_7677876995222185641[35] = 0;
   out_7677876995222185641[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_7677876995222185641[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_7677876995222185641[38] = 0;
   out_7677876995222185641[39] = -state[7];
   out_7677876995222185641[40] = state[6];
   out_7677876995222185641[41] = 0;
   out_7677876995222185641[42] = state[4];
   out_7677876995222185641[43] = -state[3];
   out_7677876995222185641[44] = 0;
   out_7677876995222185641[45] = 0;
   out_7677876995222185641[46] = 0;
   out_7677876995222185641[47] = 0;
   out_7677876995222185641[48] = 0;
   out_7677876995222185641[49] = 0;
   out_7677876995222185641[50] = 1;
   out_7677876995222185641[51] = 0;
   out_7677876995222185641[52] = 0;
   out_7677876995222185641[53] = 1;
}
void h_13(double *state, double *unused, double *out_4530751163487900856) {
   out_4530751163487900856[0] = state[3];
   out_4530751163487900856[1] = state[4];
   out_4530751163487900856[2] = state[5];
}
void H_13(double *state, double *unused, double *out_690298917720419741) {
   out_690298917720419741[0] = 0;
   out_690298917720419741[1] = 0;
   out_690298917720419741[2] = 0;
   out_690298917720419741[3] = 1;
   out_690298917720419741[4] = 0;
   out_690298917720419741[5] = 0;
   out_690298917720419741[6] = 0;
   out_690298917720419741[7] = 0;
   out_690298917720419741[8] = 0;
   out_690298917720419741[9] = 0;
   out_690298917720419741[10] = 0;
   out_690298917720419741[11] = 0;
   out_690298917720419741[12] = 0;
   out_690298917720419741[13] = 0;
   out_690298917720419741[14] = 0;
   out_690298917720419741[15] = 0;
   out_690298917720419741[16] = 0;
   out_690298917720419741[17] = 0;
   out_690298917720419741[18] = 0;
   out_690298917720419741[19] = 0;
   out_690298917720419741[20] = 0;
   out_690298917720419741[21] = 0;
   out_690298917720419741[22] = 1;
   out_690298917720419741[23] = 0;
   out_690298917720419741[24] = 0;
   out_690298917720419741[25] = 0;
   out_690298917720419741[26] = 0;
   out_690298917720419741[27] = 0;
   out_690298917720419741[28] = 0;
   out_690298917720419741[29] = 0;
   out_690298917720419741[30] = 0;
   out_690298917720419741[31] = 0;
   out_690298917720419741[32] = 0;
   out_690298917720419741[33] = 0;
   out_690298917720419741[34] = 0;
   out_690298917720419741[35] = 0;
   out_690298917720419741[36] = 0;
   out_690298917720419741[37] = 0;
   out_690298917720419741[38] = 0;
   out_690298917720419741[39] = 0;
   out_690298917720419741[40] = 0;
   out_690298917720419741[41] = 1;
   out_690298917720419741[42] = 0;
   out_690298917720419741[43] = 0;
   out_690298917720419741[44] = 0;
   out_690298917720419741[45] = 0;
   out_690298917720419741[46] = 0;
   out_690298917720419741[47] = 0;
   out_690298917720419741[48] = 0;
   out_690298917720419741[49] = 0;
   out_690298917720419741[50] = 0;
   out_690298917720419741[51] = 0;
   out_690298917720419741[52] = 0;
   out_690298917720419741[53] = 0;
}
void h_14(double *state, double *unused, double *out_3071822017147693088) {
   out_3071822017147693088[0] = state[6];
   out_3071822017147693088[1] = state[7];
   out_3071822017147693088[2] = state[8];
}
void H_14(double *state, double *unused, double *out_2957091434256796659) {
   out_2957091434256796659[0] = 0;
   out_2957091434256796659[1] = 0;
   out_2957091434256796659[2] = 0;
   out_2957091434256796659[3] = 0;
   out_2957091434256796659[4] = 0;
   out_2957091434256796659[5] = 0;
   out_2957091434256796659[6] = 1;
   out_2957091434256796659[7] = 0;
   out_2957091434256796659[8] = 0;
   out_2957091434256796659[9] = 0;
   out_2957091434256796659[10] = 0;
   out_2957091434256796659[11] = 0;
   out_2957091434256796659[12] = 0;
   out_2957091434256796659[13] = 0;
   out_2957091434256796659[14] = 0;
   out_2957091434256796659[15] = 0;
   out_2957091434256796659[16] = 0;
   out_2957091434256796659[17] = 0;
   out_2957091434256796659[18] = 0;
   out_2957091434256796659[19] = 0;
   out_2957091434256796659[20] = 0;
   out_2957091434256796659[21] = 0;
   out_2957091434256796659[22] = 0;
   out_2957091434256796659[23] = 0;
   out_2957091434256796659[24] = 0;
   out_2957091434256796659[25] = 1;
   out_2957091434256796659[26] = 0;
   out_2957091434256796659[27] = 0;
   out_2957091434256796659[28] = 0;
   out_2957091434256796659[29] = 0;
   out_2957091434256796659[30] = 0;
   out_2957091434256796659[31] = 0;
   out_2957091434256796659[32] = 0;
   out_2957091434256796659[33] = 0;
   out_2957091434256796659[34] = 0;
   out_2957091434256796659[35] = 0;
   out_2957091434256796659[36] = 0;
   out_2957091434256796659[37] = 0;
   out_2957091434256796659[38] = 0;
   out_2957091434256796659[39] = 0;
   out_2957091434256796659[40] = 0;
   out_2957091434256796659[41] = 0;
   out_2957091434256796659[42] = 0;
   out_2957091434256796659[43] = 0;
   out_2957091434256796659[44] = 1;
   out_2957091434256796659[45] = 0;
   out_2957091434256796659[46] = 0;
   out_2957091434256796659[47] = 0;
   out_2957091434256796659[48] = 0;
   out_2957091434256796659[49] = 0;
   out_2957091434256796659[50] = 0;
   out_2957091434256796659[51] = 0;
   out_2957091434256796659[52] = 0;
   out_2957091434256796659[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_7941541668268049019) {
  err_fun(nom_x, delta_x, out_7941541668268049019);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1965527658174404914) {
  inv_err_fun(nom_x, true_x, out_1965527658174404914);
}
void pose_H_mod_fun(double *state, double *out_3326106899140045661) {
  H_mod_fun(state, out_3326106899140045661);
}
void pose_f_fun(double *state, double dt, double *out_853816981602312558) {
  f_fun(state,  dt, out_853816981602312558);
}
void pose_F_fun(double *state, double dt, double *out_1832460529866288764) {
  F_fun(state,  dt, out_1832460529866288764);
}
void pose_h_4(double *state, double *unused, double *out_8435592646284871896) {
  h_4(state, unused, out_8435592646284871896);
}
void pose_H_4(double *state, double *unused, double *out_125696998038575637) {
  H_4(state, unused, out_125696998038575637);
}
void pose_h_10(double *state, double *unused, double *out_2622306788926920947) {
  h_10(state, unused, out_2622306788926920947);
}
void pose_H_10(double *state, double *unused, double *out_7677876995222185641) {
  H_10(state, unused, out_7677876995222185641);
}
void pose_h_13(double *state, double *unused, double *out_4530751163487900856) {
  h_13(state, unused, out_4530751163487900856);
}
void pose_H_13(double *state, double *unused, double *out_690298917720419741) {
  H_13(state, unused, out_690298917720419741);
}
void pose_h_14(double *state, double *unused, double *out_3071822017147693088) {
  h_14(state, unused, out_3071822017147693088);
}
void pose_H_14(double *state, double *unused, double *out_2957091434256796659) {
  H_14(state, unused, out_2957091434256796659);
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
