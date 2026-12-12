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
void err_fun(double *nom_x, double *delta_x, double *out_5752392521994120541) {
   out_5752392521994120541[0] = delta_x[0] + nom_x[0];
   out_5752392521994120541[1] = delta_x[1] + nom_x[1];
   out_5752392521994120541[2] = delta_x[2] + nom_x[2];
   out_5752392521994120541[3] = delta_x[3] + nom_x[3];
   out_5752392521994120541[4] = delta_x[4] + nom_x[4];
   out_5752392521994120541[5] = delta_x[5] + nom_x[5];
   out_5752392521994120541[6] = delta_x[6] + nom_x[6];
   out_5752392521994120541[7] = delta_x[7] + nom_x[7];
   out_5752392521994120541[8] = delta_x[8] + nom_x[8];
   out_5752392521994120541[9] = delta_x[9] + nom_x[9];
   out_5752392521994120541[10] = delta_x[10] + nom_x[10];
   out_5752392521994120541[11] = delta_x[11] + nom_x[11];
   out_5752392521994120541[12] = delta_x[12] + nom_x[12];
   out_5752392521994120541[13] = delta_x[13] + nom_x[13];
   out_5752392521994120541[14] = delta_x[14] + nom_x[14];
   out_5752392521994120541[15] = delta_x[15] + nom_x[15];
   out_5752392521994120541[16] = delta_x[16] + nom_x[16];
   out_5752392521994120541[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6358364182799037904) {
   out_6358364182799037904[0] = -nom_x[0] + true_x[0];
   out_6358364182799037904[1] = -nom_x[1] + true_x[1];
   out_6358364182799037904[2] = -nom_x[2] + true_x[2];
   out_6358364182799037904[3] = -nom_x[3] + true_x[3];
   out_6358364182799037904[4] = -nom_x[4] + true_x[4];
   out_6358364182799037904[5] = -nom_x[5] + true_x[5];
   out_6358364182799037904[6] = -nom_x[6] + true_x[6];
   out_6358364182799037904[7] = -nom_x[7] + true_x[7];
   out_6358364182799037904[8] = -nom_x[8] + true_x[8];
   out_6358364182799037904[9] = -nom_x[9] + true_x[9];
   out_6358364182799037904[10] = -nom_x[10] + true_x[10];
   out_6358364182799037904[11] = -nom_x[11] + true_x[11];
   out_6358364182799037904[12] = -nom_x[12] + true_x[12];
   out_6358364182799037904[13] = -nom_x[13] + true_x[13];
   out_6358364182799037904[14] = -nom_x[14] + true_x[14];
   out_6358364182799037904[15] = -nom_x[15] + true_x[15];
   out_6358364182799037904[16] = -nom_x[16] + true_x[16];
   out_6358364182799037904[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_5698428767427890214) {
   out_5698428767427890214[0] = 1.0;
   out_5698428767427890214[1] = 0.0;
   out_5698428767427890214[2] = 0.0;
   out_5698428767427890214[3] = 0.0;
   out_5698428767427890214[4] = 0.0;
   out_5698428767427890214[5] = 0.0;
   out_5698428767427890214[6] = 0.0;
   out_5698428767427890214[7] = 0.0;
   out_5698428767427890214[8] = 0.0;
   out_5698428767427890214[9] = 0.0;
   out_5698428767427890214[10] = 0.0;
   out_5698428767427890214[11] = 0.0;
   out_5698428767427890214[12] = 0.0;
   out_5698428767427890214[13] = 0.0;
   out_5698428767427890214[14] = 0.0;
   out_5698428767427890214[15] = 0.0;
   out_5698428767427890214[16] = 0.0;
   out_5698428767427890214[17] = 0.0;
   out_5698428767427890214[18] = 0.0;
   out_5698428767427890214[19] = 1.0;
   out_5698428767427890214[20] = 0.0;
   out_5698428767427890214[21] = 0.0;
   out_5698428767427890214[22] = 0.0;
   out_5698428767427890214[23] = 0.0;
   out_5698428767427890214[24] = 0.0;
   out_5698428767427890214[25] = 0.0;
   out_5698428767427890214[26] = 0.0;
   out_5698428767427890214[27] = 0.0;
   out_5698428767427890214[28] = 0.0;
   out_5698428767427890214[29] = 0.0;
   out_5698428767427890214[30] = 0.0;
   out_5698428767427890214[31] = 0.0;
   out_5698428767427890214[32] = 0.0;
   out_5698428767427890214[33] = 0.0;
   out_5698428767427890214[34] = 0.0;
   out_5698428767427890214[35] = 0.0;
   out_5698428767427890214[36] = 0.0;
   out_5698428767427890214[37] = 0.0;
   out_5698428767427890214[38] = 1.0;
   out_5698428767427890214[39] = 0.0;
   out_5698428767427890214[40] = 0.0;
   out_5698428767427890214[41] = 0.0;
   out_5698428767427890214[42] = 0.0;
   out_5698428767427890214[43] = 0.0;
   out_5698428767427890214[44] = 0.0;
   out_5698428767427890214[45] = 0.0;
   out_5698428767427890214[46] = 0.0;
   out_5698428767427890214[47] = 0.0;
   out_5698428767427890214[48] = 0.0;
   out_5698428767427890214[49] = 0.0;
   out_5698428767427890214[50] = 0.0;
   out_5698428767427890214[51] = 0.0;
   out_5698428767427890214[52] = 0.0;
   out_5698428767427890214[53] = 0.0;
   out_5698428767427890214[54] = 0.0;
   out_5698428767427890214[55] = 0.0;
   out_5698428767427890214[56] = 0.0;
   out_5698428767427890214[57] = 1.0;
   out_5698428767427890214[58] = 0.0;
   out_5698428767427890214[59] = 0.0;
   out_5698428767427890214[60] = 0.0;
   out_5698428767427890214[61] = 0.0;
   out_5698428767427890214[62] = 0.0;
   out_5698428767427890214[63] = 0.0;
   out_5698428767427890214[64] = 0.0;
   out_5698428767427890214[65] = 0.0;
   out_5698428767427890214[66] = 0.0;
   out_5698428767427890214[67] = 0.0;
   out_5698428767427890214[68] = 0.0;
   out_5698428767427890214[69] = 0.0;
   out_5698428767427890214[70] = 0.0;
   out_5698428767427890214[71] = 0.0;
   out_5698428767427890214[72] = 0.0;
   out_5698428767427890214[73] = 0.0;
   out_5698428767427890214[74] = 0.0;
   out_5698428767427890214[75] = 0.0;
   out_5698428767427890214[76] = 1.0;
   out_5698428767427890214[77] = 0.0;
   out_5698428767427890214[78] = 0.0;
   out_5698428767427890214[79] = 0.0;
   out_5698428767427890214[80] = 0.0;
   out_5698428767427890214[81] = 0.0;
   out_5698428767427890214[82] = 0.0;
   out_5698428767427890214[83] = 0.0;
   out_5698428767427890214[84] = 0.0;
   out_5698428767427890214[85] = 0.0;
   out_5698428767427890214[86] = 0.0;
   out_5698428767427890214[87] = 0.0;
   out_5698428767427890214[88] = 0.0;
   out_5698428767427890214[89] = 0.0;
   out_5698428767427890214[90] = 0.0;
   out_5698428767427890214[91] = 0.0;
   out_5698428767427890214[92] = 0.0;
   out_5698428767427890214[93] = 0.0;
   out_5698428767427890214[94] = 0.0;
   out_5698428767427890214[95] = 1.0;
   out_5698428767427890214[96] = 0.0;
   out_5698428767427890214[97] = 0.0;
   out_5698428767427890214[98] = 0.0;
   out_5698428767427890214[99] = 0.0;
   out_5698428767427890214[100] = 0.0;
   out_5698428767427890214[101] = 0.0;
   out_5698428767427890214[102] = 0.0;
   out_5698428767427890214[103] = 0.0;
   out_5698428767427890214[104] = 0.0;
   out_5698428767427890214[105] = 0.0;
   out_5698428767427890214[106] = 0.0;
   out_5698428767427890214[107] = 0.0;
   out_5698428767427890214[108] = 0.0;
   out_5698428767427890214[109] = 0.0;
   out_5698428767427890214[110] = 0.0;
   out_5698428767427890214[111] = 0.0;
   out_5698428767427890214[112] = 0.0;
   out_5698428767427890214[113] = 0.0;
   out_5698428767427890214[114] = 1.0;
   out_5698428767427890214[115] = 0.0;
   out_5698428767427890214[116] = 0.0;
   out_5698428767427890214[117] = 0.0;
   out_5698428767427890214[118] = 0.0;
   out_5698428767427890214[119] = 0.0;
   out_5698428767427890214[120] = 0.0;
   out_5698428767427890214[121] = 0.0;
   out_5698428767427890214[122] = 0.0;
   out_5698428767427890214[123] = 0.0;
   out_5698428767427890214[124] = 0.0;
   out_5698428767427890214[125] = 0.0;
   out_5698428767427890214[126] = 0.0;
   out_5698428767427890214[127] = 0.0;
   out_5698428767427890214[128] = 0.0;
   out_5698428767427890214[129] = 0.0;
   out_5698428767427890214[130] = 0.0;
   out_5698428767427890214[131] = 0.0;
   out_5698428767427890214[132] = 0.0;
   out_5698428767427890214[133] = 1.0;
   out_5698428767427890214[134] = 0.0;
   out_5698428767427890214[135] = 0.0;
   out_5698428767427890214[136] = 0.0;
   out_5698428767427890214[137] = 0.0;
   out_5698428767427890214[138] = 0.0;
   out_5698428767427890214[139] = 0.0;
   out_5698428767427890214[140] = 0.0;
   out_5698428767427890214[141] = 0.0;
   out_5698428767427890214[142] = 0.0;
   out_5698428767427890214[143] = 0.0;
   out_5698428767427890214[144] = 0.0;
   out_5698428767427890214[145] = 0.0;
   out_5698428767427890214[146] = 0.0;
   out_5698428767427890214[147] = 0.0;
   out_5698428767427890214[148] = 0.0;
   out_5698428767427890214[149] = 0.0;
   out_5698428767427890214[150] = 0.0;
   out_5698428767427890214[151] = 0.0;
   out_5698428767427890214[152] = 1.0;
   out_5698428767427890214[153] = 0.0;
   out_5698428767427890214[154] = 0.0;
   out_5698428767427890214[155] = 0.0;
   out_5698428767427890214[156] = 0.0;
   out_5698428767427890214[157] = 0.0;
   out_5698428767427890214[158] = 0.0;
   out_5698428767427890214[159] = 0.0;
   out_5698428767427890214[160] = 0.0;
   out_5698428767427890214[161] = 0.0;
   out_5698428767427890214[162] = 0.0;
   out_5698428767427890214[163] = 0.0;
   out_5698428767427890214[164] = 0.0;
   out_5698428767427890214[165] = 0.0;
   out_5698428767427890214[166] = 0.0;
   out_5698428767427890214[167] = 0.0;
   out_5698428767427890214[168] = 0.0;
   out_5698428767427890214[169] = 0.0;
   out_5698428767427890214[170] = 0.0;
   out_5698428767427890214[171] = 1.0;
   out_5698428767427890214[172] = 0.0;
   out_5698428767427890214[173] = 0.0;
   out_5698428767427890214[174] = 0.0;
   out_5698428767427890214[175] = 0.0;
   out_5698428767427890214[176] = 0.0;
   out_5698428767427890214[177] = 0.0;
   out_5698428767427890214[178] = 0.0;
   out_5698428767427890214[179] = 0.0;
   out_5698428767427890214[180] = 0.0;
   out_5698428767427890214[181] = 0.0;
   out_5698428767427890214[182] = 0.0;
   out_5698428767427890214[183] = 0.0;
   out_5698428767427890214[184] = 0.0;
   out_5698428767427890214[185] = 0.0;
   out_5698428767427890214[186] = 0.0;
   out_5698428767427890214[187] = 0.0;
   out_5698428767427890214[188] = 0.0;
   out_5698428767427890214[189] = 0.0;
   out_5698428767427890214[190] = 1.0;
   out_5698428767427890214[191] = 0.0;
   out_5698428767427890214[192] = 0.0;
   out_5698428767427890214[193] = 0.0;
   out_5698428767427890214[194] = 0.0;
   out_5698428767427890214[195] = 0.0;
   out_5698428767427890214[196] = 0.0;
   out_5698428767427890214[197] = 0.0;
   out_5698428767427890214[198] = 0.0;
   out_5698428767427890214[199] = 0.0;
   out_5698428767427890214[200] = 0.0;
   out_5698428767427890214[201] = 0.0;
   out_5698428767427890214[202] = 0.0;
   out_5698428767427890214[203] = 0.0;
   out_5698428767427890214[204] = 0.0;
   out_5698428767427890214[205] = 0.0;
   out_5698428767427890214[206] = 0.0;
   out_5698428767427890214[207] = 0.0;
   out_5698428767427890214[208] = 0.0;
   out_5698428767427890214[209] = 1.0;
   out_5698428767427890214[210] = 0.0;
   out_5698428767427890214[211] = 0.0;
   out_5698428767427890214[212] = 0.0;
   out_5698428767427890214[213] = 0.0;
   out_5698428767427890214[214] = 0.0;
   out_5698428767427890214[215] = 0.0;
   out_5698428767427890214[216] = 0.0;
   out_5698428767427890214[217] = 0.0;
   out_5698428767427890214[218] = 0.0;
   out_5698428767427890214[219] = 0.0;
   out_5698428767427890214[220] = 0.0;
   out_5698428767427890214[221] = 0.0;
   out_5698428767427890214[222] = 0.0;
   out_5698428767427890214[223] = 0.0;
   out_5698428767427890214[224] = 0.0;
   out_5698428767427890214[225] = 0.0;
   out_5698428767427890214[226] = 0.0;
   out_5698428767427890214[227] = 0.0;
   out_5698428767427890214[228] = 1.0;
   out_5698428767427890214[229] = 0.0;
   out_5698428767427890214[230] = 0.0;
   out_5698428767427890214[231] = 0.0;
   out_5698428767427890214[232] = 0.0;
   out_5698428767427890214[233] = 0.0;
   out_5698428767427890214[234] = 0.0;
   out_5698428767427890214[235] = 0.0;
   out_5698428767427890214[236] = 0.0;
   out_5698428767427890214[237] = 0.0;
   out_5698428767427890214[238] = 0.0;
   out_5698428767427890214[239] = 0.0;
   out_5698428767427890214[240] = 0.0;
   out_5698428767427890214[241] = 0.0;
   out_5698428767427890214[242] = 0.0;
   out_5698428767427890214[243] = 0.0;
   out_5698428767427890214[244] = 0.0;
   out_5698428767427890214[245] = 0.0;
   out_5698428767427890214[246] = 0.0;
   out_5698428767427890214[247] = 1.0;
   out_5698428767427890214[248] = 0.0;
   out_5698428767427890214[249] = 0.0;
   out_5698428767427890214[250] = 0.0;
   out_5698428767427890214[251] = 0.0;
   out_5698428767427890214[252] = 0.0;
   out_5698428767427890214[253] = 0.0;
   out_5698428767427890214[254] = 0.0;
   out_5698428767427890214[255] = 0.0;
   out_5698428767427890214[256] = 0.0;
   out_5698428767427890214[257] = 0.0;
   out_5698428767427890214[258] = 0.0;
   out_5698428767427890214[259] = 0.0;
   out_5698428767427890214[260] = 0.0;
   out_5698428767427890214[261] = 0.0;
   out_5698428767427890214[262] = 0.0;
   out_5698428767427890214[263] = 0.0;
   out_5698428767427890214[264] = 0.0;
   out_5698428767427890214[265] = 0.0;
   out_5698428767427890214[266] = 1.0;
   out_5698428767427890214[267] = 0.0;
   out_5698428767427890214[268] = 0.0;
   out_5698428767427890214[269] = 0.0;
   out_5698428767427890214[270] = 0.0;
   out_5698428767427890214[271] = 0.0;
   out_5698428767427890214[272] = 0.0;
   out_5698428767427890214[273] = 0.0;
   out_5698428767427890214[274] = 0.0;
   out_5698428767427890214[275] = 0.0;
   out_5698428767427890214[276] = 0.0;
   out_5698428767427890214[277] = 0.0;
   out_5698428767427890214[278] = 0.0;
   out_5698428767427890214[279] = 0.0;
   out_5698428767427890214[280] = 0.0;
   out_5698428767427890214[281] = 0.0;
   out_5698428767427890214[282] = 0.0;
   out_5698428767427890214[283] = 0.0;
   out_5698428767427890214[284] = 0.0;
   out_5698428767427890214[285] = 1.0;
   out_5698428767427890214[286] = 0.0;
   out_5698428767427890214[287] = 0.0;
   out_5698428767427890214[288] = 0.0;
   out_5698428767427890214[289] = 0.0;
   out_5698428767427890214[290] = 0.0;
   out_5698428767427890214[291] = 0.0;
   out_5698428767427890214[292] = 0.0;
   out_5698428767427890214[293] = 0.0;
   out_5698428767427890214[294] = 0.0;
   out_5698428767427890214[295] = 0.0;
   out_5698428767427890214[296] = 0.0;
   out_5698428767427890214[297] = 0.0;
   out_5698428767427890214[298] = 0.0;
   out_5698428767427890214[299] = 0.0;
   out_5698428767427890214[300] = 0.0;
   out_5698428767427890214[301] = 0.0;
   out_5698428767427890214[302] = 0.0;
   out_5698428767427890214[303] = 0.0;
   out_5698428767427890214[304] = 1.0;
   out_5698428767427890214[305] = 0.0;
   out_5698428767427890214[306] = 0.0;
   out_5698428767427890214[307] = 0.0;
   out_5698428767427890214[308] = 0.0;
   out_5698428767427890214[309] = 0.0;
   out_5698428767427890214[310] = 0.0;
   out_5698428767427890214[311] = 0.0;
   out_5698428767427890214[312] = 0.0;
   out_5698428767427890214[313] = 0.0;
   out_5698428767427890214[314] = 0.0;
   out_5698428767427890214[315] = 0.0;
   out_5698428767427890214[316] = 0.0;
   out_5698428767427890214[317] = 0.0;
   out_5698428767427890214[318] = 0.0;
   out_5698428767427890214[319] = 0.0;
   out_5698428767427890214[320] = 0.0;
   out_5698428767427890214[321] = 0.0;
   out_5698428767427890214[322] = 0.0;
   out_5698428767427890214[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_1676707437132335500) {
   out_1676707437132335500[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_1676707437132335500[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_1676707437132335500[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_1676707437132335500[3] = dt*state[12] + state[3];
   out_1676707437132335500[4] = dt*state[13] + state[4];
   out_1676707437132335500[5] = dt*state[14] + state[5];
   out_1676707437132335500[6] = state[6];
   out_1676707437132335500[7] = state[7];
   out_1676707437132335500[8] = state[8];
   out_1676707437132335500[9] = state[9];
   out_1676707437132335500[10] = state[10];
   out_1676707437132335500[11] = state[11];
   out_1676707437132335500[12] = state[12];
   out_1676707437132335500[13] = state[13];
   out_1676707437132335500[14] = state[14];
   out_1676707437132335500[15] = state[15];
   out_1676707437132335500[16] = state[16];
   out_1676707437132335500[17] = state[17];
}
void F_fun(double *state, double dt, double *out_5000793688590560382) {
   out_5000793688590560382[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5000793688590560382[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5000793688590560382[2] = 0;
   out_5000793688590560382[3] = 0;
   out_5000793688590560382[4] = 0;
   out_5000793688590560382[5] = 0;
   out_5000793688590560382[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5000793688590560382[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5000793688590560382[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5000793688590560382[9] = 0;
   out_5000793688590560382[10] = 0;
   out_5000793688590560382[11] = 0;
   out_5000793688590560382[12] = 0;
   out_5000793688590560382[13] = 0;
   out_5000793688590560382[14] = 0;
   out_5000793688590560382[15] = 0;
   out_5000793688590560382[16] = 0;
   out_5000793688590560382[17] = 0;
   out_5000793688590560382[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5000793688590560382[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5000793688590560382[20] = 0;
   out_5000793688590560382[21] = 0;
   out_5000793688590560382[22] = 0;
   out_5000793688590560382[23] = 0;
   out_5000793688590560382[24] = 0;
   out_5000793688590560382[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5000793688590560382[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5000793688590560382[27] = 0;
   out_5000793688590560382[28] = 0;
   out_5000793688590560382[29] = 0;
   out_5000793688590560382[30] = 0;
   out_5000793688590560382[31] = 0;
   out_5000793688590560382[32] = 0;
   out_5000793688590560382[33] = 0;
   out_5000793688590560382[34] = 0;
   out_5000793688590560382[35] = 0;
   out_5000793688590560382[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5000793688590560382[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5000793688590560382[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5000793688590560382[39] = 0;
   out_5000793688590560382[40] = 0;
   out_5000793688590560382[41] = 0;
   out_5000793688590560382[42] = 0;
   out_5000793688590560382[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5000793688590560382[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5000793688590560382[45] = 0;
   out_5000793688590560382[46] = 0;
   out_5000793688590560382[47] = 0;
   out_5000793688590560382[48] = 0;
   out_5000793688590560382[49] = 0;
   out_5000793688590560382[50] = 0;
   out_5000793688590560382[51] = 0;
   out_5000793688590560382[52] = 0;
   out_5000793688590560382[53] = 0;
   out_5000793688590560382[54] = 0;
   out_5000793688590560382[55] = 0;
   out_5000793688590560382[56] = 0;
   out_5000793688590560382[57] = 1;
   out_5000793688590560382[58] = 0;
   out_5000793688590560382[59] = 0;
   out_5000793688590560382[60] = 0;
   out_5000793688590560382[61] = 0;
   out_5000793688590560382[62] = 0;
   out_5000793688590560382[63] = 0;
   out_5000793688590560382[64] = 0;
   out_5000793688590560382[65] = 0;
   out_5000793688590560382[66] = dt;
   out_5000793688590560382[67] = 0;
   out_5000793688590560382[68] = 0;
   out_5000793688590560382[69] = 0;
   out_5000793688590560382[70] = 0;
   out_5000793688590560382[71] = 0;
   out_5000793688590560382[72] = 0;
   out_5000793688590560382[73] = 0;
   out_5000793688590560382[74] = 0;
   out_5000793688590560382[75] = 0;
   out_5000793688590560382[76] = 1;
   out_5000793688590560382[77] = 0;
   out_5000793688590560382[78] = 0;
   out_5000793688590560382[79] = 0;
   out_5000793688590560382[80] = 0;
   out_5000793688590560382[81] = 0;
   out_5000793688590560382[82] = 0;
   out_5000793688590560382[83] = 0;
   out_5000793688590560382[84] = 0;
   out_5000793688590560382[85] = dt;
   out_5000793688590560382[86] = 0;
   out_5000793688590560382[87] = 0;
   out_5000793688590560382[88] = 0;
   out_5000793688590560382[89] = 0;
   out_5000793688590560382[90] = 0;
   out_5000793688590560382[91] = 0;
   out_5000793688590560382[92] = 0;
   out_5000793688590560382[93] = 0;
   out_5000793688590560382[94] = 0;
   out_5000793688590560382[95] = 1;
   out_5000793688590560382[96] = 0;
   out_5000793688590560382[97] = 0;
   out_5000793688590560382[98] = 0;
   out_5000793688590560382[99] = 0;
   out_5000793688590560382[100] = 0;
   out_5000793688590560382[101] = 0;
   out_5000793688590560382[102] = 0;
   out_5000793688590560382[103] = 0;
   out_5000793688590560382[104] = dt;
   out_5000793688590560382[105] = 0;
   out_5000793688590560382[106] = 0;
   out_5000793688590560382[107] = 0;
   out_5000793688590560382[108] = 0;
   out_5000793688590560382[109] = 0;
   out_5000793688590560382[110] = 0;
   out_5000793688590560382[111] = 0;
   out_5000793688590560382[112] = 0;
   out_5000793688590560382[113] = 0;
   out_5000793688590560382[114] = 1;
   out_5000793688590560382[115] = 0;
   out_5000793688590560382[116] = 0;
   out_5000793688590560382[117] = 0;
   out_5000793688590560382[118] = 0;
   out_5000793688590560382[119] = 0;
   out_5000793688590560382[120] = 0;
   out_5000793688590560382[121] = 0;
   out_5000793688590560382[122] = 0;
   out_5000793688590560382[123] = 0;
   out_5000793688590560382[124] = 0;
   out_5000793688590560382[125] = 0;
   out_5000793688590560382[126] = 0;
   out_5000793688590560382[127] = 0;
   out_5000793688590560382[128] = 0;
   out_5000793688590560382[129] = 0;
   out_5000793688590560382[130] = 0;
   out_5000793688590560382[131] = 0;
   out_5000793688590560382[132] = 0;
   out_5000793688590560382[133] = 1;
   out_5000793688590560382[134] = 0;
   out_5000793688590560382[135] = 0;
   out_5000793688590560382[136] = 0;
   out_5000793688590560382[137] = 0;
   out_5000793688590560382[138] = 0;
   out_5000793688590560382[139] = 0;
   out_5000793688590560382[140] = 0;
   out_5000793688590560382[141] = 0;
   out_5000793688590560382[142] = 0;
   out_5000793688590560382[143] = 0;
   out_5000793688590560382[144] = 0;
   out_5000793688590560382[145] = 0;
   out_5000793688590560382[146] = 0;
   out_5000793688590560382[147] = 0;
   out_5000793688590560382[148] = 0;
   out_5000793688590560382[149] = 0;
   out_5000793688590560382[150] = 0;
   out_5000793688590560382[151] = 0;
   out_5000793688590560382[152] = 1;
   out_5000793688590560382[153] = 0;
   out_5000793688590560382[154] = 0;
   out_5000793688590560382[155] = 0;
   out_5000793688590560382[156] = 0;
   out_5000793688590560382[157] = 0;
   out_5000793688590560382[158] = 0;
   out_5000793688590560382[159] = 0;
   out_5000793688590560382[160] = 0;
   out_5000793688590560382[161] = 0;
   out_5000793688590560382[162] = 0;
   out_5000793688590560382[163] = 0;
   out_5000793688590560382[164] = 0;
   out_5000793688590560382[165] = 0;
   out_5000793688590560382[166] = 0;
   out_5000793688590560382[167] = 0;
   out_5000793688590560382[168] = 0;
   out_5000793688590560382[169] = 0;
   out_5000793688590560382[170] = 0;
   out_5000793688590560382[171] = 1;
   out_5000793688590560382[172] = 0;
   out_5000793688590560382[173] = 0;
   out_5000793688590560382[174] = 0;
   out_5000793688590560382[175] = 0;
   out_5000793688590560382[176] = 0;
   out_5000793688590560382[177] = 0;
   out_5000793688590560382[178] = 0;
   out_5000793688590560382[179] = 0;
   out_5000793688590560382[180] = 0;
   out_5000793688590560382[181] = 0;
   out_5000793688590560382[182] = 0;
   out_5000793688590560382[183] = 0;
   out_5000793688590560382[184] = 0;
   out_5000793688590560382[185] = 0;
   out_5000793688590560382[186] = 0;
   out_5000793688590560382[187] = 0;
   out_5000793688590560382[188] = 0;
   out_5000793688590560382[189] = 0;
   out_5000793688590560382[190] = 1;
   out_5000793688590560382[191] = 0;
   out_5000793688590560382[192] = 0;
   out_5000793688590560382[193] = 0;
   out_5000793688590560382[194] = 0;
   out_5000793688590560382[195] = 0;
   out_5000793688590560382[196] = 0;
   out_5000793688590560382[197] = 0;
   out_5000793688590560382[198] = 0;
   out_5000793688590560382[199] = 0;
   out_5000793688590560382[200] = 0;
   out_5000793688590560382[201] = 0;
   out_5000793688590560382[202] = 0;
   out_5000793688590560382[203] = 0;
   out_5000793688590560382[204] = 0;
   out_5000793688590560382[205] = 0;
   out_5000793688590560382[206] = 0;
   out_5000793688590560382[207] = 0;
   out_5000793688590560382[208] = 0;
   out_5000793688590560382[209] = 1;
   out_5000793688590560382[210] = 0;
   out_5000793688590560382[211] = 0;
   out_5000793688590560382[212] = 0;
   out_5000793688590560382[213] = 0;
   out_5000793688590560382[214] = 0;
   out_5000793688590560382[215] = 0;
   out_5000793688590560382[216] = 0;
   out_5000793688590560382[217] = 0;
   out_5000793688590560382[218] = 0;
   out_5000793688590560382[219] = 0;
   out_5000793688590560382[220] = 0;
   out_5000793688590560382[221] = 0;
   out_5000793688590560382[222] = 0;
   out_5000793688590560382[223] = 0;
   out_5000793688590560382[224] = 0;
   out_5000793688590560382[225] = 0;
   out_5000793688590560382[226] = 0;
   out_5000793688590560382[227] = 0;
   out_5000793688590560382[228] = 1;
   out_5000793688590560382[229] = 0;
   out_5000793688590560382[230] = 0;
   out_5000793688590560382[231] = 0;
   out_5000793688590560382[232] = 0;
   out_5000793688590560382[233] = 0;
   out_5000793688590560382[234] = 0;
   out_5000793688590560382[235] = 0;
   out_5000793688590560382[236] = 0;
   out_5000793688590560382[237] = 0;
   out_5000793688590560382[238] = 0;
   out_5000793688590560382[239] = 0;
   out_5000793688590560382[240] = 0;
   out_5000793688590560382[241] = 0;
   out_5000793688590560382[242] = 0;
   out_5000793688590560382[243] = 0;
   out_5000793688590560382[244] = 0;
   out_5000793688590560382[245] = 0;
   out_5000793688590560382[246] = 0;
   out_5000793688590560382[247] = 1;
   out_5000793688590560382[248] = 0;
   out_5000793688590560382[249] = 0;
   out_5000793688590560382[250] = 0;
   out_5000793688590560382[251] = 0;
   out_5000793688590560382[252] = 0;
   out_5000793688590560382[253] = 0;
   out_5000793688590560382[254] = 0;
   out_5000793688590560382[255] = 0;
   out_5000793688590560382[256] = 0;
   out_5000793688590560382[257] = 0;
   out_5000793688590560382[258] = 0;
   out_5000793688590560382[259] = 0;
   out_5000793688590560382[260] = 0;
   out_5000793688590560382[261] = 0;
   out_5000793688590560382[262] = 0;
   out_5000793688590560382[263] = 0;
   out_5000793688590560382[264] = 0;
   out_5000793688590560382[265] = 0;
   out_5000793688590560382[266] = 1;
   out_5000793688590560382[267] = 0;
   out_5000793688590560382[268] = 0;
   out_5000793688590560382[269] = 0;
   out_5000793688590560382[270] = 0;
   out_5000793688590560382[271] = 0;
   out_5000793688590560382[272] = 0;
   out_5000793688590560382[273] = 0;
   out_5000793688590560382[274] = 0;
   out_5000793688590560382[275] = 0;
   out_5000793688590560382[276] = 0;
   out_5000793688590560382[277] = 0;
   out_5000793688590560382[278] = 0;
   out_5000793688590560382[279] = 0;
   out_5000793688590560382[280] = 0;
   out_5000793688590560382[281] = 0;
   out_5000793688590560382[282] = 0;
   out_5000793688590560382[283] = 0;
   out_5000793688590560382[284] = 0;
   out_5000793688590560382[285] = 1;
   out_5000793688590560382[286] = 0;
   out_5000793688590560382[287] = 0;
   out_5000793688590560382[288] = 0;
   out_5000793688590560382[289] = 0;
   out_5000793688590560382[290] = 0;
   out_5000793688590560382[291] = 0;
   out_5000793688590560382[292] = 0;
   out_5000793688590560382[293] = 0;
   out_5000793688590560382[294] = 0;
   out_5000793688590560382[295] = 0;
   out_5000793688590560382[296] = 0;
   out_5000793688590560382[297] = 0;
   out_5000793688590560382[298] = 0;
   out_5000793688590560382[299] = 0;
   out_5000793688590560382[300] = 0;
   out_5000793688590560382[301] = 0;
   out_5000793688590560382[302] = 0;
   out_5000793688590560382[303] = 0;
   out_5000793688590560382[304] = 1;
   out_5000793688590560382[305] = 0;
   out_5000793688590560382[306] = 0;
   out_5000793688590560382[307] = 0;
   out_5000793688590560382[308] = 0;
   out_5000793688590560382[309] = 0;
   out_5000793688590560382[310] = 0;
   out_5000793688590560382[311] = 0;
   out_5000793688590560382[312] = 0;
   out_5000793688590560382[313] = 0;
   out_5000793688590560382[314] = 0;
   out_5000793688590560382[315] = 0;
   out_5000793688590560382[316] = 0;
   out_5000793688590560382[317] = 0;
   out_5000793688590560382[318] = 0;
   out_5000793688590560382[319] = 0;
   out_5000793688590560382[320] = 0;
   out_5000793688590560382[321] = 0;
   out_5000793688590560382[322] = 0;
   out_5000793688590560382[323] = 1;
}
void h_4(double *state, double *unused, double *out_5880927894773682783) {
   out_5880927894773682783[0] = state[6] + state[9];
   out_5880927894773682783[1] = state[7] + state[10];
   out_5880927894773682783[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_8972650846218839467) {
   out_8972650846218839467[0] = 0;
   out_8972650846218839467[1] = 0;
   out_8972650846218839467[2] = 0;
   out_8972650846218839467[3] = 0;
   out_8972650846218839467[4] = 0;
   out_8972650846218839467[5] = 0;
   out_8972650846218839467[6] = 1;
   out_8972650846218839467[7] = 0;
   out_8972650846218839467[8] = 0;
   out_8972650846218839467[9] = 1;
   out_8972650846218839467[10] = 0;
   out_8972650846218839467[11] = 0;
   out_8972650846218839467[12] = 0;
   out_8972650846218839467[13] = 0;
   out_8972650846218839467[14] = 0;
   out_8972650846218839467[15] = 0;
   out_8972650846218839467[16] = 0;
   out_8972650846218839467[17] = 0;
   out_8972650846218839467[18] = 0;
   out_8972650846218839467[19] = 0;
   out_8972650846218839467[20] = 0;
   out_8972650846218839467[21] = 0;
   out_8972650846218839467[22] = 0;
   out_8972650846218839467[23] = 0;
   out_8972650846218839467[24] = 0;
   out_8972650846218839467[25] = 1;
   out_8972650846218839467[26] = 0;
   out_8972650846218839467[27] = 0;
   out_8972650846218839467[28] = 1;
   out_8972650846218839467[29] = 0;
   out_8972650846218839467[30] = 0;
   out_8972650846218839467[31] = 0;
   out_8972650846218839467[32] = 0;
   out_8972650846218839467[33] = 0;
   out_8972650846218839467[34] = 0;
   out_8972650846218839467[35] = 0;
   out_8972650846218839467[36] = 0;
   out_8972650846218839467[37] = 0;
   out_8972650846218839467[38] = 0;
   out_8972650846218839467[39] = 0;
   out_8972650846218839467[40] = 0;
   out_8972650846218839467[41] = 0;
   out_8972650846218839467[42] = 0;
   out_8972650846218839467[43] = 0;
   out_8972650846218839467[44] = 1;
   out_8972650846218839467[45] = 0;
   out_8972650846218839467[46] = 0;
   out_8972650846218839467[47] = 1;
   out_8972650846218839467[48] = 0;
   out_8972650846218839467[49] = 0;
   out_8972650846218839467[50] = 0;
   out_8972650846218839467[51] = 0;
   out_8972650846218839467[52] = 0;
   out_8972650846218839467[53] = 0;
}
void h_10(double *state, double *unused, double *out_7540651790471374702) {
   out_7540651790471374702[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_7540651790471374702[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_7540651790471374702[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_2149315160785527264) {
   out_2149315160785527264[0] = 0;
   out_2149315160785527264[1] = 9.8100000000000005*cos(state[1]);
   out_2149315160785527264[2] = 0;
   out_2149315160785527264[3] = 0;
   out_2149315160785527264[4] = -state[8];
   out_2149315160785527264[5] = state[7];
   out_2149315160785527264[6] = 0;
   out_2149315160785527264[7] = state[5];
   out_2149315160785527264[8] = -state[4];
   out_2149315160785527264[9] = 0;
   out_2149315160785527264[10] = 0;
   out_2149315160785527264[11] = 0;
   out_2149315160785527264[12] = 1;
   out_2149315160785527264[13] = 0;
   out_2149315160785527264[14] = 0;
   out_2149315160785527264[15] = 1;
   out_2149315160785527264[16] = 0;
   out_2149315160785527264[17] = 0;
   out_2149315160785527264[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_2149315160785527264[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_2149315160785527264[20] = 0;
   out_2149315160785527264[21] = state[8];
   out_2149315160785527264[22] = 0;
   out_2149315160785527264[23] = -state[6];
   out_2149315160785527264[24] = -state[5];
   out_2149315160785527264[25] = 0;
   out_2149315160785527264[26] = state[3];
   out_2149315160785527264[27] = 0;
   out_2149315160785527264[28] = 0;
   out_2149315160785527264[29] = 0;
   out_2149315160785527264[30] = 0;
   out_2149315160785527264[31] = 1;
   out_2149315160785527264[32] = 0;
   out_2149315160785527264[33] = 0;
   out_2149315160785527264[34] = 1;
   out_2149315160785527264[35] = 0;
   out_2149315160785527264[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_2149315160785527264[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_2149315160785527264[38] = 0;
   out_2149315160785527264[39] = -state[7];
   out_2149315160785527264[40] = state[6];
   out_2149315160785527264[41] = 0;
   out_2149315160785527264[42] = state[4];
   out_2149315160785527264[43] = -state[3];
   out_2149315160785527264[44] = 0;
   out_2149315160785527264[45] = 0;
   out_2149315160785527264[46] = 0;
   out_2149315160785527264[47] = 0;
   out_2149315160785527264[48] = 0;
   out_2149315160785527264[49] = 0;
   out_2149315160785527264[50] = 1;
   out_2149315160785527264[51] = 0;
   out_2149315160785527264[52] = 0;
   out_2149315160785527264[53] = 1;
}
void h_13(double *state, double *unused, double *out_3731703280184100666) {
   out_3731703280184100666[0] = state[3];
   out_3731703280184100666[1] = state[4];
   out_3731703280184100666[2] = state[5];
}
void H_13(double *state, double *unused, double *out_1362019637902138538) {
   out_1362019637902138538[0] = 0;
   out_1362019637902138538[1] = 0;
   out_1362019637902138538[2] = 0;
   out_1362019637902138538[3] = 1;
   out_1362019637902138538[4] = 0;
   out_1362019637902138538[5] = 0;
   out_1362019637902138538[6] = 0;
   out_1362019637902138538[7] = 0;
   out_1362019637902138538[8] = 0;
   out_1362019637902138538[9] = 0;
   out_1362019637902138538[10] = 0;
   out_1362019637902138538[11] = 0;
   out_1362019637902138538[12] = 0;
   out_1362019637902138538[13] = 0;
   out_1362019637902138538[14] = 0;
   out_1362019637902138538[15] = 0;
   out_1362019637902138538[16] = 0;
   out_1362019637902138538[17] = 0;
   out_1362019637902138538[18] = 0;
   out_1362019637902138538[19] = 0;
   out_1362019637902138538[20] = 0;
   out_1362019637902138538[21] = 0;
   out_1362019637902138538[22] = 1;
   out_1362019637902138538[23] = 0;
   out_1362019637902138538[24] = 0;
   out_1362019637902138538[25] = 0;
   out_1362019637902138538[26] = 0;
   out_1362019637902138538[27] = 0;
   out_1362019637902138538[28] = 0;
   out_1362019637902138538[29] = 0;
   out_1362019637902138538[30] = 0;
   out_1362019637902138538[31] = 0;
   out_1362019637902138538[32] = 0;
   out_1362019637902138538[33] = 0;
   out_1362019637902138538[34] = 0;
   out_1362019637902138538[35] = 0;
   out_1362019637902138538[36] = 0;
   out_1362019637902138538[37] = 0;
   out_1362019637902138538[38] = 0;
   out_1362019637902138538[39] = 0;
   out_1362019637902138538[40] = 0;
   out_1362019637902138538[41] = 1;
   out_1362019637902138538[42] = 0;
   out_1362019637902138538[43] = 0;
   out_1362019637902138538[44] = 0;
   out_1362019637902138538[45] = 0;
   out_1362019637902138538[46] = 0;
   out_1362019637902138538[47] = 0;
   out_1362019637902138538[48] = 0;
   out_1362019637902138538[49] = 0;
   out_1362019637902138538[50] = 0;
   out_1362019637902138538[51] = 0;
   out_1362019637902138538[52] = 0;
   out_1362019637902138538[53] = 0;
}
void h_14(double *state, double *unused, double *out_2101003416039139250) {
   out_2101003416039139250[0] = state[6];
   out_2101003416039139250[1] = state[7];
   out_2101003416039139250[2] = state[8];
}
void H_14(double *state, double *unused, double *out_5009409989879354938) {
   out_5009409989879354938[0] = 0;
   out_5009409989879354938[1] = 0;
   out_5009409989879354938[2] = 0;
   out_5009409989879354938[3] = 0;
   out_5009409989879354938[4] = 0;
   out_5009409989879354938[5] = 0;
   out_5009409989879354938[6] = 1;
   out_5009409989879354938[7] = 0;
   out_5009409989879354938[8] = 0;
   out_5009409989879354938[9] = 0;
   out_5009409989879354938[10] = 0;
   out_5009409989879354938[11] = 0;
   out_5009409989879354938[12] = 0;
   out_5009409989879354938[13] = 0;
   out_5009409989879354938[14] = 0;
   out_5009409989879354938[15] = 0;
   out_5009409989879354938[16] = 0;
   out_5009409989879354938[17] = 0;
   out_5009409989879354938[18] = 0;
   out_5009409989879354938[19] = 0;
   out_5009409989879354938[20] = 0;
   out_5009409989879354938[21] = 0;
   out_5009409989879354938[22] = 0;
   out_5009409989879354938[23] = 0;
   out_5009409989879354938[24] = 0;
   out_5009409989879354938[25] = 1;
   out_5009409989879354938[26] = 0;
   out_5009409989879354938[27] = 0;
   out_5009409989879354938[28] = 0;
   out_5009409989879354938[29] = 0;
   out_5009409989879354938[30] = 0;
   out_5009409989879354938[31] = 0;
   out_5009409989879354938[32] = 0;
   out_5009409989879354938[33] = 0;
   out_5009409989879354938[34] = 0;
   out_5009409989879354938[35] = 0;
   out_5009409989879354938[36] = 0;
   out_5009409989879354938[37] = 0;
   out_5009409989879354938[38] = 0;
   out_5009409989879354938[39] = 0;
   out_5009409989879354938[40] = 0;
   out_5009409989879354938[41] = 0;
   out_5009409989879354938[42] = 0;
   out_5009409989879354938[43] = 0;
   out_5009409989879354938[44] = 1;
   out_5009409989879354938[45] = 0;
   out_5009409989879354938[46] = 0;
   out_5009409989879354938[47] = 0;
   out_5009409989879354938[48] = 0;
   out_5009409989879354938[49] = 0;
   out_5009409989879354938[50] = 0;
   out_5009409989879354938[51] = 0;
   out_5009409989879354938[52] = 0;
   out_5009409989879354938[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_5752392521994120541) {
  err_fun(nom_x, delta_x, out_5752392521994120541);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6358364182799037904) {
  inv_err_fun(nom_x, true_x, out_6358364182799037904);
}
void pose_H_mod_fun(double *state, double *out_5698428767427890214) {
  H_mod_fun(state, out_5698428767427890214);
}
void pose_f_fun(double *state, double dt, double *out_1676707437132335500) {
  f_fun(state,  dt, out_1676707437132335500);
}
void pose_F_fun(double *state, double dt, double *out_5000793688590560382) {
  F_fun(state,  dt, out_5000793688590560382);
}
void pose_h_4(double *state, double *unused, double *out_5880927894773682783) {
  h_4(state, unused, out_5880927894773682783);
}
void pose_H_4(double *state, double *unused, double *out_8972650846218839467) {
  H_4(state, unused, out_8972650846218839467);
}
void pose_h_10(double *state, double *unused, double *out_7540651790471374702) {
  h_10(state, unused, out_7540651790471374702);
}
void pose_H_10(double *state, double *unused, double *out_2149315160785527264) {
  H_10(state, unused, out_2149315160785527264);
}
void pose_h_13(double *state, double *unused, double *out_3731703280184100666) {
  h_13(state, unused, out_3731703280184100666);
}
void pose_H_13(double *state, double *unused, double *out_1362019637902138538) {
  H_13(state, unused, out_1362019637902138538);
}
void pose_h_14(double *state, double *unused, double *out_2101003416039139250) {
  h_14(state, unused, out_2101003416039139250);
}
void pose_H_14(double *state, double *unused, double *out_5009409989879354938) {
  H_14(state, unused, out_5009409989879354938);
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
