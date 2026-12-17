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
void err_fun(double *nom_x, double *delta_x, double *out_4075719161953238695) {
   out_4075719161953238695[0] = delta_x[0] + nom_x[0];
   out_4075719161953238695[1] = delta_x[1] + nom_x[1];
   out_4075719161953238695[2] = delta_x[2] + nom_x[2];
   out_4075719161953238695[3] = delta_x[3] + nom_x[3];
   out_4075719161953238695[4] = delta_x[4] + nom_x[4];
   out_4075719161953238695[5] = delta_x[5] + nom_x[5];
   out_4075719161953238695[6] = delta_x[6] + nom_x[6];
   out_4075719161953238695[7] = delta_x[7] + nom_x[7];
   out_4075719161953238695[8] = delta_x[8] + nom_x[8];
   out_4075719161953238695[9] = delta_x[9] + nom_x[9];
   out_4075719161953238695[10] = delta_x[10] + nom_x[10];
   out_4075719161953238695[11] = delta_x[11] + nom_x[11];
   out_4075719161953238695[12] = delta_x[12] + nom_x[12];
   out_4075719161953238695[13] = delta_x[13] + nom_x[13];
   out_4075719161953238695[14] = delta_x[14] + nom_x[14];
   out_4075719161953238695[15] = delta_x[15] + nom_x[15];
   out_4075719161953238695[16] = delta_x[16] + nom_x[16];
   out_4075719161953238695[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_1168146556994823383) {
   out_1168146556994823383[0] = -nom_x[0] + true_x[0];
   out_1168146556994823383[1] = -nom_x[1] + true_x[1];
   out_1168146556994823383[2] = -nom_x[2] + true_x[2];
   out_1168146556994823383[3] = -nom_x[3] + true_x[3];
   out_1168146556994823383[4] = -nom_x[4] + true_x[4];
   out_1168146556994823383[5] = -nom_x[5] + true_x[5];
   out_1168146556994823383[6] = -nom_x[6] + true_x[6];
   out_1168146556994823383[7] = -nom_x[7] + true_x[7];
   out_1168146556994823383[8] = -nom_x[8] + true_x[8];
   out_1168146556994823383[9] = -nom_x[9] + true_x[9];
   out_1168146556994823383[10] = -nom_x[10] + true_x[10];
   out_1168146556994823383[11] = -nom_x[11] + true_x[11];
   out_1168146556994823383[12] = -nom_x[12] + true_x[12];
   out_1168146556994823383[13] = -nom_x[13] + true_x[13];
   out_1168146556994823383[14] = -nom_x[14] + true_x[14];
   out_1168146556994823383[15] = -nom_x[15] + true_x[15];
   out_1168146556994823383[16] = -nom_x[16] + true_x[16];
   out_1168146556994823383[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_7977514511361665561) {
   out_7977514511361665561[0] = 1.0;
   out_7977514511361665561[1] = 0.0;
   out_7977514511361665561[2] = 0.0;
   out_7977514511361665561[3] = 0.0;
   out_7977514511361665561[4] = 0.0;
   out_7977514511361665561[5] = 0.0;
   out_7977514511361665561[6] = 0.0;
   out_7977514511361665561[7] = 0.0;
   out_7977514511361665561[8] = 0.0;
   out_7977514511361665561[9] = 0.0;
   out_7977514511361665561[10] = 0.0;
   out_7977514511361665561[11] = 0.0;
   out_7977514511361665561[12] = 0.0;
   out_7977514511361665561[13] = 0.0;
   out_7977514511361665561[14] = 0.0;
   out_7977514511361665561[15] = 0.0;
   out_7977514511361665561[16] = 0.0;
   out_7977514511361665561[17] = 0.0;
   out_7977514511361665561[18] = 0.0;
   out_7977514511361665561[19] = 1.0;
   out_7977514511361665561[20] = 0.0;
   out_7977514511361665561[21] = 0.0;
   out_7977514511361665561[22] = 0.0;
   out_7977514511361665561[23] = 0.0;
   out_7977514511361665561[24] = 0.0;
   out_7977514511361665561[25] = 0.0;
   out_7977514511361665561[26] = 0.0;
   out_7977514511361665561[27] = 0.0;
   out_7977514511361665561[28] = 0.0;
   out_7977514511361665561[29] = 0.0;
   out_7977514511361665561[30] = 0.0;
   out_7977514511361665561[31] = 0.0;
   out_7977514511361665561[32] = 0.0;
   out_7977514511361665561[33] = 0.0;
   out_7977514511361665561[34] = 0.0;
   out_7977514511361665561[35] = 0.0;
   out_7977514511361665561[36] = 0.0;
   out_7977514511361665561[37] = 0.0;
   out_7977514511361665561[38] = 1.0;
   out_7977514511361665561[39] = 0.0;
   out_7977514511361665561[40] = 0.0;
   out_7977514511361665561[41] = 0.0;
   out_7977514511361665561[42] = 0.0;
   out_7977514511361665561[43] = 0.0;
   out_7977514511361665561[44] = 0.0;
   out_7977514511361665561[45] = 0.0;
   out_7977514511361665561[46] = 0.0;
   out_7977514511361665561[47] = 0.0;
   out_7977514511361665561[48] = 0.0;
   out_7977514511361665561[49] = 0.0;
   out_7977514511361665561[50] = 0.0;
   out_7977514511361665561[51] = 0.0;
   out_7977514511361665561[52] = 0.0;
   out_7977514511361665561[53] = 0.0;
   out_7977514511361665561[54] = 0.0;
   out_7977514511361665561[55] = 0.0;
   out_7977514511361665561[56] = 0.0;
   out_7977514511361665561[57] = 1.0;
   out_7977514511361665561[58] = 0.0;
   out_7977514511361665561[59] = 0.0;
   out_7977514511361665561[60] = 0.0;
   out_7977514511361665561[61] = 0.0;
   out_7977514511361665561[62] = 0.0;
   out_7977514511361665561[63] = 0.0;
   out_7977514511361665561[64] = 0.0;
   out_7977514511361665561[65] = 0.0;
   out_7977514511361665561[66] = 0.0;
   out_7977514511361665561[67] = 0.0;
   out_7977514511361665561[68] = 0.0;
   out_7977514511361665561[69] = 0.0;
   out_7977514511361665561[70] = 0.0;
   out_7977514511361665561[71] = 0.0;
   out_7977514511361665561[72] = 0.0;
   out_7977514511361665561[73] = 0.0;
   out_7977514511361665561[74] = 0.0;
   out_7977514511361665561[75] = 0.0;
   out_7977514511361665561[76] = 1.0;
   out_7977514511361665561[77] = 0.0;
   out_7977514511361665561[78] = 0.0;
   out_7977514511361665561[79] = 0.0;
   out_7977514511361665561[80] = 0.0;
   out_7977514511361665561[81] = 0.0;
   out_7977514511361665561[82] = 0.0;
   out_7977514511361665561[83] = 0.0;
   out_7977514511361665561[84] = 0.0;
   out_7977514511361665561[85] = 0.0;
   out_7977514511361665561[86] = 0.0;
   out_7977514511361665561[87] = 0.0;
   out_7977514511361665561[88] = 0.0;
   out_7977514511361665561[89] = 0.0;
   out_7977514511361665561[90] = 0.0;
   out_7977514511361665561[91] = 0.0;
   out_7977514511361665561[92] = 0.0;
   out_7977514511361665561[93] = 0.0;
   out_7977514511361665561[94] = 0.0;
   out_7977514511361665561[95] = 1.0;
   out_7977514511361665561[96] = 0.0;
   out_7977514511361665561[97] = 0.0;
   out_7977514511361665561[98] = 0.0;
   out_7977514511361665561[99] = 0.0;
   out_7977514511361665561[100] = 0.0;
   out_7977514511361665561[101] = 0.0;
   out_7977514511361665561[102] = 0.0;
   out_7977514511361665561[103] = 0.0;
   out_7977514511361665561[104] = 0.0;
   out_7977514511361665561[105] = 0.0;
   out_7977514511361665561[106] = 0.0;
   out_7977514511361665561[107] = 0.0;
   out_7977514511361665561[108] = 0.0;
   out_7977514511361665561[109] = 0.0;
   out_7977514511361665561[110] = 0.0;
   out_7977514511361665561[111] = 0.0;
   out_7977514511361665561[112] = 0.0;
   out_7977514511361665561[113] = 0.0;
   out_7977514511361665561[114] = 1.0;
   out_7977514511361665561[115] = 0.0;
   out_7977514511361665561[116] = 0.0;
   out_7977514511361665561[117] = 0.0;
   out_7977514511361665561[118] = 0.0;
   out_7977514511361665561[119] = 0.0;
   out_7977514511361665561[120] = 0.0;
   out_7977514511361665561[121] = 0.0;
   out_7977514511361665561[122] = 0.0;
   out_7977514511361665561[123] = 0.0;
   out_7977514511361665561[124] = 0.0;
   out_7977514511361665561[125] = 0.0;
   out_7977514511361665561[126] = 0.0;
   out_7977514511361665561[127] = 0.0;
   out_7977514511361665561[128] = 0.0;
   out_7977514511361665561[129] = 0.0;
   out_7977514511361665561[130] = 0.0;
   out_7977514511361665561[131] = 0.0;
   out_7977514511361665561[132] = 0.0;
   out_7977514511361665561[133] = 1.0;
   out_7977514511361665561[134] = 0.0;
   out_7977514511361665561[135] = 0.0;
   out_7977514511361665561[136] = 0.0;
   out_7977514511361665561[137] = 0.0;
   out_7977514511361665561[138] = 0.0;
   out_7977514511361665561[139] = 0.0;
   out_7977514511361665561[140] = 0.0;
   out_7977514511361665561[141] = 0.0;
   out_7977514511361665561[142] = 0.0;
   out_7977514511361665561[143] = 0.0;
   out_7977514511361665561[144] = 0.0;
   out_7977514511361665561[145] = 0.0;
   out_7977514511361665561[146] = 0.0;
   out_7977514511361665561[147] = 0.0;
   out_7977514511361665561[148] = 0.0;
   out_7977514511361665561[149] = 0.0;
   out_7977514511361665561[150] = 0.0;
   out_7977514511361665561[151] = 0.0;
   out_7977514511361665561[152] = 1.0;
   out_7977514511361665561[153] = 0.0;
   out_7977514511361665561[154] = 0.0;
   out_7977514511361665561[155] = 0.0;
   out_7977514511361665561[156] = 0.0;
   out_7977514511361665561[157] = 0.0;
   out_7977514511361665561[158] = 0.0;
   out_7977514511361665561[159] = 0.0;
   out_7977514511361665561[160] = 0.0;
   out_7977514511361665561[161] = 0.0;
   out_7977514511361665561[162] = 0.0;
   out_7977514511361665561[163] = 0.0;
   out_7977514511361665561[164] = 0.0;
   out_7977514511361665561[165] = 0.0;
   out_7977514511361665561[166] = 0.0;
   out_7977514511361665561[167] = 0.0;
   out_7977514511361665561[168] = 0.0;
   out_7977514511361665561[169] = 0.0;
   out_7977514511361665561[170] = 0.0;
   out_7977514511361665561[171] = 1.0;
   out_7977514511361665561[172] = 0.0;
   out_7977514511361665561[173] = 0.0;
   out_7977514511361665561[174] = 0.0;
   out_7977514511361665561[175] = 0.0;
   out_7977514511361665561[176] = 0.0;
   out_7977514511361665561[177] = 0.0;
   out_7977514511361665561[178] = 0.0;
   out_7977514511361665561[179] = 0.0;
   out_7977514511361665561[180] = 0.0;
   out_7977514511361665561[181] = 0.0;
   out_7977514511361665561[182] = 0.0;
   out_7977514511361665561[183] = 0.0;
   out_7977514511361665561[184] = 0.0;
   out_7977514511361665561[185] = 0.0;
   out_7977514511361665561[186] = 0.0;
   out_7977514511361665561[187] = 0.0;
   out_7977514511361665561[188] = 0.0;
   out_7977514511361665561[189] = 0.0;
   out_7977514511361665561[190] = 1.0;
   out_7977514511361665561[191] = 0.0;
   out_7977514511361665561[192] = 0.0;
   out_7977514511361665561[193] = 0.0;
   out_7977514511361665561[194] = 0.0;
   out_7977514511361665561[195] = 0.0;
   out_7977514511361665561[196] = 0.0;
   out_7977514511361665561[197] = 0.0;
   out_7977514511361665561[198] = 0.0;
   out_7977514511361665561[199] = 0.0;
   out_7977514511361665561[200] = 0.0;
   out_7977514511361665561[201] = 0.0;
   out_7977514511361665561[202] = 0.0;
   out_7977514511361665561[203] = 0.0;
   out_7977514511361665561[204] = 0.0;
   out_7977514511361665561[205] = 0.0;
   out_7977514511361665561[206] = 0.0;
   out_7977514511361665561[207] = 0.0;
   out_7977514511361665561[208] = 0.0;
   out_7977514511361665561[209] = 1.0;
   out_7977514511361665561[210] = 0.0;
   out_7977514511361665561[211] = 0.0;
   out_7977514511361665561[212] = 0.0;
   out_7977514511361665561[213] = 0.0;
   out_7977514511361665561[214] = 0.0;
   out_7977514511361665561[215] = 0.0;
   out_7977514511361665561[216] = 0.0;
   out_7977514511361665561[217] = 0.0;
   out_7977514511361665561[218] = 0.0;
   out_7977514511361665561[219] = 0.0;
   out_7977514511361665561[220] = 0.0;
   out_7977514511361665561[221] = 0.0;
   out_7977514511361665561[222] = 0.0;
   out_7977514511361665561[223] = 0.0;
   out_7977514511361665561[224] = 0.0;
   out_7977514511361665561[225] = 0.0;
   out_7977514511361665561[226] = 0.0;
   out_7977514511361665561[227] = 0.0;
   out_7977514511361665561[228] = 1.0;
   out_7977514511361665561[229] = 0.0;
   out_7977514511361665561[230] = 0.0;
   out_7977514511361665561[231] = 0.0;
   out_7977514511361665561[232] = 0.0;
   out_7977514511361665561[233] = 0.0;
   out_7977514511361665561[234] = 0.0;
   out_7977514511361665561[235] = 0.0;
   out_7977514511361665561[236] = 0.0;
   out_7977514511361665561[237] = 0.0;
   out_7977514511361665561[238] = 0.0;
   out_7977514511361665561[239] = 0.0;
   out_7977514511361665561[240] = 0.0;
   out_7977514511361665561[241] = 0.0;
   out_7977514511361665561[242] = 0.0;
   out_7977514511361665561[243] = 0.0;
   out_7977514511361665561[244] = 0.0;
   out_7977514511361665561[245] = 0.0;
   out_7977514511361665561[246] = 0.0;
   out_7977514511361665561[247] = 1.0;
   out_7977514511361665561[248] = 0.0;
   out_7977514511361665561[249] = 0.0;
   out_7977514511361665561[250] = 0.0;
   out_7977514511361665561[251] = 0.0;
   out_7977514511361665561[252] = 0.0;
   out_7977514511361665561[253] = 0.0;
   out_7977514511361665561[254] = 0.0;
   out_7977514511361665561[255] = 0.0;
   out_7977514511361665561[256] = 0.0;
   out_7977514511361665561[257] = 0.0;
   out_7977514511361665561[258] = 0.0;
   out_7977514511361665561[259] = 0.0;
   out_7977514511361665561[260] = 0.0;
   out_7977514511361665561[261] = 0.0;
   out_7977514511361665561[262] = 0.0;
   out_7977514511361665561[263] = 0.0;
   out_7977514511361665561[264] = 0.0;
   out_7977514511361665561[265] = 0.0;
   out_7977514511361665561[266] = 1.0;
   out_7977514511361665561[267] = 0.0;
   out_7977514511361665561[268] = 0.0;
   out_7977514511361665561[269] = 0.0;
   out_7977514511361665561[270] = 0.0;
   out_7977514511361665561[271] = 0.0;
   out_7977514511361665561[272] = 0.0;
   out_7977514511361665561[273] = 0.0;
   out_7977514511361665561[274] = 0.0;
   out_7977514511361665561[275] = 0.0;
   out_7977514511361665561[276] = 0.0;
   out_7977514511361665561[277] = 0.0;
   out_7977514511361665561[278] = 0.0;
   out_7977514511361665561[279] = 0.0;
   out_7977514511361665561[280] = 0.0;
   out_7977514511361665561[281] = 0.0;
   out_7977514511361665561[282] = 0.0;
   out_7977514511361665561[283] = 0.0;
   out_7977514511361665561[284] = 0.0;
   out_7977514511361665561[285] = 1.0;
   out_7977514511361665561[286] = 0.0;
   out_7977514511361665561[287] = 0.0;
   out_7977514511361665561[288] = 0.0;
   out_7977514511361665561[289] = 0.0;
   out_7977514511361665561[290] = 0.0;
   out_7977514511361665561[291] = 0.0;
   out_7977514511361665561[292] = 0.0;
   out_7977514511361665561[293] = 0.0;
   out_7977514511361665561[294] = 0.0;
   out_7977514511361665561[295] = 0.0;
   out_7977514511361665561[296] = 0.0;
   out_7977514511361665561[297] = 0.0;
   out_7977514511361665561[298] = 0.0;
   out_7977514511361665561[299] = 0.0;
   out_7977514511361665561[300] = 0.0;
   out_7977514511361665561[301] = 0.0;
   out_7977514511361665561[302] = 0.0;
   out_7977514511361665561[303] = 0.0;
   out_7977514511361665561[304] = 1.0;
   out_7977514511361665561[305] = 0.0;
   out_7977514511361665561[306] = 0.0;
   out_7977514511361665561[307] = 0.0;
   out_7977514511361665561[308] = 0.0;
   out_7977514511361665561[309] = 0.0;
   out_7977514511361665561[310] = 0.0;
   out_7977514511361665561[311] = 0.0;
   out_7977514511361665561[312] = 0.0;
   out_7977514511361665561[313] = 0.0;
   out_7977514511361665561[314] = 0.0;
   out_7977514511361665561[315] = 0.0;
   out_7977514511361665561[316] = 0.0;
   out_7977514511361665561[317] = 0.0;
   out_7977514511361665561[318] = 0.0;
   out_7977514511361665561[319] = 0.0;
   out_7977514511361665561[320] = 0.0;
   out_7977514511361665561[321] = 0.0;
   out_7977514511361665561[322] = 0.0;
   out_7977514511361665561[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_4224200867249150846) {
   out_4224200867249150846[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_4224200867249150846[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_4224200867249150846[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_4224200867249150846[3] = dt*state[12] + state[3];
   out_4224200867249150846[4] = dt*state[13] + state[4];
   out_4224200867249150846[5] = dt*state[14] + state[5];
   out_4224200867249150846[6] = state[6];
   out_4224200867249150846[7] = state[7];
   out_4224200867249150846[8] = state[8];
   out_4224200867249150846[9] = state[9];
   out_4224200867249150846[10] = state[10];
   out_4224200867249150846[11] = state[11];
   out_4224200867249150846[12] = state[12];
   out_4224200867249150846[13] = state[13];
   out_4224200867249150846[14] = state[14];
   out_4224200867249150846[15] = state[15];
   out_4224200867249150846[16] = state[16];
   out_4224200867249150846[17] = state[17];
}
void F_fun(double *state, double dt, double *out_8124863195477113121) {
   out_8124863195477113121[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8124863195477113121[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8124863195477113121[2] = 0;
   out_8124863195477113121[3] = 0;
   out_8124863195477113121[4] = 0;
   out_8124863195477113121[5] = 0;
   out_8124863195477113121[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8124863195477113121[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8124863195477113121[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8124863195477113121[9] = 0;
   out_8124863195477113121[10] = 0;
   out_8124863195477113121[11] = 0;
   out_8124863195477113121[12] = 0;
   out_8124863195477113121[13] = 0;
   out_8124863195477113121[14] = 0;
   out_8124863195477113121[15] = 0;
   out_8124863195477113121[16] = 0;
   out_8124863195477113121[17] = 0;
   out_8124863195477113121[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8124863195477113121[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8124863195477113121[20] = 0;
   out_8124863195477113121[21] = 0;
   out_8124863195477113121[22] = 0;
   out_8124863195477113121[23] = 0;
   out_8124863195477113121[24] = 0;
   out_8124863195477113121[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8124863195477113121[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8124863195477113121[27] = 0;
   out_8124863195477113121[28] = 0;
   out_8124863195477113121[29] = 0;
   out_8124863195477113121[30] = 0;
   out_8124863195477113121[31] = 0;
   out_8124863195477113121[32] = 0;
   out_8124863195477113121[33] = 0;
   out_8124863195477113121[34] = 0;
   out_8124863195477113121[35] = 0;
   out_8124863195477113121[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8124863195477113121[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8124863195477113121[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8124863195477113121[39] = 0;
   out_8124863195477113121[40] = 0;
   out_8124863195477113121[41] = 0;
   out_8124863195477113121[42] = 0;
   out_8124863195477113121[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8124863195477113121[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8124863195477113121[45] = 0;
   out_8124863195477113121[46] = 0;
   out_8124863195477113121[47] = 0;
   out_8124863195477113121[48] = 0;
   out_8124863195477113121[49] = 0;
   out_8124863195477113121[50] = 0;
   out_8124863195477113121[51] = 0;
   out_8124863195477113121[52] = 0;
   out_8124863195477113121[53] = 0;
   out_8124863195477113121[54] = 0;
   out_8124863195477113121[55] = 0;
   out_8124863195477113121[56] = 0;
   out_8124863195477113121[57] = 1;
   out_8124863195477113121[58] = 0;
   out_8124863195477113121[59] = 0;
   out_8124863195477113121[60] = 0;
   out_8124863195477113121[61] = 0;
   out_8124863195477113121[62] = 0;
   out_8124863195477113121[63] = 0;
   out_8124863195477113121[64] = 0;
   out_8124863195477113121[65] = 0;
   out_8124863195477113121[66] = dt;
   out_8124863195477113121[67] = 0;
   out_8124863195477113121[68] = 0;
   out_8124863195477113121[69] = 0;
   out_8124863195477113121[70] = 0;
   out_8124863195477113121[71] = 0;
   out_8124863195477113121[72] = 0;
   out_8124863195477113121[73] = 0;
   out_8124863195477113121[74] = 0;
   out_8124863195477113121[75] = 0;
   out_8124863195477113121[76] = 1;
   out_8124863195477113121[77] = 0;
   out_8124863195477113121[78] = 0;
   out_8124863195477113121[79] = 0;
   out_8124863195477113121[80] = 0;
   out_8124863195477113121[81] = 0;
   out_8124863195477113121[82] = 0;
   out_8124863195477113121[83] = 0;
   out_8124863195477113121[84] = 0;
   out_8124863195477113121[85] = dt;
   out_8124863195477113121[86] = 0;
   out_8124863195477113121[87] = 0;
   out_8124863195477113121[88] = 0;
   out_8124863195477113121[89] = 0;
   out_8124863195477113121[90] = 0;
   out_8124863195477113121[91] = 0;
   out_8124863195477113121[92] = 0;
   out_8124863195477113121[93] = 0;
   out_8124863195477113121[94] = 0;
   out_8124863195477113121[95] = 1;
   out_8124863195477113121[96] = 0;
   out_8124863195477113121[97] = 0;
   out_8124863195477113121[98] = 0;
   out_8124863195477113121[99] = 0;
   out_8124863195477113121[100] = 0;
   out_8124863195477113121[101] = 0;
   out_8124863195477113121[102] = 0;
   out_8124863195477113121[103] = 0;
   out_8124863195477113121[104] = dt;
   out_8124863195477113121[105] = 0;
   out_8124863195477113121[106] = 0;
   out_8124863195477113121[107] = 0;
   out_8124863195477113121[108] = 0;
   out_8124863195477113121[109] = 0;
   out_8124863195477113121[110] = 0;
   out_8124863195477113121[111] = 0;
   out_8124863195477113121[112] = 0;
   out_8124863195477113121[113] = 0;
   out_8124863195477113121[114] = 1;
   out_8124863195477113121[115] = 0;
   out_8124863195477113121[116] = 0;
   out_8124863195477113121[117] = 0;
   out_8124863195477113121[118] = 0;
   out_8124863195477113121[119] = 0;
   out_8124863195477113121[120] = 0;
   out_8124863195477113121[121] = 0;
   out_8124863195477113121[122] = 0;
   out_8124863195477113121[123] = 0;
   out_8124863195477113121[124] = 0;
   out_8124863195477113121[125] = 0;
   out_8124863195477113121[126] = 0;
   out_8124863195477113121[127] = 0;
   out_8124863195477113121[128] = 0;
   out_8124863195477113121[129] = 0;
   out_8124863195477113121[130] = 0;
   out_8124863195477113121[131] = 0;
   out_8124863195477113121[132] = 0;
   out_8124863195477113121[133] = 1;
   out_8124863195477113121[134] = 0;
   out_8124863195477113121[135] = 0;
   out_8124863195477113121[136] = 0;
   out_8124863195477113121[137] = 0;
   out_8124863195477113121[138] = 0;
   out_8124863195477113121[139] = 0;
   out_8124863195477113121[140] = 0;
   out_8124863195477113121[141] = 0;
   out_8124863195477113121[142] = 0;
   out_8124863195477113121[143] = 0;
   out_8124863195477113121[144] = 0;
   out_8124863195477113121[145] = 0;
   out_8124863195477113121[146] = 0;
   out_8124863195477113121[147] = 0;
   out_8124863195477113121[148] = 0;
   out_8124863195477113121[149] = 0;
   out_8124863195477113121[150] = 0;
   out_8124863195477113121[151] = 0;
   out_8124863195477113121[152] = 1;
   out_8124863195477113121[153] = 0;
   out_8124863195477113121[154] = 0;
   out_8124863195477113121[155] = 0;
   out_8124863195477113121[156] = 0;
   out_8124863195477113121[157] = 0;
   out_8124863195477113121[158] = 0;
   out_8124863195477113121[159] = 0;
   out_8124863195477113121[160] = 0;
   out_8124863195477113121[161] = 0;
   out_8124863195477113121[162] = 0;
   out_8124863195477113121[163] = 0;
   out_8124863195477113121[164] = 0;
   out_8124863195477113121[165] = 0;
   out_8124863195477113121[166] = 0;
   out_8124863195477113121[167] = 0;
   out_8124863195477113121[168] = 0;
   out_8124863195477113121[169] = 0;
   out_8124863195477113121[170] = 0;
   out_8124863195477113121[171] = 1;
   out_8124863195477113121[172] = 0;
   out_8124863195477113121[173] = 0;
   out_8124863195477113121[174] = 0;
   out_8124863195477113121[175] = 0;
   out_8124863195477113121[176] = 0;
   out_8124863195477113121[177] = 0;
   out_8124863195477113121[178] = 0;
   out_8124863195477113121[179] = 0;
   out_8124863195477113121[180] = 0;
   out_8124863195477113121[181] = 0;
   out_8124863195477113121[182] = 0;
   out_8124863195477113121[183] = 0;
   out_8124863195477113121[184] = 0;
   out_8124863195477113121[185] = 0;
   out_8124863195477113121[186] = 0;
   out_8124863195477113121[187] = 0;
   out_8124863195477113121[188] = 0;
   out_8124863195477113121[189] = 0;
   out_8124863195477113121[190] = 1;
   out_8124863195477113121[191] = 0;
   out_8124863195477113121[192] = 0;
   out_8124863195477113121[193] = 0;
   out_8124863195477113121[194] = 0;
   out_8124863195477113121[195] = 0;
   out_8124863195477113121[196] = 0;
   out_8124863195477113121[197] = 0;
   out_8124863195477113121[198] = 0;
   out_8124863195477113121[199] = 0;
   out_8124863195477113121[200] = 0;
   out_8124863195477113121[201] = 0;
   out_8124863195477113121[202] = 0;
   out_8124863195477113121[203] = 0;
   out_8124863195477113121[204] = 0;
   out_8124863195477113121[205] = 0;
   out_8124863195477113121[206] = 0;
   out_8124863195477113121[207] = 0;
   out_8124863195477113121[208] = 0;
   out_8124863195477113121[209] = 1;
   out_8124863195477113121[210] = 0;
   out_8124863195477113121[211] = 0;
   out_8124863195477113121[212] = 0;
   out_8124863195477113121[213] = 0;
   out_8124863195477113121[214] = 0;
   out_8124863195477113121[215] = 0;
   out_8124863195477113121[216] = 0;
   out_8124863195477113121[217] = 0;
   out_8124863195477113121[218] = 0;
   out_8124863195477113121[219] = 0;
   out_8124863195477113121[220] = 0;
   out_8124863195477113121[221] = 0;
   out_8124863195477113121[222] = 0;
   out_8124863195477113121[223] = 0;
   out_8124863195477113121[224] = 0;
   out_8124863195477113121[225] = 0;
   out_8124863195477113121[226] = 0;
   out_8124863195477113121[227] = 0;
   out_8124863195477113121[228] = 1;
   out_8124863195477113121[229] = 0;
   out_8124863195477113121[230] = 0;
   out_8124863195477113121[231] = 0;
   out_8124863195477113121[232] = 0;
   out_8124863195477113121[233] = 0;
   out_8124863195477113121[234] = 0;
   out_8124863195477113121[235] = 0;
   out_8124863195477113121[236] = 0;
   out_8124863195477113121[237] = 0;
   out_8124863195477113121[238] = 0;
   out_8124863195477113121[239] = 0;
   out_8124863195477113121[240] = 0;
   out_8124863195477113121[241] = 0;
   out_8124863195477113121[242] = 0;
   out_8124863195477113121[243] = 0;
   out_8124863195477113121[244] = 0;
   out_8124863195477113121[245] = 0;
   out_8124863195477113121[246] = 0;
   out_8124863195477113121[247] = 1;
   out_8124863195477113121[248] = 0;
   out_8124863195477113121[249] = 0;
   out_8124863195477113121[250] = 0;
   out_8124863195477113121[251] = 0;
   out_8124863195477113121[252] = 0;
   out_8124863195477113121[253] = 0;
   out_8124863195477113121[254] = 0;
   out_8124863195477113121[255] = 0;
   out_8124863195477113121[256] = 0;
   out_8124863195477113121[257] = 0;
   out_8124863195477113121[258] = 0;
   out_8124863195477113121[259] = 0;
   out_8124863195477113121[260] = 0;
   out_8124863195477113121[261] = 0;
   out_8124863195477113121[262] = 0;
   out_8124863195477113121[263] = 0;
   out_8124863195477113121[264] = 0;
   out_8124863195477113121[265] = 0;
   out_8124863195477113121[266] = 1;
   out_8124863195477113121[267] = 0;
   out_8124863195477113121[268] = 0;
   out_8124863195477113121[269] = 0;
   out_8124863195477113121[270] = 0;
   out_8124863195477113121[271] = 0;
   out_8124863195477113121[272] = 0;
   out_8124863195477113121[273] = 0;
   out_8124863195477113121[274] = 0;
   out_8124863195477113121[275] = 0;
   out_8124863195477113121[276] = 0;
   out_8124863195477113121[277] = 0;
   out_8124863195477113121[278] = 0;
   out_8124863195477113121[279] = 0;
   out_8124863195477113121[280] = 0;
   out_8124863195477113121[281] = 0;
   out_8124863195477113121[282] = 0;
   out_8124863195477113121[283] = 0;
   out_8124863195477113121[284] = 0;
   out_8124863195477113121[285] = 1;
   out_8124863195477113121[286] = 0;
   out_8124863195477113121[287] = 0;
   out_8124863195477113121[288] = 0;
   out_8124863195477113121[289] = 0;
   out_8124863195477113121[290] = 0;
   out_8124863195477113121[291] = 0;
   out_8124863195477113121[292] = 0;
   out_8124863195477113121[293] = 0;
   out_8124863195477113121[294] = 0;
   out_8124863195477113121[295] = 0;
   out_8124863195477113121[296] = 0;
   out_8124863195477113121[297] = 0;
   out_8124863195477113121[298] = 0;
   out_8124863195477113121[299] = 0;
   out_8124863195477113121[300] = 0;
   out_8124863195477113121[301] = 0;
   out_8124863195477113121[302] = 0;
   out_8124863195477113121[303] = 0;
   out_8124863195477113121[304] = 1;
   out_8124863195477113121[305] = 0;
   out_8124863195477113121[306] = 0;
   out_8124863195477113121[307] = 0;
   out_8124863195477113121[308] = 0;
   out_8124863195477113121[309] = 0;
   out_8124863195477113121[310] = 0;
   out_8124863195477113121[311] = 0;
   out_8124863195477113121[312] = 0;
   out_8124863195477113121[313] = 0;
   out_8124863195477113121[314] = 0;
   out_8124863195477113121[315] = 0;
   out_8124863195477113121[316] = 0;
   out_8124863195477113121[317] = 0;
   out_8124863195477113121[318] = 0;
   out_8124863195477113121[319] = 0;
   out_8124863195477113121[320] = 0;
   out_8124863195477113121[321] = 0;
   out_8124863195477113121[322] = 0;
   out_8124863195477113121[323] = 1;
}
void h_4(double *state, double *unused, double *out_1966192294812302156) {
   out_1966192294812302156[0] = state[6] + state[9];
   out_1966192294812302156[1] = state[7] + state[10];
   out_1966192294812302156[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_2824996126322584826) {
   out_2824996126322584826[0] = 0;
   out_2824996126322584826[1] = 0;
   out_2824996126322584826[2] = 0;
   out_2824996126322584826[3] = 0;
   out_2824996126322584826[4] = 0;
   out_2824996126322584826[5] = 0;
   out_2824996126322584826[6] = 1;
   out_2824996126322584826[7] = 0;
   out_2824996126322584826[8] = 0;
   out_2824996126322584826[9] = 1;
   out_2824996126322584826[10] = 0;
   out_2824996126322584826[11] = 0;
   out_2824996126322584826[12] = 0;
   out_2824996126322584826[13] = 0;
   out_2824996126322584826[14] = 0;
   out_2824996126322584826[15] = 0;
   out_2824996126322584826[16] = 0;
   out_2824996126322584826[17] = 0;
   out_2824996126322584826[18] = 0;
   out_2824996126322584826[19] = 0;
   out_2824996126322584826[20] = 0;
   out_2824996126322584826[21] = 0;
   out_2824996126322584826[22] = 0;
   out_2824996126322584826[23] = 0;
   out_2824996126322584826[24] = 0;
   out_2824996126322584826[25] = 1;
   out_2824996126322584826[26] = 0;
   out_2824996126322584826[27] = 0;
   out_2824996126322584826[28] = 1;
   out_2824996126322584826[29] = 0;
   out_2824996126322584826[30] = 0;
   out_2824996126322584826[31] = 0;
   out_2824996126322584826[32] = 0;
   out_2824996126322584826[33] = 0;
   out_2824996126322584826[34] = 0;
   out_2824996126322584826[35] = 0;
   out_2824996126322584826[36] = 0;
   out_2824996126322584826[37] = 0;
   out_2824996126322584826[38] = 0;
   out_2824996126322584826[39] = 0;
   out_2824996126322584826[40] = 0;
   out_2824996126322584826[41] = 0;
   out_2824996126322584826[42] = 0;
   out_2824996126322584826[43] = 0;
   out_2824996126322584826[44] = 1;
   out_2824996126322584826[45] = 0;
   out_2824996126322584826[46] = 0;
   out_2824996126322584826[47] = 1;
   out_2824996126322584826[48] = 0;
   out_2824996126322584826[49] = 0;
   out_2824996126322584826[50] = 0;
   out_2824996126322584826[51] = 0;
   out_2824996126322584826[52] = 0;
   out_2824996126322584826[53] = 0;
}
void h_10(double *state, double *unused, double *out_8010170091647275235) {
   out_8010170091647275235[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_8010170091647275235[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_8010170091647275235[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_2554561813798080267) {
   out_2554561813798080267[0] = 0;
   out_2554561813798080267[1] = 9.8100000000000005*cos(state[1]);
   out_2554561813798080267[2] = 0;
   out_2554561813798080267[3] = 0;
   out_2554561813798080267[4] = -state[8];
   out_2554561813798080267[5] = state[7];
   out_2554561813798080267[6] = 0;
   out_2554561813798080267[7] = state[5];
   out_2554561813798080267[8] = -state[4];
   out_2554561813798080267[9] = 0;
   out_2554561813798080267[10] = 0;
   out_2554561813798080267[11] = 0;
   out_2554561813798080267[12] = 1;
   out_2554561813798080267[13] = 0;
   out_2554561813798080267[14] = 0;
   out_2554561813798080267[15] = 1;
   out_2554561813798080267[16] = 0;
   out_2554561813798080267[17] = 0;
   out_2554561813798080267[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_2554561813798080267[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_2554561813798080267[20] = 0;
   out_2554561813798080267[21] = state[8];
   out_2554561813798080267[22] = 0;
   out_2554561813798080267[23] = -state[6];
   out_2554561813798080267[24] = -state[5];
   out_2554561813798080267[25] = 0;
   out_2554561813798080267[26] = state[3];
   out_2554561813798080267[27] = 0;
   out_2554561813798080267[28] = 0;
   out_2554561813798080267[29] = 0;
   out_2554561813798080267[30] = 0;
   out_2554561813798080267[31] = 1;
   out_2554561813798080267[32] = 0;
   out_2554561813798080267[33] = 0;
   out_2554561813798080267[34] = 1;
   out_2554561813798080267[35] = 0;
   out_2554561813798080267[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_2554561813798080267[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_2554561813798080267[38] = 0;
   out_2554561813798080267[39] = -state[7];
   out_2554561813798080267[40] = state[6];
   out_2554561813798080267[41] = 0;
   out_2554561813798080267[42] = state[4];
   out_2554561813798080267[43] = -state[3];
   out_2554561813798080267[44] = 0;
   out_2554561813798080267[45] = 0;
   out_2554561813798080267[46] = 0;
   out_2554561813798080267[47] = 0;
   out_2554561813798080267[48] = 0;
   out_2554561813798080267[49] = 0;
   out_2554561813798080267[50] = 1;
   out_2554561813798080267[51] = 0;
   out_2554561813798080267[52] = 0;
   out_2554561813798080267[53] = 1;
}
void h_13(double *state, double *unused, double *out_3971273659580727405) {
   out_3971273659580727405[0] = state[3];
   out_3971273659580727405[1] = state[4];
   out_3971273659580727405[2] = state[5];
}
void H_13(double *state, double *unused, double *out_387277699009747975) {
   out_387277699009747975[0] = 0;
   out_387277699009747975[1] = 0;
   out_387277699009747975[2] = 0;
   out_387277699009747975[3] = 1;
   out_387277699009747975[4] = 0;
   out_387277699009747975[5] = 0;
   out_387277699009747975[6] = 0;
   out_387277699009747975[7] = 0;
   out_387277699009747975[8] = 0;
   out_387277699009747975[9] = 0;
   out_387277699009747975[10] = 0;
   out_387277699009747975[11] = 0;
   out_387277699009747975[12] = 0;
   out_387277699009747975[13] = 0;
   out_387277699009747975[14] = 0;
   out_387277699009747975[15] = 0;
   out_387277699009747975[16] = 0;
   out_387277699009747975[17] = 0;
   out_387277699009747975[18] = 0;
   out_387277699009747975[19] = 0;
   out_387277699009747975[20] = 0;
   out_387277699009747975[21] = 0;
   out_387277699009747975[22] = 1;
   out_387277699009747975[23] = 0;
   out_387277699009747975[24] = 0;
   out_387277699009747975[25] = 0;
   out_387277699009747975[26] = 0;
   out_387277699009747975[27] = 0;
   out_387277699009747975[28] = 0;
   out_387277699009747975[29] = 0;
   out_387277699009747975[30] = 0;
   out_387277699009747975[31] = 0;
   out_387277699009747975[32] = 0;
   out_387277699009747975[33] = 0;
   out_387277699009747975[34] = 0;
   out_387277699009747975[35] = 0;
   out_387277699009747975[36] = 0;
   out_387277699009747975[37] = 0;
   out_387277699009747975[38] = 0;
   out_387277699009747975[39] = 0;
   out_387277699009747975[40] = 0;
   out_387277699009747975[41] = 1;
   out_387277699009747975[42] = 0;
   out_387277699009747975[43] = 0;
   out_387277699009747975[44] = 0;
   out_387277699009747975[45] = 0;
   out_387277699009747975[46] = 0;
   out_387277699009747975[47] = 0;
   out_387277699009747975[48] = 0;
   out_387277699009747975[49] = 0;
   out_387277699009747975[50] = 0;
   out_387277699009747975[51] = 0;
   out_387277699009747975[52] = 0;
   out_387277699009747975[53] = 0;
}
void h_14(double *state, double *unused, double *out_1703497043691619589) {
   out_1703497043691619589[0] = state[6];
   out_1703497043691619589[1] = state[7];
   out_1703497043691619589[2] = state[8];
}
void H_14(double *state, double *unused, double *out_1138244730016899703) {
   out_1138244730016899703[0] = 0;
   out_1138244730016899703[1] = 0;
   out_1138244730016899703[2] = 0;
   out_1138244730016899703[3] = 0;
   out_1138244730016899703[4] = 0;
   out_1138244730016899703[5] = 0;
   out_1138244730016899703[6] = 1;
   out_1138244730016899703[7] = 0;
   out_1138244730016899703[8] = 0;
   out_1138244730016899703[9] = 0;
   out_1138244730016899703[10] = 0;
   out_1138244730016899703[11] = 0;
   out_1138244730016899703[12] = 0;
   out_1138244730016899703[13] = 0;
   out_1138244730016899703[14] = 0;
   out_1138244730016899703[15] = 0;
   out_1138244730016899703[16] = 0;
   out_1138244730016899703[17] = 0;
   out_1138244730016899703[18] = 0;
   out_1138244730016899703[19] = 0;
   out_1138244730016899703[20] = 0;
   out_1138244730016899703[21] = 0;
   out_1138244730016899703[22] = 0;
   out_1138244730016899703[23] = 0;
   out_1138244730016899703[24] = 0;
   out_1138244730016899703[25] = 1;
   out_1138244730016899703[26] = 0;
   out_1138244730016899703[27] = 0;
   out_1138244730016899703[28] = 0;
   out_1138244730016899703[29] = 0;
   out_1138244730016899703[30] = 0;
   out_1138244730016899703[31] = 0;
   out_1138244730016899703[32] = 0;
   out_1138244730016899703[33] = 0;
   out_1138244730016899703[34] = 0;
   out_1138244730016899703[35] = 0;
   out_1138244730016899703[36] = 0;
   out_1138244730016899703[37] = 0;
   out_1138244730016899703[38] = 0;
   out_1138244730016899703[39] = 0;
   out_1138244730016899703[40] = 0;
   out_1138244730016899703[41] = 0;
   out_1138244730016899703[42] = 0;
   out_1138244730016899703[43] = 0;
   out_1138244730016899703[44] = 1;
   out_1138244730016899703[45] = 0;
   out_1138244730016899703[46] = 0;
   out_1138244730016899703[47] = 0;
   out_1138244730016899703[48] = 0;
   out_1138244730016899703[49] = 0;
   out_1138244730016899703[50] = 0;
   out_1138244730016899703[51] = 0;
   out_1138244730016899703[52] = 0;
   out_1138244730016899703[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_4075719161953238695) {
  err_fun(nom_x, delta_x, out_4075719161953238695);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1168146556994823383) {
  inv_err_fun(nom_x, true_x, out_1168146556994823383);
}
void pose_H_mod_fun(double *state, double *out_7977514511361665561) {
  H_mod_fun(state, out_7977514511361665561);
}
void pose_f_fun(double *state, double dt, double *out_4224200867249150846) {
  f_fun(state,  dt, out_4224200867249150846);
}
void pose_F_fun(double *state, double dt, double *out_8124863195477113121) {
  F_fun(state,  dt, out_8124863195477113121);
}
void pose_h_4(double *state, double *unused, double *out_1966192294812302156) {
  h_4(state, unused, out_1966192294812302156);
}
void pose_H_4(double *state, double *unused, double *out_2824996126322584826) {
  H_4(state, unused, out_2824996126322584826);
}
void pose_h_10(double *state, double *unused, double *out_8010170091647275235) {
  h_10(state, unused, out_8010170091647275235);
}
void pose_H_10(double *state, double *unused, double *out_2554561813798080267) {
  H_10(state, unused, out_2554561813798080267);
}
void pose_h_13(double *state, double *unused, double *out_3971273659580727405) {
  h_13(state, unused, out_3971273659580727405);
}
void pose_H_13(double *state, double *unused, double *out_387277699009747975) {
  H_13(state, unused, out_387277699009747975);
}
void pose_h_14(double *state, double *unused, double *out_1703497043691619589) {
  h_14(state, unused, out_1703497043691619589);
}
void pose_H_14(double *state, double *unused, double *out_1138244730016899703) {
  H_14(state, unused, out_1138244730016899703);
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
