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
void err_fun(double *nom_x, double *delta_x, double *out_7572688899663191217) {
   out_7572688899663191217[0] = delta_x[0] + nom_x[0];
   out_7572688899663191217[1] = delta_x[1] + nom_x[1];
   out_7572688899663191217[2] = delta_x[2] + nom_x[2];
   out_7572688899663191217[3] = delta_x[3] + nom_x[3];
   out_7572688899663191217[4] = delta_x[4] + nom_x[4];
   out_7572688899663191217[5] = delta_x[5] + nom_x[5];
   out_7572688899663191217[6] = delta_x[6] + nom_x[6];
   out_7572688899663191217[7] = delta_x[7] + nom_x[7];
   out_7572688899663191217[8] = delta_x[8] + nom_x[8];
   out_7572688899663191217[9] = delta_x[9] + nom_x[9];
   out_7572688899663191217[10] = delta_x[10] + nom_x[10];
   out_7572688899663191217[11] = delta_x[11] + nom_x[11];
   out_7572688899663191217[12] = delta_x[12] + nom_x[12];
   out_7572688899663191217[13] = delta_x[13] + nom_x[13];
   out_7572688899663191217[14] = delta_x[14] + nom_x[14];
   out_7572688899663191217[15] = delta_x[15] + nom_x[15];
   out_7572688899663191217[16] = delta_x[16] + nom_x[16];
   out_7572688899663191217[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6169745376034267390) {
   out_6169745376034267390[0] = -nom_x[0] + true_x[0];
   out_6169745376034267390[1] = -nom_x[1] + true_x[1];
   out_6169745376034267390[2] = -nom_x[2] + true_x[2];
   out_6169745376034267390[3] = -nom_x[3] + true_x[3];
   out_6169745376034267390[4] = -nom_x[4] + true_x[4];
   out_6169745376034267390[5] = -nom_x[5] + true_x[5];
   out_6169745376034267390[6] = -nom_x[6] + true_x[6];
   out_6169745376034267390[7] = -nom_x[7] + true_x[7];
   out_6169745376034267390[8] = -nom_x[8] + true_x[8];
   out_6169745376034267390[9] = -nom_x[9] + true_x[9];
   out_6169745376034267390[10] = -nom_x[10] + true_x[10];
   out_6169745376034267390[11] = -nom_x[11] + true_x[11];
   out_6169745376034267390[12] = -nom_x[12] + true_x[12];
   out_6169745376034267390[13] = -nom_x[13] + true_x[13];
   out_6169745376034267390[14] = -nom_x[14] + true_x[14];
   out_6169745376034267390[15] = -nom_x[15] + true_x[15];
   out_6169745376034267390[16] = -nom_x[16] + true_x[16];
   out_6169745376034267390[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_8796635023981279737) {
   out_8796635023981279737[0] = 1.0;
   out_8796635023981279737[1] = 0.0;
   out_8796635023981279737[2] = 0.0;
   out_8796635023981279737[3] = 0.0;
   out_8796635023981279737[4] = 0.0;
   out_8796635023981279737[5] = 0.0;
   out_8796635023981279737[6] = 0.0;
   out_8796635023981279737[7] = 0.0;
   out_8796635023981279737[8] = 0.0;
   out_8796635023981279737[9] = 0.0;
   out_8796635023981279737[10] = 0.0;
   out_8796635023981279737[11] = 0.0;
   out_8796635023981279737[12] = 0.0;
   out_8796635023981279737[13] = 0.0;
   out_8796635023981279737[14] = 0.0;
   out_8796635023981279737[15] = 0.0;
   out_8796635023981279737[16] = 0.0;
   out_8796635023981279737[17] = 0.0;
   out_8796635023981279737[18] = 0.0;
   out_8796635023981279737[19] = 1.0;
   out_8796635023981279737[20] = 0.0;
   out_8796635023981279737[21] = 0.0;
   out_8796635023981279737[22] = 0.0;
   out_8796635023981279737[23] = 0.0;
   out_8796635023981279737[24] = 0.0;
   out_8796635023981279737[25] = 0.0;
   out_8796635023981279737[26] = 0.0;
   out_8796635023981279737[27] = 0.0;
   out_8796635023981279737[28] = 0.0;
   out_8796635023981279737[29] = 0.0;
   out_8796635023981279737[30] = 0.0;
   out_8796635023981279737[31] = 0.0;
   out_8796635023981279737[32] = 0.0;
   out_8796635023981279737[33] = 0.0;
   out_8796635023981279737[34] = 0.0;
   out_8796635023981279737[35] = 0.0;
   out_8796635023981279737[36] = 0.0;
   out_8796635023981279737[37] = 0.0;
   out_8796635023981279737[38] = 1.0;
   out_8796635023981279737[39] = 0.0;
   out_8796635023981279737[40] = 0.0;
   out_8796635023981279737[41] = 0.0;
   out_8796635023981279737[42] = 0.0;
   out_8796635023981279737[43] = 0.0;
   out_8796635023981279737[44] = 0.0;
   out_8796635023981279737[45] = 0.0;
   out_8796635023981279737[46] = 0.0;
   out_8796635023981279737[47] = 0.0;
   out_8796635023981279737[48] = 0.0;
   out_8796635023981279737[49] = 0.0;
   out_8796635023981279737[50] = 0.0;
   out_8796635023981279737[51] = 0.0;
   out_8796635023981279737[52] = 0.0;
   out_8796635023981279737[53] = 0.0;
   out_8796635023981279737[54] = 0.0;
   out_8796635023981279737[55] = 0.0;
   out_8796635023981279737[56] = 0.0;
   out_8796635023981279737[57] = 1.0;
   out_8796635023981279737[58] = 0.0;
   out_8796635023981279737[59] = 0.0;
   out_8796635023981279737[60] = 0.0;
   out_8796635023981279737[61] = 0.0;
   out_8796635023981279737[62] = 0.0;
   out_8796635023981279737[63] = 0.0;
   out_8796635023981279737[64] = 0.0;
   out_8796635023981279737[65] = 0.0;
   out_8796635023981279737[66] = 0.0;
   out_8796635023981279737[67] = 0.0;
   out_8796635023981279737[68] = 0.0;
   out_8796635023981279737[69] = 0.0;
   out_8796635023981279737[70] = 0.0;
   out_8796635023981279737[71] = 0.0;
   out_8796635023981279737[72] = 0.0;
   out_8796635023981279737[73] = 0.0;
   out_8796635023981279737[74] = 0.0;
   out_8796635023981279737[75] = 0.0;
   out_8796635023981279737[76] = 1.0;
   out_8796635023981279737[77] = 0.0;
   out_8796635023981279737[78] = 0.0;
   out_8796635023981279737[79] = 0.0;
   out_8796635023981279737[80] = 0.0;
   out_8796635023981279737[81] = 0.0;
   out_8796635023981279737[82] = 0.0;
   out_8796635023981279737[83] = 0.0;
   out_8796635023981279737[84] = 0.0;
   out_8796635023981279737[85] = 0.0;
   out_8796635023981279737[86] = 0.0;
   out_8796635023981279737[87] = 0.0;
   out_8796635023981279737[88] = 0.0;
   out_8796635023981279737[89] = 0.0;
   out_8796635023981279737[90] = 0.0;
   out_8796635023981279737[91] = 0.0;
   out_8796635023981279737[92] = 0.0;
   out_8796635023981279737[93] = 0.0;
   out_8796635023981279737[94] = 0.0;
   out_8796635023981279737[95] = 1.0;
   out_8796635023981279737[96] = 0.0;
   out_8796635023981279737[97] = 0.0;
   out_8796635023981279737[98] = 0.0;
   out_8796635023981279737[99] = 0.0;
   out_8796635023981279737[100] = 0.0;
   out_8796635023981279737[101] = 0.0;
   out_8796635023981279737[102] = 0.0;
   out_8796635023981279737[103] = 0.0;
   out_8796635023981279737[104] = 0.0;
   out_8796635023981279737[105] = 0.0;
   out_8796635023981279737[106] = 0.0;
   out_8796635023981279737[107] = 0.0;
   out_8796635023981279737[108] = 0.0;
   out_8796635023981279737[109] = 0.0;
   out_8796635023981279737[110] = 0.0;
   out_8796635023981279737[111] = 0.0;
   out_8796635023981279737[112] = 0.0;
   out_8796635023981279737[113] = 0.0;
   out_8796635023981279737[114] = 1.0;
   out_8796635023981279737[115] = 0.0;
   out_8796635023981279737[116] = 0.0;
   out_8796635023981279737[117] = 0.0;
   out_8796635023981279737[118] = 0.0;
   out_8796635023981279737[119] = 0.0;
   out_8796635023981279737[120] = 0.0;
   out_8796635023981279737[121] = 0.0;
   out_8796635023981279737[122] = 0.0;
   out_8796635023981279737[123] = 0.0;
   out_8796635023981279737[124] = 0.0;
   out_8796635023981279737[125] = 0.0;
   out_8796635023981279737[126] = 0.0;
   out_8796635023981279737[127] = 0.0;
   out_8796635023981279737[128] = 0.0;
   out_8796635023981279737[129] = 0.0;
   out_8796635023981279737[130] = 0.0;
   out_8796635023981279737[131] = 0.0;
   out_8796635023981279737[132] = 0.0;
   out_8796635023981279737[133] = 1.0;
   out_8796635023981279737[134] = 0.0;
   out_8796635023981279737[135] = 0.0;
   out_8796635023981279737[136] = 0.0;
   out_8796635023981279737[137] = 0.0;
   out_8796635023981279737[138] = 0.0;
   out_8796635023981279737[139] = 0.0;
   out_8796635023981279737[140] = 0.0;
   out_8796635023981279737[141] = 0.0;
   out_8796635023981279737[142] = 0.0;
   out_8796635023981279737[143] = 0.0;
   out_8796635023981279737[144] = 0.0;
   out_8796635023981279737[145] = 0.0;
   out_8796635023981279737[146] = 0.0;
   out_8796635023981279737[147] = 0.0;
   out_8796635023981279737[148] = 0.0;
   out_8796635023981279737[149] = 0.0;
   out_8796635023981279737[150] = 0.0;
   out_8796635023981279737[151] = 0.0;
   out_8796635023981279737[152] = 1.0;
   out_8796635023981279737[153] = 0.0;
   out_8796635023981279737[154] = 0.0;
   out_8796635023981279737[155] = 0.0;
   out_8796635023981279737[156] = 0.0;
   out_8796635023981279737[157] = 0.0;
   out_8796635023981279737[158] = 0.0;
   out_8796635023981279737[159] = 0.0;
   out_8796635023981279737[160] = 0.0;
   out_8796635023981279737[161] = 0.0;
   out_8796635023981279737[162] = 0.0;
   out_8796635023981279737[163] = 0.0;
   out_8796635023981279737[164] = 0.0;
   out_8796635023981279737[165] = 0.0;
   out_8796635023981279737[166] = 0.0;
   out_8796635023981279737[167] = 0.0;
   out_8796635023981279737[168] = 0.0;
   out_8796635023981279737[169] = 0.0;
   out_8796635023981279737[170] = 0.0;
   out_8796635023981279737[171] = 1.0;
   out_8796635023981279737[172] = 0.0;
   out_8796635023981279737[173] = 0.0;
   out_8796635023981279737[174] = 0.0;
   out_8796635023981279737[175] = 0.0;
   out_8796635023981279737[176] = 0.0;
   out_8796635023981279737[177] = 0.0;
   out_8796635023981279737[178] = 0.0;
   out_8796635023981279737[179] = 0.0;
   out_8796635023981279737[180] = 0.0;
   out_8796635023981279737[181] = 0.0;
   out_8796635023981279737[182] = 0.0;
   out_8796635023981279737[183] = 0.0;
   out_8796635023981279737[184] = 0.0;
   out_8796635023981279737[185] = 0.0;
   out_8796635023981279737[186] = 0.0;
   out_8796635023981279737[187] = 0.0;
   out_8796635023981279737[188] = 0.0;
   out_8796635023981279737[189] = 0.0;
   out_8796635023981279737[190] = 1.0;
   out_8796635023981279737[191] = 0.0;
   out_8796635023981279737[192] = 0.0;
   out_8796635023981279737[193] = 0.0;
   out_8796635023981279737[194] = 0.0;
   out_8796635023981279737[195] = 0.0;
   out_8796635023981279737[196] = 0.0;
   out_8796635023981279737[197] = 0.0;
   out_8796635023981279737[198] = 0.0;
   out_8796635023981279737[199] = 0.0;
   out_8796635023981279737[200] = 0.0;
   out_8796635023981279737[201] = 0.0;
   out_8796635023981279737[202] = 0.0;
   out_8796635023981279737[203] = 0.0;
   out_8796635023981279737[204] = 0.0;
   out_8796635023981279737[205] = 0.0;
   out_8796635023981279737[206] = 0.0;
   out_8796635023981279737[207] = 0.0;
   out_8796635023981279737[208] = 0.0;
   out_8796635023981279737[209] = 1.0;
   out_8796635023981279737[210] = 0.0;
   out_8796635023981279737[211] = 0.0;
   out_8796635023981279737[212] = 0.0;
   out_8796635023981279737[213] = 0.0;
   out_8796635023981279737[214] = 0.0;
   out_8796635023981279737[215] = 0.0;
   out_8796635023981279737[216] = 0.0;
   out_8796635023981279737[217] = 0.0;
   out_8796635023981279737[218] = 0.0;
   out_8796635023981279737[219] = 0.0;
   out_8796635023981279737[220] = 0.0;
   out_8796635023981279737[221] = 0.0;
   out_8796635023981279737[222] = 0.0;
   out_8796635023981279737[223] = 0.0;
   out_8796635023981279737[224] = 0.0;
   out_8796635023981279737[225] = 0.0;
   out_8796635023981279737[226] = 0.0;
   out_8796635023981279737[227] = 0.0;
   out_8796635023981279737[228] = 1.0;
   out_8796635023981279737[229] = 0.0;
   out_8796635023981279737[230] = 0.0;
   out_8796635023981279737[231] = 0.0;
   out_8796635023981279737[232] = 0.0;
   out_8796635023981279737[233] = 0.0;
   out_8796635023981279737[234] = 0.0;
   out_8796635023981279737[235] = 0.0;
   out_8796635023981279737[236] = 0.0;
   out_8796635023981279737[237] = 0.0;
   out_8796635023981279737[238] = 0.0;
   out_8796635023981279737[239] = 0.0;
   out_8796635023981279737[240] = 0.0;
   out_8796635023981279737[241] = 0.0;
   out_8796635023981279737[242] = 0.0;
   out_8796635023981279737[243] = 0.0;
   out_8796635023981279737[244] = 0.0;
   out_8796635023981279737[245] = 0.0;
   out_8796635023981279737[246] = 0.0;
   out_8796635023981279737[247] = 1.0;
   out_8796635023981279737[248] = 0.0;
   out_8796635023981279737[249] = 0.0;
   out_8796635023981279737[250] = 0.0;
   out_8796635023981279737[251] = 0.0;
   out_8796635023981279737[252] = 0.0;
   out_8796635023981279737[253] = 0.0;
   out_8796635023981279737[254] = 0.0;
   out_8796635023981279737[255] = 0.0;
   out_8796635023981279737[256] = 0.0;
   out_8796635023981279737[257] = 0.0;
   out_8796635023981279737[258] = 0.0;
   out_8796635023981279737[259] = 0.0;
   out_8796635023981279737[260] = 0.0;
   out_8796635023981279737[261] = 0.0;
   out_8796635023981279737[262] = 0.0;
   out_8796635023981279737[263] = 0.0;
   out_8796635023981279737[264] = 0.0;
   out_8796635023981279737[265] = 0.0;
   out_8796635023981279737[266] = 1.0;
   out_8796635023981279737[267] = 0.0;
   out_8796635023981279737[268] = 0.0;
   out_8796635023981279737[269] = 0.0;
   out_8796635023981279737[270] = 0.0;
   out_8796635023981279737[271] = 0.0;
   out_8796635023981279737[272] = 0.0;
   out_8796635023981279737[273] = 0.0;
   out_8796635023981279737[274] = 0.0;
   out_8796635023981279737[275] = 0.0;
   out_8796635023981279737[276] = 0.0;
   out_8796635023981279737[277] = 0.0;
   out_8796635023981279737[278] = 0.0;
   out_8796635023981279737[279] = 0.0;
   out_8796635023981279737[280] = 0.0;
   out_8796635023981279737[281] = 0.0;
   out_8796635023981279737[282] = 0.0;
   out_8796635023981279737[283] = 0.0;
   out_8796635023981279737[284] = 0.0;
   out_8796635023981279737[285] = 1.0;
   out_8796635023981279737[286] = 0.0;
   out_8796635023981279737[287] = 0.0;
   out_8796635023981279737[288] = 0.0;
   out_8796635023981279737[289] = 0.0;
   out_8796635023981279737[290] = 0.0;
   out_8796635023981279737[291] = 0.0;
   out_8796635023981279737[292] = 0.0;
   out_8796635023981279737[293] = 0.0;
   out_8796635023981279737[294] = 0.0;
   out_8796635023981279737[295] = 0.0;
   out_8796635023981279737[296] = 0.0;
   out_8796635023981279737[297] = 0.0;
   out_8796635023981279737[298] = 0.0;
   out_8796635023981279737[299] = 0.0;
   out_8796635023981279737[300] = 0.0;
   out_8796635023981279737[301] = 0.0;
   out_8796635023981279737[302] = 0.0;
   out_8796635023981279737[303] = 0.0;
   out_8796635023981279737[304] = 1.0;
   out_8796635023981279737[305] = 0.0;
   out_8796635023981279737[306] = 0.0;
   out_8796635023981279737[307] = 0.0;
   out_8796635023981279737[308] = 0.0;
   out_8796635023981279737[309] = 0.0;
   out_8796635023981279737[310] = 0.0;
   out_8796635023981279737[311] = 0.0;
   out_8796635023981279737[312] = 0.0;
   out_8796635023981279737[313] = 0.0;
   out_8796635023981279737[314] = 0.0;
   out_8796635023981279737[315] = 0.0;
   out_8796635023981279737[316] = 0.0;
   out_8796635023981279737[317] = 0.0;
   out_8796635023981279737[318] = 0.0;
   out_8796635023981279737[319] = 0.0;
   out_8796635023981279737[320] = 0.0;
   out_8796635023981279737[321] = 0.0;
   out_8796635023981279737[322] = 0.0;
   out_8796635023981279737[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_3218122275266411268) {
   out_3218122275266411268[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_3218122275266411268[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_3218122275266411268[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_3218122275266411268[3] = dt*state[12] + state[3];
   out_3218122275266411268[4] = dt*state[13] + state[4];
   out_3218122275266411268[5] = dt*state[14] + state[5];
   out_3218122275266411268[6] = state[6];
   out_3218122275266411268[7] = state[7];
   out_3218122275266411268[8] = state[8];
   out_3218122275266411268[9] = state[9];
   out_3218122275266411268[10] = state[10];
   out_3218122275266411268[11] = state[11];
   out_3218122275266411268[12] = state[12];
   out_3218122275266411268[13] = state[13];
   out_3218122275266411268[14] = state[14];
   out_3218122275266411268[15] = state[15];
   out_3218122275266411268[16] = state[16];
   out_3218122275266411268[17] = state[17];
}
void F_fun(double *state, double dt, double *out_865124780626581993) {
   out_865124780626581993[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_865124780626581993[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_865124780626581993[2] = 0;
   out_865124780626581993[3] = 0;
   out_865124780626581993[4] = 0;
   out_865124780626581993[5] = 0;
   out_865124780626581993[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_865124780626581993[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_865124780626581993[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_865124780626581993[9] = 0;
   out_865124780626581993[10] = 0;
   out_865124780626581993[11] = 0;
   out_865124780626581993[12] = 0;
   out_865124780626581993[13] = 0;
   out_865124780626581993[14] = 0;
   out_865124780626581993[15] = 0;
   out_865124780626581993[16] = 0;
   out_865124780626581993[17] = 0;
   out_865124780626581993[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_865124780626581993[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_865124780626581993[20] = 0;
   out_865124780626581993[21] = 0;
   out_865124780626581993[22] = 0;
   out_865124780626581993[23] = 0;
   out_865124780626581993[24] = 0;
   out_865124780626581993[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_865124780626581993[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_865124780626581993[27] = 0;
   out_865124780626581993[28] = 0;
   out_865124780626581993[29] = 0;
   out_865124780626581993[30] = 0;
   out_865124780626581993[31] = 0;
   out_865124780626581993[32] = 0;
   out_865124780626581993[33] = 0;
   out_865124780626581993[34] = 0;
   out_865124780626581993[35] = 0;
   out_865124780626581993[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_865124780626581993[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_865124780626581993[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_865124780626581993[39] = 0;
   out_865124780626581993[40] = 0;
   out_865124780626581993[41] = 0;
   out_865124780626581993[42] = 0;
   out_865124780626581993[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_865124780626581993[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_865124780626581993[45] = 0;
   out_865124780626581993[46] = 0;
   out_865124780626581993[47] = 0;
   out_865124780626581993[48] = 0;
   out_865124780626581993[49] = 0;
   out_865124780626581993[50] = 0;
   out_865124780626581993[51] = 0;
   out_865124780626581993[52] = 0;
   out_865124780626581993[53] = 0;
   out_865124780626581993[54] = 0;
   out_865124780626581993[55] = 0;
   out_865124780626581993[56] = 0;
   out_865124780626581993[57] = 1;
   out_865124780626581993[58] = 0;
   out_865124780626581993[59] = 0;
   out_865124780626581993[60] = 0;
   out_865124780626581993[61] = 0;
   out_865124780626581993[62] = 0;
   out_865124780626581993[63] = 0;
   out_865124780626581993[64] = 0;
   out_865124780626581993[65] = 0;
   out_865124780626581993[66] = dt;
   out_865124780626581993[67] = 0;
   out_865124780626581993[68] = 0;
   out_865124780626581993[69] = 0;
   out_865124780626581993[70] = 0;
   out_865124780626581993[71] = 0;
   out_865124780626581993[72] = 0;
   out_865124780626581993[73] = 0;
   out_865124780626581993[74] = 0;
   out_865124780626581993[75] = 0;
   out_865124780626581993[76] = 1;
   out_865124780626581993[77] = 0;
   out_865124780626581993[78] = 0;
   out_865124780626581993[79] = 0;
   out_865124780626581993[80] = 0;
   out_865124780626581993[81] = 0;
   out_865124780626581993[82] = 0;
   out_865124780626581993[83] = 0;
   out_865124780626581993[84] = 0;
   out_865124780626581993[85] = dt;
   out_865124780626581993[86] = 0;
   out_865124780626581993[87] = 0;
   out_865124780626581993[88] = 0;
   out_865124780626581993[89] = 0;
   out_865124780626581993[90] = 0;
   out_865124780626581993[91] = 0;
   out_865124780626581993[92] = 0;
   out_865124780626581993[93] = 0;
   out_865124780626581993[94] = 0;
   out_865124780626581993[95] = 1;
   out_865124780626581993[96] = 0;
   out_865124780626581993[97] = 0;
   out_865124780626581993[98] = 0;
   out_865124780626581993[99] = 0;
   out_865124780626581993[100] = 0;
   out_865124780626581993[101] = 0;
   out_865124780626581993[102] = 0;
   out_865124780626581993[103] = 0;
   out_865124780626581993[104] = dt;
   out_865124780626581993[105] = 0;
   out_865124780626581993[106] = 0;
   out_865124780626581993[107] = 0;
   out_865124780626581993[108] = 0;
   out_865124780626581993[109] = 0;
   out_865124780626581993[110] = 0;
   out_865124780626581993[111] = 0;
   out_865124780626581993[112] = 0;
   out_865124780626581993[113] = 0;
   out_865124780626581993[114] = 1;
   out_865124780626581993[115] = 0;
   out_865124780626581993[116] = 0;
   out_865124780626581993[117] = 0;
   out_865124780626581993[118] = 0;
   out_865124780626581993[119] = 0;
   out_865124780626581993[120] = 0;
   out_865124780626581993[121] = 0;
   out_865124780626581993[122] = 0;
   out_865124780626581993[123] = 0;
   out_865124780626581993[124] = 0;
   out_865124780626581993[125] = 0;
   out_865124780626581993[126] = 0;
   out_865124780626581993[127] = 0;
   out_865124780626581993[128] = 0;
   out_865124780626581993[129] = 0;
   out_865124780626581993[130] = 0;
   out_865124780626581993[131] = 0;
   out_865124780626581993[132] = 0;
   out_865124780626581993[133] = 1;
   out_865124780626581993[134] = 0;
   out_865124780626581993[135] = 0;
   out_865124780626581993[136] = 0;
   out_865124780626581993[137] = 0;
   out_865124780626581993[138] = 0;
   out_865124780626581993[139] = 0;
   out_865124780626581993[140] = 0;
   out_865124780626581993[141] = 0;
   out_865124780626581993[142] = 0;
   out_865124780626581993[143] = 0;
   out_865124780626581993[144] = 0;
   out_865124780626581993[145] = 0;
   out_865124780626581993[146] = 0;
   out_865124780626581993[147] = 0;
   out_865124780626581993[148] = 0;
   out_865124780626581993[149] = 0;
   out_865124780626581993[150] = 0;
   out_865124780626581993[151] = 0;
   out_865124780626581993[152] = 1;
   out_865124780626581993[153] = 0;
   out_865124780626581993[154] = 0;
   out_865124780626581993[155] = 0;
   out_865124780626581993[156] = 0;
   out_865124780626581993[157] = 0;
   out_865124780626581993[158] = 0;
   out_865124780626581993[159] = 0;
   out_865124780626581993[160] = 0;
   out_865124780626581993[161] = 0;
   out_865124780626581993[162] = 0;
   out_865124780626581993[163] = 0;
   out_865124780626581993[164] = 0;
   out_865124780626581993[165] = 0;
   out_865124780626581993[166] = 0;
   out_865124780626581993[167] = 0;
   out_865124780626581993[168] = 0;
   out_865124780626581993[169] = 0;
   out_865124780626581993[170] = 0;
   out_865124780626581993[171] = 1;
   out_865124780626581993[172] = 0;
   out_865124780626581993[173] = 0;
   out_865124780626581993[174] = 0;
   out_865124780626581993[175] = 0;
   out_865124780626581993[176] = 0;
   out_865124780626581993[177] = 0;
   out_865124780626581993[178] = 0;
   out_865124780626581993[179] = 0;
   out_865124780626581993[180] = 0;
   out_865124780626581993[181] = 0;
   out_865124780626581993[182] = 0;
   out_865124780626581993[183] = 0;
   out_865124780626581993[184] = 0;
   out_865124780626581993[185] = 0;
   out_865124780626581993[186] = 0;
   out_865124780626581993[187] = 0;
   out_865124780626581993[188] = 0;
   out_865124780626581993[189] = 0;
   out_865124780626581993[190] = 1;
   out_865124780626581993[191] = 0;
   out_865124780626581993[192] = 0;
   out_865124780626581993[193] = 0;
   out_865124780626581993[194] = 0;
   out_865124780626581993[195] = 0;
   out_865124780626581993[196] = 0;
   out_865124780626581993[197] = 0;
   out_865124780626581993[198] = 0;
   out_865124780626581993[199] = 0;
   out_865124780626581993[200] = 0;
   out_865124780626581993[201] = 0;
   out_865124780626581993[202] = 0;
   out_865124780626581993[203] = 0;
   out_865124780626581993[204] = 0;
   out_865124780626581993[205] = 0;
   out_865124780626581993[206] = 0;
   out_865124780626581993[207] = 0;
   out_865124780626581993[208] = 0;
   out_865124780626581993[209] = 1;
   out_865124780626581993[210] = 0;
   out_865124780626581993[211] = 0;
   out_865124780626581993[212] = 0;
   out_865124780626581993[213] = 0;
   out_865124780626581993[214] = 0;
   out_865124780626581993[215] = 0;
   out_865124780626581993[216] = 0;
   out_865124780626581993[217] = 0;
   out_865124780626581993[218] = 0;
   out_865124780626581993[219] = 0;
   out_865124780626581993[220] = 0;
   out_865124780626581993[221] = 0;
   out_865124780626581993[222] = 0;
   out_865124780626581993[223] = 0;
   out_865124780626581993[224] = 0;
   out_865124780626581993[225] = 0;
   out_865124780626581993[226] = 0;
   out_865124780626581993[227] = 0;
   out_865124780626581993[228] = 1;
   out_865124780626581993[229] = 0;
   out_865124780626581993[230] = 0;
   out_865124780626581993[231] = 0;
   out_865124780626581993[232] = 0;
   out_865124780626581993[233] = 0;
   out_865124780626581993[234] = 0;
   out_865124780626581993[235] = 0;
   out_865124780626581993[236] = 0;
   out_865124780626581993[237] = 0;
   out_865124780626581993[238] = 0;
   out_865124780626581993[239] = 0;
   out_865124780626581993[240] = 0;
   out_865124780626581993[241] = 0;
   out_865124780626581993[242] = 0;
   out_865124780626581993[243] = 0;
   out_865124780626581993[244] = 0;
   out_865124780626581993[245] = 0;
   out_865124780626581993[246] = 0;
   out_865124780626581993[247] = 1;
   out_865124780626581993[248] = 0;
   out_865124780626581993[249] = 0;
   out_865124780626581993[250] = 0;
   out_865124780626581993[251] = 0;
   out_865124780626581993[252] = 0;
   out_865124780626581993[253] = 0;
   out_865124780626581993[254] = 0;
   out_865124780626581993[255] = 0;
   out_865124780626581993[256] = 0;
   out_865124780626581993[257] = 0;
   out_865124780626581993[258] = 0;
   out_865124780626581993[259] = 0;
   out_865124780626581993[260] = 0;
   out_865124780626581993[261] = 0;
   out_865124780626581993[262] = 0;
   out_865124780626581993[263] = 0;
   out_865124780626581993[264] = 0;
   out_865124780626581993[265] = 0;
   out_865124780626581993[266] = 1;
   out_865124780626581993[267] = 0;
   out_865124780626581993[268] = 0;
   out_865124780626581993[269] = 0;
   out_865124780626581993[270] = 0;
   out_865124780626581993[271] = 0;
   out_865124780626581993[272] = 0;
   out_865124780626581993[273] = 0;
   out_865124780626581993[274] = 0;
   out_865124780626581993[275] = 0;
   out_865124780626581993[276] = 0;
   out_865124780626581993[277] = 0;
   out_865124780626581993[278] = 0;
   out_865124780626581993[279] = 0;
   out_865124780626581993[280] = 0;
   out_865124780626581993[281] = 0;
   out_865124780626581993[282] = 0;
   out_865124780626581993[283] = 0;
   out_865124780626581993[284] = 0;
   out_865124780626581993[285] = 1;
   out_865124780626581993[286] = 0;
   out_865124780626581993[287] = 0;
   out_865124780626581993[288] = 0;
   out_865124780626581993[289] = 0;
   out_865124780626581993[290] = 0;
   out_865124780626581993[291] = 0;
   out_865124780626581993[292] = 0;
   out_865124780626581993[293] = 0;
   out_865124780626581993[294] = 0;
   out_865124780626581993[295] = 0;
   out_865124780626581993[296] = 0;
   out_865124780626581993[297] = 0;
   out_865124780626581993[298] = 0;
   out_865124780626581993[299] = 0;
   out_865124780626581993[300] = 0;
   out_865124780626581993[301] = 0;
   out_865124780626581993[302] = 0;
   out_865124780626581993[303] = 0;
   out_865124780626581993[304] = 1;
   out_865124780626581993[305] = 0;
   out_865124780626581993[306] = 0;
   out_865124780626581993[307] = 0;
   out_865124780626581993[308] = 0;
   out_865124780626581993[309] = 0;
   out_865124780626581993[310] = 0;
   out_865124780626581993[311] = 0;
   out_865124780626581993[312] = 0;
   out_865124780626581993[313] = 0;
   out_865124780626581993[314] = 0;
   out_865124780626581993[315] = 0;
   out_865124780626581993[316] = 0;
   out_865124780626581993[317] = 0;
   out_865124780626581993[318] = 0;
   out_865124780626581993[319] = 0;
   out_865124780626581993[320] = 0;
   out_865124780626581993[321] = 0;
   out_865124780626581993[322] = 0;
   out_865124780626581993[323] = 1;
}
void h_4(double *state, double *unused, double *out_936556799194596455) {
   out_936556799194596455[0] = state[6] + state[9];
   out_936556799194596455[1] = state[7] + state[10];
   out_936556799194596455[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_3644116638942199002) {
   out_3644116638942199002[0] = 0;
   out_3644116638942199002[1] = 0;
   out_3644116638942199002[2] = 0;
   out_3644116638942199002[3] = 0;
   out_3644116638942199002[4] = 0;
   out_3644116638942199002[5] = 0;
   out_3644116638942199002[6] = 1;
   out_3644116638942199002[7] = 0;
   out_3644116638942199002[8] = 0;
   out_3644116638942199002[9] = 1;
   out_3644116638942199002[10] = 0;
   out_3644116638942199002[11] = 0;
   out_3644116638942199002[12] = 0;
   out_3644116638942199002[13] = 0;
   out_3644116638942199002[14] = 0;
   out_3644116638942199002[15] = 0;
   out_3644116638942199002[16] = 0;
   out_3644116638942199002[17] = 0;
   out_3644116638942199002[18] = 0;
   out_3644116638942199002[19] = 0;
   out_3644116638942199002[20] = 0;
   out_3644116638942199002[21] = 0;
   out_3644116638942199002[22] = 0;
   out_3644116638942199002[23] = 0;
   out_3644116638942199002[24] = 0;
   out_3644116638942199002[25] = 1;
   out_3644116638942199002[26] = 0;
   out_3644116638942199002[27] = 0;
   out_3644116638942199002[28] = 1;
   out_3644116638942199002[29] = 0;
   out_3644116638942199002[30] = 0;
   out_3644116638942199002[31] = 0;
   out_3644116638942199002[32] = 0;
   out_3644116638942199002[33] = 0;
   out_3644116638942199002[34] = 0;
   out_3644116638942199002[35] = 0;
   out_3644116638942199002[36] = 0;
   out_3644116638942199002[37] = 0;
   out_3644116638942199002[38] = 0;
   out_3644116638942199002[39] = 0;
   out_3644116638942199002[40] = 0;
   out_3644116638942199002[41] = 0;
   out_3644116638942199002[42] = 0;
   out_3644116638942199002[43] = 0;
   out_3644116638942199002[44] = 1;
   out_3644116638942199002[45] = 0;
   out_3644116638942199002[46] = 0;
   out_3644116638942199002[47] = 1;
   out_3644116638942199002[48] = 0;
   out_3644116638942199002[49] = 0;
   out_3644116638942199002[50] = 0;
   out_3644116638942199002[51] = 0;
   out_3644116638942199002[52] = 0;
   out_3644116638942199002[53] = 0;
}
void h_10(double *state, double *unused, double *out_4916605336058272322) {
   out_4916605336058272322[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_4916605336058272322[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_4916605336058272322[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_2229635986980800214) {
   out_2229635986980800214[0] = 0;
   out_2229635986980800214[1] = 9.8100000000000005*cos(state[1]);
   out_2229635986980800214[2] = 0;
   out_2229635986980800214[3] = 0;
   out_2229635986980800214[4] = -state[8];
   out_2229635986980800214[5] = state[7];
   out_2229635986980800214[6] = 0;
   out_2229635986980800214[7] = state[5];
   out_2229635986980800214[8] = -state[4];
   out_2229635986980800214[9] = 0;
   out_2229635986980800214[10] = 0;
   out_2229635986980800214[11] = 0;
   out_2229635986980800214[12] = 1;
   out_2229635986980800214[13] = 0;
   out_2229635986980800214[14] = 0;
   out_2229635986980800214[15] = 1;
   out_2229635986980800214[16] = 0;
   out_2229635986980800214[17] = 0;
   out_2229635986980800214[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_2229635986980800214[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_2229635986980800214[20] = 0;
   out_2229635986980800214[21] = state[8];
   out_2229635986980800214[22] = 0;
   out_2229635986980800214[23] = -state[6];
   out_2229635986980800214[24] = -state[5];
   out_2229635986980800214[25] = 0;
   out_2229635986980800214[26] = state[3];
   out_2229635986980800214[27] = 0;
   out_2229635986980800214[28] = 0;
   out_2229635986980800214[29] = 0;
   out_2229635986980800214[30] = 0;
   out_2229635986980800214[31] = 1;
   out_2229635986980800214[32] = 0;
   out_2229635986980800214[33] = 0;
   out_2229635986980800214[34] = 1;
   out_2229635986980800214[35] = 0;
   out_2229635986980800214[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_2229635986980800214[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_2229635986980800214[38] = 0;
   out_2229635986980800214[39] = -state[7];
   out_2229635986980800214[40] = state[6];
   out_2229635986980800214[41] = 0;
   out_2229635986980800214[42] = state[4];
   out_2229635986980800214[43] = -state[3];
   out_2229635986980800214[44] = 0;
   out_2229635986980800214[45] = 0;
   out_2229635986980800214[46] = 0;
   out_2229635986980800214[47] = 0;
   out_2229635986980800214[48] = 0;
   out_2229635986980800214[49] = 0;
   out_2229635986980800214[50] = 1;
   out_2229635986980800214[51] = 0;
   out_2229635986980800214[52] = 0;
   out_2229635986980800214[53] = 1;
}
void h_13(double *state, double *unused, double *out_3833052054837889831) {
   out_3833052054837889831[0] = state[3];
   out_3833052054837889831[1] = state[4];
   out_3833052054837889831[2] = state[5];
}
void H_13(double *state, double *unused, double *out_7477872102244723026) {
   out_7477872102244723026[0] = 0;
   out_7477872102244723026[1] = 0;
   out_7477872102244723026[2] = 0;
   out_7477872102244723026[3] = 1;
   out_7477872102244723026[4] = 0;
   out_7477872102244723026[5] = 0;
   out_7477872102244723026[6] = 0;
   out_7477872102244723026[7] = 0;
   out_7477872102244723026[8] = 0;
   out_7477872102244723026[9] = 0;
   out_7477872102244723026[10] = 0;
   out_7477872102244723026[11] = 0;
   out_7477872102244723026[12] = 0;
   out_7477872102244723026[13] = 0;
   out_7477872102244723026[14] = 0;
   out_7477872102244723026[15] = 0;
   out_7477872102244723026[16] = 0;
   out_7477872102244723026[17] = 0;
   out_7477872102244723026[18] = 0;
   out_7477872102244723026[19] = 0;
   out_7477872102244723026[20] = 0;
   out_7477872102244723026[21] = 0;
   out_7477872102244723026[22] = 1;
   out_7477872102244723026[23] = 0;
   out_7477872102244723026[24] = 0;
   out_7477872102244723026[25] = 0;
   out_7477872102244723026[26] = 0;
   out_7477872102244723026[27] = 0;
   out_7477872102244723026[28] = 0;
   out_7477872102244723026[29] = 0;
   out_7477872102244723026[30] = 0;
   out_7477872102244723026[31] = 0;
   out_7477872102244723026[32] = 0;
   out_7477872102244723026[33] = 0;
   out_7477872102244723026[34] = 0;
   out_7477872102244723026[35] = 0;
   out_7477872102244723026[36] = 0;
   out_7477872102244723026[37] = 0;
   out_7477872102244723026[38] = 0;
   out_7477872102244723026[39] = 0;
   out_7477872102244723026[40] = 0;
   out_7477872102244723026[41] = 1;
   out_7477872102244723026[42] = 0;
   out_7477872102244723026[43] = 0;
   out_7477872102244723026[44] = 0;
   out_7477872102244723026[45] = 0;
   out_7477872102244723026[46] = 0;
   out_7477872102244723026[47] = 0;
   out_7477872102244723026[48] = 0;
   out_7477872102244723026[49] = 0;
   out_7477872102244723026[50] = 0;
   out_7477872102244723026[51] = 0;
   out_7477872102244723026[52] = 0;
   out_7477872102244723026[53] = 0;
}
void h_14(double *state, double *unused, double *out_6972418113377256295) {
   out_6972418113377256295[0] = state[6];
   out_6972418113377256295[1] = state[7];
   out_6972418113377256295[2] = state[8];
}
void H_14(double *state, double *unused, double *out_6726905071237571298) {
   out_6726905071237571298[0] = 0;
   out_6726905071237571298[1] = 0;
   out_6726905071237571298[2] = 0;
   out_6726905071237571298[3] = 0;
   out_6726905071237571298[4] = 0;
   out_6726905071237571298[5] = 0;
   out_6726905071237571298[6] = 1;
   out_6726905071237571298[7] = 0;
   out_6726905071237571298[8] = 0;
   out_6726905071237571298[9] = 0;
   out_6726905071237571298[10] = 0;
   out_6726905071237571298[11] = 0;
   out_6726905071237571298[12] = 0;
   out_6726905071237571298[13] = 0;
   out_6726905071237571298[14] = 0;
   out_6726905071237571298[15] = 0;
   out_6726905071237571298[16] = 0;
   out_6726905071237571298[17] = 0;
   out_6726905071237571298[18] = 0;
   out_6726905071237571298[19] = 0;
   out_6726905071237571298[20] = 0;
   out_6726905071237571298[21] = 0;
   out_6726905071237571298[22] = 0;
   out_6726905071237571298[23] = 0;
   out_6726905071237571298[24] = 0;
   out_6726905071237571298[25] = 1;
   out_6726905071237571298[26] = 0;
   out_6726905071237571298[27] = 0;
   out_6726905071237571298[28] = 0;
   out_6726905071237571298[29] = 0;
   out_6726905071237571298[30] = 0;
   out_6726905071237571298[31] = 0;
   out_6726905071237571298[32] = 0;
   out_6726905071237571298[33] = 0;
   out_6726905071237571298[34] = 0;
   out_6726905071237571298[35] = 0;
   out_6726905071237571298[36] = 0;
   out_6726905071237571298[37] = 0;
   out_6726905071237571298[38] = 0;
   out_6726905071237571298[39] = 0;
   out_6726905071237571298[40] = 0;
   out_6726905071237571298[41] = 0;
   out_6726905071237571298[42] = 0;
   out_6726905071237571298[43] = 0;
   out_6726905071237571298[44] = 1;
   out_6726905071237571298[45] = 0;
   out_6726905071237571298[46] = 0;
   out_6726905071237571298[47] = 0;
   out_6726905071237571298[48] = 0;
   out_6726905071237571298[49] = 0;
   out_6726905071237571298[50] = 0;
   out_6726905071237571298[51] = 0;
   out_6726905071237571298[52] = 0;
   out_6726905071237571298[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_7572688899663191217) {
  err_fun(nom_x, delta_x, out_7572688899663191217);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6169745376034267390) {
  inv_err_fun(nom_x, true_x, out_6169745376034267390);
}
void pose_H_mod_fun(double *state, double *out_8796635023981279737) {
  H_mod_fun(state, out_8796635023981279737);
}
void pose_f_fun(double *state, double dt, double *out_3218122275266411268) {
  f_fun(state,  dt, out_3218122275266411268);
}
void pose_F_fun(double *state, double dt, double *out_865124780626581993) {
  F_fun(state,  dt, out_865124780626581993);
}
void pose_h_4(double *state, double *unused, double *out_936556799194596455) {
  h_4(state, unused, out_936556799194596455);
}
void pose_H_4(double *state, double *unused, double *out_3644116638942199002) {
  H_4(state, unused, out_3644116638942199002);
}
void pose_h_10(double *state, double *unused, double *out_4916605336058272322) {
  h_10(state, unused, out_4916605336058272322);
}
void pose_H_10(double *state, double *unused, double *out_2229635986980800214) {
  H_10(state, unused, out_2229635986980800214);
}
void pose_h_13(double *state, double *unused, double *out_3833052054837889831) {
  h_13(state, unused, out_3833052054837889831);
}
void pose_H_13(double *state, double *unused, double *out_7477872102244723026) {
  H_13(state, unused, out_7477872102244723026);
}
void pose_h_14(double *state, double *unused, double *out_6972418113377256295) {
  h_14(state, unused, out_6972418113377256295);
}
void pose_H_14(double *state, double *unused, double *out_6726905071237571298) {
  H_14(state, unused, out_6726905071237571298);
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
