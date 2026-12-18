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
void err_fun(double *nom_x, double *delta_x, double *out_3161695401928714149) {
   out_3161695401928714149[0] = delta_x[0] + nom_x[0];
   out_3161695401928714149[1] = delta_x[1] + nom_x[1];
   out_3161695401928714149[2] = delta_x[2] + nom_x[2];
   out_3161695401928714149[3] = delta_x[3] + nom_x[3];
   out_3161695401928714149[4] = delta_x[4] + nom_x[4];
   out_3161695401928714149[5] = delta_x[5] + nom_x[5];
   out_3161695401928714149[6] = delta_x[6] + nom_x[6];
   out_3161695401928714149[7] = delta_x[7] + nom_x[7];
   out_3161695401928714149[8] = delta_x[8] + nom_x[8];
   out_3161695401928714149[9] = delta_x[9] + nom_x[9];
   out_3161695401928714149[10] = delta_x[10] + nom_x[10];
   out_3161695401928714149[11] = delta_x[11] + nom_x[11];
   out_3161695401928714149[12] = delta_x[12] + nom_x[12];
   out_3161695401928714149[13] = delta_x[13] + nom_x[13];
   out_3161695401928714149[14] = delta_x[14] + nom_x[14];
   out_3161695401928714149[15] = delta_x[15] + nom_x[15];
   out_3161695401928714149[16] = delta_x[16] + nom_x[16];
   out_3161695401928714149[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4022915316220126476) {
   out_4022915316220126476[0] = -nom_x[0] + true_x[0];
   out_4022915316220126476[1] = -nom_x[1] + true_x[1];
   out_4022915316220126476[2] = -nom_x[2] + true_x[2];
   out_4022915316220126476[3] = -nom_x[3] + true_x[3];
   out_4022915316220126476[4] = -nom_x[4] + true_x[4];
   out_4022915316220126476[5] = -nom_x[5] + true_x[5];
   out_4022915316220126476[6] = -nom_x[6] + true_x[6];
   out_4022915316220126476[7] = -nom_x[7] + true_x[7];
   out_4022915316220126476[8] = -nom_x[8] + true_x[8];
   out_4022915316220126476[9] = -nom_x[9] + true_x[9];
   out_4022915316220126476[10] = -nom_x[10] + true_x[10];
   out_4022915316220126476[11] = -nom_x[11] + true_x[11];
   out_4022915316220126476[12] = -nom_x[12] + true_x[12];
   out_4022915316220126476[13] = -nom_x[13] + true_x[13];
   out_4022915316220126476[14] = -nom_x[14] + true_x[14];
   out_4022915316220126476[15] = -nom_x[15] + true_x[15];
   out_4022915316220126476[16] = -nom_x[16] + true_x[16];
   out_4022915316220126476[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_8850160037063845015) {
   out_8850160037063845015[0] = 1.0;
   out_8850160037063845015[1] = 0.0;
   out_8850160037063845015[2] = 0.0;
   out_8850160037063845015[3] = 0.0;
   out_8850160037063845015[4] = 0.0;
   out_8850160037063845015[5] = 0.0;
   out_8850160037063845015[6] = 0.0;
   out_8850160037063845015[7] = 0.0;
   out_8850160037063845015[8] = 0.0;
   out_8850160037063845015[9] = 0.0;
   out_8850160037063845015[10] = 0.0;
   out_8850160037063845015[11] = 0.0;
   out_8850160037063845015[12] = 0.0;
   out_8850160037063845015[13] = 0.0;
   out_8850160037063845015[14] = 0.0;
   out_8850160037063845015[15] = 0.0;
   out_8850160037063845015[16] = 0.0;
   out_8850160037063845015[17] = 0.0;
   out_8850160037063845015[18] = 0.0;
   out_8850160037063845015[19] = 1.0;
   out_8850160037063845015[20] = 0.0;
   out_8850160037063845015[21] = 0.0;
   out_8850160037063845015[22] = 0.0;
   out_8850160037063845015[23] = 0.0;
   out_8850160037063845015[24] = 0.0;
   out_8850160037063845015[25] = 0.0;
   out_8850160037063845015[26] = 0.0;
   out_8850160037063845015[27] = 0.0;
   out_8850160037063845015[28] = 0.0;
   out_8850160037063845015[29] = 0.0;
   out_8850160037063845015[30] = 0.0;
   out_8850160037063845015[31] = 0.0;
   out_8850160037063845015[32] = 0.0;
   out_8850160037063845015[33] = 0.0;
   out_8850160037063845015[34] = 0.0;
   out_8850160037063845015[35] = 0.0;
   out_8850160037063845015[36] = 0.0;
   out_8850160037063845015[37] = 0.0;
   out_8850160037063845015[38] = 1.0;
   out_8850160037063845015[39] = 0.0;
   out_8850160037063845015[40] = 0.0;
   out_8850160037063845015[41] = 0.0;
   out_8850160037063845015[42] = 0.0;
   out_8850160037063845015[43] = 0.0;
   out_8850160037063845015[44] = 0.0;
   out_8850160037063845015[45] = 0.0;
   out_8850160037063845015[46] = 0.0;
   out_8850160037063845015[47] = 0.0;
   out_8850160037063845015[48] = 0.0;
   out_8850160037063845015[49] = 0.0;
   out_8850160037063845015[50] = 0.0;
   out_8850160037063845015[51] = 0.0;
   out_8850160037063845015[52] = 0.0;
   out_8850160037063845015[53] = 0.0;
   out_8850160037063845015[54] = 0.0;
   out_8850160037063845015[55] = 0.0;
   out_8850160037063845015[56] = 0.0;
   out_8850160037063845015[57] = 1.0;
   out_8850160037063845015[58] = 0.0;
   out_8850160037063845015[59] = 0.0;
   out_8850160037063845015[60] = 0.0;
   out_8850160037063845015[61] = 0.0;
   out_8850160037063845015[62] = 0.0;
   out_8850160037063845015[63] = 0.0;
   out_8850160037063845015[64] = 0.0;
   out_8850160037063845015[65] = 0.0;
   out_8850160037063845015[66] = 0.0;
   out_8850160037063845015[67] = 0.0;
   out_8850160037063845015[68] = 0.0;
   out_8850160037063845015[69] = 0.0;
   out_8850160037063845015[70] = 0.0;
   out_8850160037063845015[71] = 0.0;
   out_8850160037063845015[72] = 0.0;
   out_8850160037063845015[73] = 0.0;
   out_8850160037063845015[74] = 0.0;
   out_8850160037063845015[75] = 0.0;
   out_8850160037063845015[76] = 1.0;
   out_8850160037063845015[77] = 0.0;
   out_8850160037063845015[78] = 0.0;
   out_8850160037063845015[79] = 0.0;
   out_8850160037063845015[80] = 0.0;
   out_8850160037063845015[81] = 0.0;
   out_8850160037063845015[82] = 0.0;
   out_8850160037063845015[83] = 0.0;
   out_8850160037063845015[84] = 0.0;
   out_8850160037063845015[85] = 0.0;
   out_8850160037063845015[86] = 0.0;
   out_8850160037063845015[87] = 0.0;
   out_8850160037063845015[88] = 0.0;
   out_8850160037063845015[89] = 0.0;
   out_8850160037063845015[90] = 0.0;
   out_8850160037063845015[91] = 0.0;
   out_8850160037063845015[92] = 0.0;
   out_8850160037063845015[93] = 0.0;
   out_8850160037063845015[94] = 0.0;
   out_8850160037063845015[95] = 1.0;
   out_8850160037063845015[96] = 0.0;
   out_8850160037063845015[97] = 0.0;
   out_8850160037063845015[98] = 0.0;
   out_8850160037063845015[99] = 0.0;
   out_8850160037063845015[100] = 0.0;
   out_8850160037063845015[101] = 0.0;
   out_8850160037063845015[102] = 0.0;
   out_8850160037063845015[103] = 0.0;
   out_8850160037063845015[104] = 0.0;
   out_8850160037063845015[105] = 0.0;
   out_8850160037063845015[106] = 0.0;
   out_8850160037063845015[107] = 0.0;
   out_8850160037063845015[108] = 0.0;
   out_8850160037063845015[109] = 0.0;
   out_8850160037063845015[110] = 0.0;
   out_8850160037063845015[111] = 0.0;
   out_8850160037063845015[112] = 0.0;
   out_8850160037063845015[113] = 0.0;
   out_8850160037063845015[114] = 1.0;
   out_8850160037063845015[115] = 0.0;
   out_8850160037063845015[116] = 0.0;
   out_8850160037063845015[117] = 0.0;
   out_8850160037063845015[118] = 0.0;
   out_8850160037063845015[119] = 0.0;
   out_8850160037063845015[120] = 0.0;
   out_8850160037063845015[121] = 0.0;
   out_8850160037063845015[122] = 0.0;
   out_8850160037063845015[123] = 0.0;
   out_8850160037063845015[124] = 0.0;
   out_8850160037063845015[125] = 0.0;
   out_8850160037063845015[126] = 0.0;
   out_8850160037063845015[127] = 0.0;
   out_8850160037063845015[128] = 0.0;
   out_8850160037063845015[129] = 0.0;
   out_8850160037063845015[130] = 0.0;
   out_8850160037063845015[131] = 0.0;
   out_8850160037063845015[132] = 0.0;
   out_8850160037063845015[133] = 1.0;
   out_8850160037063845015[134] = 0.0;
   out_8850160037063845015[135] = 0.0;
   out_8850160037063845015[136] = 0.0;
   out_8850160037063845015[137] = 0.0;
   out_8850160037063845015[138] = 0.0;
   out_8850160037063845015[139] = 0.0;
   out_8850160037063845015[140] = 0.0;
   out_8850160037063845015[141] = 0.0;
   out_8850160037063845015[142] = 0.0;
   out_8850160037063845015[143] = 0.0;
   out_8850160037063845015[144] = 0.0;
   out_8850160037063845015[145] = 0.0;
   out_8850160037063845015[146] = 0.0;
   out_8850160037063845015[147] = 0.0;
   out_8850160037063845015[148] = 0.0;
   out_8850160037063845015[149] = 0.0;
   out_8850160037063845015[150] = 0.0;
   out_8850160037063845015[151] = 0.0;
   out_8850160037063845015[152] = 1.0;
   out_8850160037063845015[153] = 0.0;
   out_8850160037063845015[154] = 0.0;
   out_8850160037063845015[155] = 0.0;
   out_8850160037063845015[156] = 0.0;
   out_8850160037063845015[157] = 0.0;
   out_8850160037063845015[158] = 0.0;
   out_8850160037063845015[159] = 0.0;
   out_8850160037063845015[160] = 0.0;
   out_8850160037063845015[161] = 0.0;
   out_8850160037063845015[162] = 0.0;
   out_8850160037063845015[163] = 0.0;
   out_8850160037063845015[164] = 0.0;
   out_8850160037063845015[165] = 0.0;
   out_8850160037063845015[166] = 0.0;
   out_8850160037063845015[167] = 0.0;
   out_8850160037063845015[168] = 0.0;
   out_8850160037063845015[169] = 0.0;
   out_8850160037063845015[170] = 0.0;
   out_8850160037063845015[171] = 1.0;
   out_8850160037063845015[172] = 0.0;
   out_8850160037063845015[173] = 0.0;
   out_8850160037063845015[174] = 0.0;
   out_8850160037063845015[175] = 0.0;
   out_8850160037063845015[176] = 0.0;
   out_8850160037063845015[177] = 0.0;
   out_8850160037063845015[178] = 0.0;
   out_8850160037063845015[179] = 0.0;
   out_8850160037063845015[180] = 0.0;
   out_8850160037063845015[181] = 0.0;
   out_8850160037063845015[182] = 0.0;
   out_8850160037063845015[183] = 0.0;
   out_8850160037063845015[184] = 0.0;
   out_8850160037063845015[185] = 0.0;
   out_8850160037063845015[186] = 0.0;
   out_8850160037063845015[187] = 0.0;
   out_8850160037063845015[188] = 0.0;
   out_8850160037063845015[189] = 0.0;
   out_8850160037063845015[190] = 1.0;
   out_8850160037063845015[191] = 0.0;
   out_8850160037063845015[192] = 0.0;
   out_8850160037063845015[193] = 0.0;
   out_8850160037063845015[194] = 0.0;
   out_8850160037063845015[195] = 0.0;
   out_8850160037063845015[196] = 0.0;
   out_8850160037063845015[197] = 0.0;
   out_8850160037063845015[198] = 0.0;
   out_8850160037063845015[199] = 0.0;
   out_8850160037063845015[200] = 0.0;
   out_8850160037063845015[201] = 0.0;
   out_8850160037063845015[202] = 0.0;
   out_8850160037063845015[203] = 0.0;
   out_8850160037063845015[204] = 0.0;
   out_8850160037063845015[205] = 0.0;
   out_8850160037063845015[206] = 0.0;
   out_8850160037063845015[207] = 0.0;
   out_8850160037063845015[208] = 0.0;
   out_8850160037063845015[209] = 1.0;
   out_8850160037063845015[210] = 0.0;
   out_8850160037063845015[211] = 0.0;
   out_8850160037063845015[212] = 0.0;
   out_8850160037063845015[213] = 0.0;
   out_8850160037063845015[214] = 0.0;
   out_8850160037063845015[215] = 0.0;
   out_8850160037063845015[216] = 0.0;
   out_8850160037063845015[217] = 0.0;
   out_8850160037063845015[218] = 0.0;
   out_8850160037063845015[219] = 0.0;
   out_8850160037063845015[220] = 0.0;
   out_8850160037063845015[221] = 0.0;
   out_8850160037063845015[222] = 0.0;
   out_8850160037063845015[223] = 0.0;
   out_8850160037063845015[224] = 0.0;
   out_8850160037063845015[225] = 0.0;
   out_8850160037063845015[226] = 0.0;
   out_8850160037063845015[227] = 0.0;
   out_8850160037063845015[228] = 1.0;
   out_8850160037063845015[229] = 0.0;
   out_8850160037063845015[230] = 0.0;
   out_8850160037063845015[231] = 0.0;
   out_8850160037063845015[232] = 0.0;
   out_8850160037063845015[233] = 0.0;
   out_8850160037063845015[234] = 0.0;
   out_8850160037063845015[235] = 0.0;
   out_8850160037063845015[236] = 0.0;
   out_8850160037063845015[237] = 0.0;
   out_8850160037063845015[238] = 0.0;
   out_8850160037063845015[239] = 0.0;
   out_8850160037063845015[240] = 0.0;
   out_8850160037063845015[241] = 0.0;
   out_8850160037063845015[242] = 0.0;
   out_8850160037063845015[243] = 0.0;
   out_8850160037063845015[244] = 0.0;
   out_8850160037063845015[245] = 0.0;
   out_8850160037063845015[246] = 0.0;
   out_8850160037063845015[247] = 1.0;
   out_8850160037063845015[248] = 0.0;
   out_8850160037063845015[249] = 0.0;
   out_8850160037063845015[250] = 0.0;
   out_8850160037063845015[251] = 0.0;
   out_8850160037063845015[252] = 0.0;
   out_8850160037063845015[253] = 0.0;
   out_8850160037063845015[254] = 0.0;
   out_8850160037063845015[255] = 0.0;
   out_8850160037063845015[256] = 0.0;
   out_8850160037063845015[257] = 0.0;
   out_8850160037063845015[258] = 0.0;
   out_8850160037063845015[259] = 0.0;
   out_8850160037063845015[260] = 0.0;
   out_8850160037063845015[261] = 0.0;
   out_8850160037063845015[262] = 0.0;
   out_8850160037063845015[263] = 0.0;
   out_8850160037063845015[264] = 0.0;
   out_8850160037063845015[265] = 0.0;
   out_8850160037063845015[266] = 1.0;
   out_8850160037063845015[267] = 0.0;
   out_8850160037063845015[268] = 0.0;
   out_8850160037063845015[269] = 0.0;
   out_8850160037063845015[270] = 0.0;
   out_8850160037063845015[271] = 0.0;
   out_8850160037063845015[272] = 0.0;
   out_8850160037063845015[273] = 0.0;
   out_8850160037063845015[274] = 0.0;
   out_8850160037063845015[275] = 0.0;
   out_8850160037063845015[276] = 0.0;
   out_8850160037063845015[277] = 0.0;
   out_8850160037063845015[278] = 0.0;
   out_8850160037063845015[279] = 0.0;
   out_8850160037063845015[280] = 0.0;
   out_8850160037063845015[281] = 0.0;
   out_8850160037063845015[282] = 0.0;
   out_8850160037063845015[283] = 0.0;
   out_8850160037063845015[284] = 0.0;
   out_8850160037063845015[285] = 1.0;
   out_8850160037063845015[286] = 0.0;
   out_8850160037063845015[287] = 0.0;
   out_8850160037063845015[288] = 0.0;
   out_8850160037063845015[289] = 0.0;
   out_8850160037063845015[290] = 0.0;
   out_8850160037063845015[291] = 0.0;
   out_8850160037063845015[292] = 0.0;
   out_8850160037063845015[293] = 0.0;
   out_8850160037063845015[294] = 0.0;
   out_8850160037063845015[295] = 0.0;
   out_8850160037063845015[296] = 0.0;
   out_8850160037063845015[297] = 0.0;
   out_8850160037063845015[298] = 0.0;
   out_8850160037063845015[299] = 0.0;
   out_8850160037063845015[300] = 0.0;
   out_8850160037063845015[301] = 0.0;
   out_8850160037063845015[302] = 0.0;
   out_8850160037063845015[303] = 0.0;
   out_8850160037063845015[304] = 1.0;
   out_8850160037063845015[305] = 0.0;
   out_8850160037063845015[306] = 0.0;
   out_8850160037063845015[307] = 0.0;
   out_8850160037063845015[308] = 0.0;
   out_8850160037063845015[309] = 0.0;
   out_8850160037063845015[310] = 0.0;
   out_8850160037063845015[311] = 0.0;
   out_8850160037063845015[312] = 0.0;
   out_8850160037063845015[313] = 0.0;
   out_8850160037063845015[314] = 0.0;
   out_8850160037063845015[315] = 0.0;
   out_8850160037063845015[316] = 0.0;
   out_8850160037063845015[317] = 0.0;
   out_8850160037063845015[318] = 0.0;
   out_8850160037063845015[319] = 0.0;
   out_8850160037063845015[320] = 0.0;
   out_8850160037063845015[321] = 0.0;
   out_8850160037063845015[322] = 0.0;
   out_8850160037063845015[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_4935872753909487939) {
   out_4935872753909487939[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_4935872753909487939[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_4935872753909487939[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_4935872753909487939[3] = dt*state[12] + state[3];
   out_4935872753909487939[4] = dt*state[13] + state[4];
   out_4935872753909487939[5] = dt*state[14] + state[5];
   out_4935872753909487939[6] = state[6];
   out_4935872753909487939[7] = state[7];
   out_4935872753909487939[8] = state[8];
   out_4935872753909487939[9] = state[9];
   out_4935872753909487939[10] = state[10];
   out_4935872753909487939[11] = state[11];
   out_4935872753909487939[12] = state[12];
   out_4935872753909487939[13] = state[13];
   out_4935872753909487939[14] = state[14];
   out_4935872753909487939[15] = state[15];
   out_4935872753909487939[16] = state[16];
   out_4935872753909487939[17] = state[17];
}
void F_fun(double *state, double dt, double *out_726780338820488346) {
   out_726780338820488346[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_726780338820488346[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_726780338820488346[2] = 0;
   out_726780338820488346[3] = 0;
   out_726780338820488346[4] = 0;
   out_726780338820488346[5] = 0;
   out_726780338820488346[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_726780338820488346[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_726780338820488346[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_726780338820488346[9] = 0;
   out_726780338820488346[10] = 0;
   out_726780338820488346[11] = 0;
   out_726780338820488346[12] = 0;
   out_726780338820488346[13] = 0;
   out_726780338820488346[14] = 0;
   out_726780338820488346[15] = 0;
   out_726780338820488346[16] = 0;
   out_726780338820488346[17] = 0;
   out_726780338820488346[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_726780338820488346[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_726780338820488346[20] = 0;
   out_726780338820488346[21] = 0;
   out_726780338820488346[22] = 0;
   out_726780338820488346[23] = 0;
   out_726780338820488346[24] = 0;
   out_726780338820488346[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_726780338820488346[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_726780338820488346[27] = 0;
   out_726780338820488346[28] = 0;
   out_726780338820488346[29] = 0;
   out_726780338820488346[30] = 0;
   out_726780338820488346[31] = 0;
   out_726780338820488346[32] = 0;
   out_726780338820488346[33] = 0;
   out_726780338820488346[34] = 0;
   out_726780338820488346[35] = 0;
   out_726780338820488346[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_726780338820488346[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_726780338820488346[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_726780338820488346[39] = 0;
   out_726780338820488346[40] = 0;
   out_726780338820488346[41] = 0;
   out_726780338820488346[42] = 0;
   out_726780338820488346[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_726780338820488346[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_726780338820488346[45] = 0;
   out_726780338820488346[46] = 0;
   out_726780338820488346[47] = 0;
   out_726780338820488346[48] = 0;
   out_726780338820488346[49] = 0;
   out_726780338820488346[50] = 0;
   out_726780338820488346[51] = 0;
   out_726780338820488346[52] = 0;
   out_726780338820488346[53] = 0;
   out_726780338820488346[54] = 0;
   out_726780338820488346[55] = 0;
   out_726780338820488346[56] = 0;
   out_726780338820488346[57] = 1;
   out_726780338820488346[58] = 0;
   out_726780338820488346[59] = 0;
   out_726780338820488346[60] = 0;
   out_726780338820488346[61] = 0;
   out_726780338820488346[62] = 0;
   out_726780338820488346[63] = 0;
   out_726780338820488346[64] = 0;
   out_726780338820488346[65] = 0;
   out_726780338820488346[66] = dt;
   out_726780338820488346[67] = 0;
   out_726780338820488346[68] = 0;
   out_726780338820488346[69] = 0;
   out_726780338820488346[70] = 0;
   out_726780338820488346[71] = 0;
   out_726780338820488346[72] = 0;
   out_726780338820488346[73] = 0;
   out_726780338820488346[74] = 0;
   out_726780338820488346[75] = 0;
   out_726780338820488346[76] = 1;
   out_726780338820488346[77] = 0;
   out_726780338820488346[78] = 0;
   out_726780338820488346[79] = 0;
   out_726780338820488346[80] = 0;
   out_726780338820488346[81] = 0;
   out_726780338820488346[82] = 0;
   out_726780338820488346[83] = 0;
   out_726780338820488346[84] = 0;
   out_726780338820488346[85] = dt;
   out_726780338820488346[86] = 0;
   out_726780338820488346[87] = 0;
   out_726780338820488346[88] = 0;
   out_726780338820488346[89] = 0;
   out_726780338820488346[90] = 0;
   out_726780338820488346[91] = 0;
   out_726780338820488346[92] = 0;
   out_726780338820488346[93] = 0;
   out_726780338820488346[94] = 0;
   out_726780338820488346[95] = 1;
   out_726780338820488346[96] = 0;
   out_726780338820488346[97] = 0;
   out_726780338820488346[98] = 0;
   out_726780338820488346[99] = 0;
   out_726780338820488346[100] = 0;
   out_726780338820488346[101] = 0;
   out_726780338820488346[102] = 0;
   out_726780338820488346[103] = 0;
   out_726780338820488346[104] = dt;
   out_726780338820488346[105] = 0;
   out_726780338820488346[106] = 0;
   out_726780338820488346[107] = 0;
   out_726780338820488346[108] = 0;
   out_726780338820488346[109] = 0;
   out_726780338820488346[110] = 0;
   out_726780338820488346[111] = 0;
   out_726780338820488346[112] = 0;
   out_726780338820488346[113] = 0;
   out_726780338820488346[114] = 1;
   out_726780338820488346[115] = 0;
   out_726780338820488346[116] = 0;
   out_726780338820488346[117] = 0;
   out_726780338820488346[118] = 0;
   out_726780338820488346[119] = 0;
   out_726780338820488346[120] = 0;
   out_726780338820488346[121] = 0;
   out_726780338820488346[122] = 0;
   out_726780338820488346[123] = 0;
   out_726780338820488346[124] = 0;
   out_726780338820488346[125] = 0;
   out_726780338820488346[126] = 0;
   out_726780338820488346[127] = 0;
   out_726780338820488346[128] = 0;
   out_726780338820488346[129] = 0;
   out_726780338820488346[130] = 0;
   out_726780338820488346[131] = 0;
   out_726780338820488346[132] = 0;
   out_726780338820488346[133] = 1;
   out_726780338820488346[134] = 0;
   out_726780338820488346[135] = 0;
   out_726780338820488346[136] = 0;
   out_726780338820488346[137] = 0;
   out_726780338820488346[138] = 0;
   out_726780338820488346[139] = 0;
   out_726780338820488346[140] = 0;
   out_726780338820488346[141] = 0;
   out_726780338820488346[142] = 0;
   out_726780338820488346[143] = 0;
   out_726780338820488346[144] = 0;
   out_726780338820488346[145] = 0;
   out_726780338820488346[146] = 0;
   out_726780338820488346[147] = 0;
   out_726780338820488346[148] = 0;
   out_726780338820488346[149] = 0;
   out_726780338820488346[150] = 0;
   out_726780338820488346[151] = 0;
   out_726780338820488346[152] = 1;
   out_726780338820488346[153] = 0;
   out_726780338820488346[154] = 0;
   out_726780338820488346[155] = 0;
   out_726780338820488346[156] = 0;
   out_726780338820488346[157] = 0;
   out_726780338820488346[158] = 0;
   out_726780338820488346[159] = 0;
   out_726780338820488346[160] = 0;
   out_726780338820488346[161] = 0;
   out_726780338820488346[162] = 0;
   out_726780338820488346[163] = 0;
   out_726780338820488346[164] = 0;
   out_726780338820488346[165] = 0;
   out_726780338820488346[166] = 0;
   out_726780338820488346[167] = 0;
   out_726780338820488346[168] = 0;
   out_726780338820488346[169] = 0;
   out_726780338820488346[170] = 0;
   out_726780338820488346[171] = 1;
   out_726780338820488346[172] = 0;
   out_726780338820488346[173] = 0;
   out_726780338820488346[174] = 0;
   out_726780338820488346[175] = 0;
   out_726780338820488346[176] = 0;
   out_726780338820488346[177] = 0;
   out_726780338820488346[178] = 0;
   out_726780338820488346[179] = 0;
   out_726780338820488346[180] = 0;
   out_726780338820488346[181] = 0;
   out_726780338820488346[182] = 0;
   out_726780338820488346[183] = 0;
   out_726780338820488346[184] = 0;
   out_726780338820488346[185] = 0;
   out_726780338820488346[186] = 0;
   out_726780338820488346[187] = 0;
   out_726780338820488346[188] = 0;
   out_726780338820488346[189] = 0;
   out_726780338820488346[190] = 1;
   out_726780338820488346[191] = 0;
   out_726780338820488346[192] = 0;
   out_726780338820488346[193] = 0;
   out_726780338820488346[194] = 0;
   out_726780338820488346[195] = 0;
   out_726780338820488346[196] = 0;
   out_726780338820488346[197] = 0;
   out_726780338820488346[198] = 0;
   out_726780338820488346[199] = 0;
   out_726780338820488346[200] = 0;
   out_726780338820488346[201] = 0;
   out_726780338820488346[202] = 0;
   out_726780338820488346[203] = 0;
   out_726780338820488346[204] = 0;
   out_726780338820488346[205] = 0;
   out_726780338820488346[206] = 0;
   out_726780338820488346[207] = 0;
   out_726780338820488346[208] = 0;
   out_726780338820488346[209] = 1;
   out_726780338820488346[210] = 0;
   out_726780338820488346[211] = 0;
   out_726780338820488346[212] = 0;
   out_726780338820488346[213] = 0;
   out_726780338820488346[214] = 0;
   out_726780338820488346[215] = 0;
   out_726780338820488346[216] = 0;
   out_726780338820488346[217] = 0;
   out_726780338820488346[218] = 0;
   out_726780338820488346[219] = 0;
   out_726780338820488346[220] = 0;
   out_726780338820488346[221] = 0;
   out_726780338820488346[222] = 0;
   out_726780338820488346[223] = 0;
   out_726780338820488346[224] = 0;
   out_726780338820488346[225] = 0;
   out_726780338820488346[226] = 0;
   out_726780338820488346[227] = 0;
   out_726780338820488346[228] = 1;
   out_726780338820488346[229] = 0;
   out_726780338820488346[230] = 0;
   out_726780338820488346[231] = 0;
   out_726780338820488346[232] = 0;
   out_726780338820488346[233] = 0;
   out_726780338820488346[234] = 0;
   out_726780338820488346[235] = 0;
   out_726780338820488346[236] = 0;
   out_726780338820488346[237] = 0;
   out_726780338820488346[238] = 0;
   out_726780338820488346[239] = 0;
   out_726780338820488346[240] = 0;
   out_726780338820488346[241] = 0;
   out_726780338820488346[242] = 0;
   out_726780338820488346[243] = 0;
   out_726780338820488346[244] = 0;
   out_726780338820488346[245] = 0;
   out_726780338820488346[246] = 0;
   out_726780338820488346[247] = 1;
   out_726780338820488346[248] = 0;
   out_726780338820488346[249] = 0;
   out_726780338820488346[250] = 0;
   out_726780338820488346[251] = 0;
   out_726780338820488346[252] = 0;
   out_726780338820488346[253] = 0;
   out_726780338820488346[254] = 0;
   out_726780338820488346[255] = 0;
   out_726780338820488346[256] = 0;
   out_726780338820488346[257] = 0;
   out_726780338820488346[258] = 0;
   out_726780338820488346[259] = 0;
   out_726780338820488346[260] = 0;
   out_726780338820488346[261] = 0;
   out_726780338820488346[262] = 0;
   out_726780338820488346[263] = 0;
   out_726780338820488346[264] = 0;
   out_726780338820488346[265] = 0;
   out_726780338820488346[266] = 1;
   out_726780338820488346[267] = 0;
   out_726780338820488346[268] = 0;
   out_726780338820488346[269] = 0;
   out_726780338820488346[270] = 0;
   out_726780338820488346[271] = 0;
   out_726780338820488346[272] = 0;
   out_726780338820488346[273] = 0;
   out_726780338820488346[274] = 0;
   out_726780338820488346[275] = 0;
   out_726780338820488346[276] = 0;
   out_726780338820488346[277] = 0;
   out_726780338820488346[278] = 0;
   out_726780338820488346[279] = 0;
   out_726780338820488346[280] = 0;
   out_726780338820488346[281] = 0;
   out_726780338820488346[282] = 0;
   out_726780338820488346[283] = 0;
   out_726780338820488346[284] = 0;
   out_726780338820488346[285] = 1;
   out_726780338820488346[286] = 0;
   out_726780338820488346[287] = 0;
   out_726780338820488346[288] = 0;
   out_726780338820488346[289] = 0;
   out_726780338820488346[290] = 0;
   out_726780338820488346[291] = 0;
   out_726780338820488346[292] = 0;
   out_726780338820488346[293] = 0;
   out_726780338820488346[294] = 0;
   out_726780338820488346[295] = 0;
   out_726780338820488346[296] = 0;
   out_726780338820488346[297] = 0;
   out_726780338820488346[298] = 0;
   out_726780338820488346[299] = 0;
   out_726780338820488346[300] = 0;
   out_726780338820488346[301] = 0;
   out_726780338820488346[302] = 0;
   out_726780338820488346[303] = 0;
   out_726780338820488346[304] = 1;
   out_726780338820488346[305] = 0;
   out_726780338820488346[306] = 0;
   out_726780338820488346[307] = 0;
   out_726780338820488346[308] = 0;
   out_726780338820488346[309] = 0;
   out_726780338820488346[310] = 0;
   out_726780338820488346[311] = 0;
   out_726780338820488346[312] = 0;
   out_726780338820488346[313] = 0;
   out_726780338820488346[314] = 0;
   out_726780338820488346[315] = 0;
   out_726780338820488346[316] = 0;
   out_726780338820488346[317] = 0;
   out_726780338820488346[318] = 0;
   out_726780338820488346[319] = 0;
   out_726780338820488346[320] = 0;
   out_726780338820488346[321] = 0;
   out_726780338820488346[322] = 0;
   out_726780338820488346[323] = 1;
}
void h_4(double *state, double *unused, double *out_379796861903153425) {
   out_379796861903153425[0] = state[6] + state[9];
   out_379796861903153425[1] = state[7] + state[10];
   out_379796861903153425[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_8842423034590993994) {
   out_8842423034590993994[0] = 0;
   out_8842423034590993994[1] = 0;
   out_8842423034590993994[2] = 0;
   out_8842423034590993994[3] = 0;
   out_8842423034590993994[4] = 0;
   out_8842423034590993994[5] = 0;
   out_8842423034590993994[6] = 1;
   out_8842423034590993994[7] = 0;
   out_8842423034590993994[8] = 0;
   out_8842423034590993994[9] = 1;
   out_8842423034590993994[10] = 0;
   out_8842423034590993994[11] = 0;
   out_8842423034590993994[12] = 0;
   out_8842423034590993994[13] = 0;
   out_8842423034590993994[14] = 0;
   out_8842423034590993994[15] = 0;
   out_8842423034590993994[16] = 0;
   out_8842423034590993994[17] = 0;
   out_8842423034590993994[18] = 0;
   out_8842423034590993994[19] = 0;
   out_8842423034590993994[20] = 0;
   out_8842423034590993994[21] = 0;
   out_8842423034590993994[22] = 0;
   out_8842423034590993994[23] = 0;
   out_8842423034590993994[24] = 0;
   out_8842423034590993994[25] = 1;
   out_8842423034590993994[26] = 0;
   out_8842423034590993994[27] = 0;
   out_8842423034590993994[28] = 1;
   out_8842423034590993994[29] = 0;
   out_8842423034590993994[30] = 0;
   out_8842423034590993994[31] = 0;
   out_8842423034590993994[32] = 0;
   out_8842423034590993994[33] = 0;
   out_8842423034590993994[34] = 0;
   out_8842423034590993994[35] = 0;
   out_8842423034590993994[36] = 0;
   out_8842423034590993994[37] = 0;
   out_8842423034590993994[38] = 0;
   out_8842423034590993994[39] = 0;
   out_8842423034590993994[40] = 0;
   out_8842423034590993994[41] = 0;
   out_8842423034590993994[42] = 0;
   out_8842423034590993994[43] = 0;
   out_8842423034590993994[44] = 1;
   out_8842423034590993994[45] = 0;
   out_8842423034590993994[46] = 0;
   out_8842423034590993994[47] = 1;
   out_8842423034590993994[48] = 0;
   out_8842423034590993994[49] = 0;
   out_8842423034590993994[50] = 0;
   out_8842423034590993994[51] = 0;
   out_8842423034590993994[52] = 0;
   out_8842423034590993994[53] = 0;
}
void h_10(double *state, double *unused, double *out_1242570471947012129) {
   out_1242570471947012129[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_1242570471947012129[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_1242570471947012129[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_4554946350669895100) {
   out_4554946350669895100[0] = 0;
   out_4554946350669895100[1] = 9.8100000000000005*cos(state[1]);
   out_4554946350669895100[2] = 0;
   out_4554946350669895100[3] = 0;
   out_4554946350669895100[4] = -state[8];
   out_4554946350669895100[5] = state[7];
   out_4554946350669895100[6] = 0;
   out_4554946350669895100[7] = state[5];
   out_4554946350669895100[8] = -state[4];
   out_4554946350669895100[9] = 0;
   out_4554946350669895100[10] = 0;
   out_4554946350669895100[11] = 0;
   out_4554946350669895100[12] = 1;
   out_4554946350669895100[13] = 0;
   out_4554946350669895100[14] = 0;
   out_4554946350669895100[15] = 1;
   out_4554946350669895100[16] = 0;
   out_4554946350669895100[17] = 0;
   out_4554946350669895100[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_4554946350669895100[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_4554946350669895100[20] = 0;
   out_4554946350669895100[21] = state[8];
   out_4554946350669895100[22] = 0;
   out_4554946350669895100[23] = -state[6];
   out_4554946350669895100[24] = -state[5];
   out_4554946350669895100[25] = 0;
   out_4554946350669895100[26] = state[3];
   out_4554946350669895100[27] = 0;
   out_4554946350669895100[28] = 0;
   out_4554946350669895100[29] = 0;
   out_4554946350669895100[30] = 0;
   out_4554946350669895100[31] = 1;
   out_4554946350669895100[32] = 0;
   out_4554946350669895100[33] = 0;
   out_4554946350669895100[34] = 1;
   out_4554946350669895100[35] = 0;
   out_4554946350669895100[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_4554946350669895100[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_4554946350669895100[38] = 0;
   out_4554946350669895100[39] = -state[7];
   out_4554946350669895100[40] = state[6];
   out_4554946350669895100[41] = 0;
   out_4554946350669895100[42] = state[4];
   out_4554946350669895100[43] = -state[3];
   out_4554946350669895100[44] = 0;
   out_4554946350669895100[45] = 0;
   out_4554946350669895100[46] = 0;
   out_4554946350669895100[47] = 0;
   out_4554946350669895100[48] = 0;
   out_4554946350669895100[49] = 0;
   out_4554946350669895100[50] = 1;
   out_4554946350669895100[51] = 0;
   out_4554946350669895100[52] = 0;
   out_4554946350669895100[53] = 1;
}
void h_13(double *state, double *unused, double *out_3536093260527639602) {
   out_3536093260527639602[0] = state[3];
   out_3536093260527639602[1] = state[4];
   out_3536093260527639602[2] = state[5];
}
void H_13(double *state, double *unused, double *out_1231791826274293065) {
   out_1231791826274293065[0] = 0;
   out_1231791826274293065[1] = 0;
   out_1231791826274293065[2] = 0;
   out_1231791826274293065[3] = 1;
   out_1231791826274293065[4] = 0;
   out_1231791826274293065[5] = 0;
   out_1231791826274293065[6] = 0;
   out_1231791826274293065[7] = 0;
   out_1231791826274293065[8] = 0;
   out_1231791826274293065[9] = 0;
   out_1231791826274293065[10] = 0;
   out_1231791826274293065[11] = 0;
   out_1231791826274293065[12] = 0;
   out_1231791826274293065[13] = 0;
   out_1231791826274293065[14] = 0;
   out_1231791826274293065[15] = 0;
   out_1231791826274293065[16] = 0;
   out_1231791826274293065[17] = 0;
   out_1231791826274293065[18] = 0;
   out_1231791826274293065[19] = 0;
   out_1231791826274293065[20] = 0;
   out_1231791826274293065[21] = 0;
   out_1231791826274293065[22] = 1;
   out_1231791826274293065[23] = 0;
   out_1231791826274293065[24] = 0;
   out_1231791826274293065[25] = 0;
   out_1231791826274293065[26] = 0;
   out_1231791826274293065[27] = 0;
   out_1231791826274293065[28] = 0;
   out_1231791826274293065[29] = 0;
   out_1231791826274293065[30] = 0;
   out_1231791826274293065[31] = 0;
   out_1231791826274293065[32] = 0;
   out_1231791826274293065[33] = 0;
   out_1231791826274293065[34] = 0;
   out_1231791826274293065[35] = 0;
   out_1231791826274293065[36] = 0;
   out_1231791826274293065[37] = 0;
   out_1231791826274293065[38] = 0;
   out_1231791826274293065[39] = 0;
   out_1231791826274293065[40] = 0;
   out_1231791826274293065[41] = 1;
   out_1231791826274293065[42] = 0;
   out_1231791826274293065[43] = 0;
   out_1231791826274293065[44] = 0;
   out_1231791826274293065[45] = 0;
   out_1231791826274293065[46] = 0;
   out_1231791826274293065[47] = 0;
   out_1231791826274293065[48] = 0;
   out_1231791826274293065[49] = 0;
   out_1231791826274293065[50] = 0;
   out_1231791826274293065[51] = 0;
   out_1231791826274293065[52] = 0;
   out_1231791826274293065[53] = 0;
}
void h_14(double *state, double *unused, double *out_1908636444250280727) {
   out_1908636444250280727[0] = state[6];
   out_1908636444250280727[1] = state[7];
   out_1908636444250280727[2] = state[8];
}
void H_14(double *state, double *unused, double *out_6521532606823185326) {
   out_6521532606823185326[0] = 0;
   out_6521532606823185326[1] = 0;
   out_6521532606823185326[2] = 0;
   out_6521532606823185326[3] = 0;
   out_6521532606823185326[4] = 0;
   out_6521532606823185326[5] = 0;
   out_6521532606823185326[6] = 1;
   out_6521532606823185326[7] = 0;
   out_6521532606823185326[8] = 0;
   out_6521532606823185326[9] = 0;
   out_6521532606823185326[10] = 0;
   out_6521532606823185326[11] = 0;
   out_6521532606823185326[12] = 0;
   out_6521532606823185326[13] = 0;
   out_6521532606823185326[14] = 0;
   out_6521532606823185326[15] = 0;
   out_6521532606823185326[16] = 0;
   out_6521532606823185326[17] = 0;
   out_6521532606823185326[18] = 0;
   out_6521532606823185326[19] = 0;
   out_6521532606823185326[20] = 0;
   out_6521532606823185326[21] = 0;
   out_6521532606823185326[22] = 0;
   out_6521532606823185326[23] = 0;
   out_6521532606823185326[24] = 0;
   out_6521532606823185326[25] = 1;
   out_6521532606823185326[26] = 0;
   out_6521532606823185326[27] = 0;
   out_6521532606823185326[28] = 0;
   out_6521532606823185326[29] = 0;
   out_6521532606823185326[30] = 0;
   out_6521532606823185326[31] = 0;
   out_6521532606823185326[32] = 0;
   out_6521532606823185326[33] = 0;
   out_6521532606823185326[34] = 0;
   out_6521532606823185326[35] = 0;
   out_6521532606823185326[36] = 0;
   out_6521532606823185326[37] = 0;
   out_6521532606823185326[38] = 0;
   out_6521532606823185326[39] = 0;
   out_6521532606823185326[40] = 0;
   out_6521532606823185326[41] = 0;
   out_6521532606823185326[42] = 0;
   out_6521532606823185326[43] = 0;
   out_6521532606823185326[44] = 1;
   out_6521532606823185326[45] = 0;
   out_6521532606823185326[46] = 0;
   out_6521532606823185326[47] = 0;
   out_6521532606823185326[48] = 0;
   out_6521532606823185326[49] = 0;
   out_6521532606823185326[50] = 0;
   out_6521532606823185326[51] = 0;
   out_6521532606823185326[52] = 0;
   out_6521532606823185326[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_3161695401928714149) {
  err_fun(nom_x, delta_x, out_3161695401928714149);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4022915316220126476) {
  inv_err_fun(nom_x, true_x, out_4022915316220126476);
}
void pose_H_mod_fun(double *state, double *out_8850160037063845015) {
  H_mod_fun(state, out_8850160037063845015);
}
void pose_f_fun(double *state, double dt, double *out_4935872753909487939) {
  f_fun(state,  dt, out_4935872753909487939);
}
void pose_F_fun(double *state, double dt, double *out_726780338820488346) {
  F_fun(state,  dt, out_726780338820488346);
}
void pose_h_4(double *state, double *unused, double *out_379796861903153425) {
  h_4(state, unused, out_379796861903153425);
}
void pose_H_4(double *state, double *unused, double *out_8842423034590993994) {
  H_4(state, unused, out_8842423034590993994);
}
void pose_h_10(double *state, double *unused, double *out_1242570471947012129) {
  h_10(state, unused, out_1242570471947012129);
}
void pose_H_10(double *state, double *unused, double *out_4554946350669895100) {
  H_10(state, unused, out_4554946350669895100);
}
void pose_h_13(double *state, double *unused, double *out_3536093260527639602) {
  h_13(state, unused, out_3536093260527639602);
}
void pose_H_13(double *state, double *unused, double *out_1231791826274293065) {
  H_13(state, unused, out_1231791826274293065);
}
void pose_h_14(double *state, double *unused, double *out_1908636444250280727) {
  h_14(state, unused, out_1908636444250280727);
}
void pose_H_14(double *state, double *unused, double *out_6521532606823185326) {
  H_14(state, unused, out_6521532606823185326);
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
