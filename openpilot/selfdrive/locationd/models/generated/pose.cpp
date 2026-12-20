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
void err_fun(double *nom_x, double *delta_x, double *out_4123319102707339098) {
   out_4123319102707339098[0] = delta_x[0] + nom_x[0];
   out_4123319102707339098[1] = delta_x[1] + nom_x[1];
   out_4123319102707339098[2] = delta_x[2] + nom_x[2];
   out_4123319102707339098[3] = delta_x[3] + nom_x[3];
   out_4123319102707339098[4] = delta_x[4] + nom_x[4];
   out_4123319102707339098[5] = delta_x[5] + nom_x[5];
   out_4123319102707339098[6] = delta_x[6] + nom_x[6];
   out_4123319102707339098[7] = delta_x[7] + nom_x[7];
   out_4123319102707339098[8] = delta_x[8] + nom_x[8];
   out_4123319102707339098[9] = delta_x[9] + nom_x[9];
   out_4123319102707339098[10] = delta_x[10] + nom_x[10];
   out_4123319102707339098[11] = delta_x[11] + nom_x[11];
   out_4123319102707339098[12] = delta_x[12] + nom_x[12];
   out_4123319102707339098[13] = delta_x[13] + nom_x[13];
   out_4123319102707339098[14] = delta_x[14] + nom_x[14];
   out_4123319102707339098[15] = delta_x[15] + nom_x[15];
   out_4123319102707339098[16] = delta_x[16] + nom_x[16];
   out_4123319102707339098[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3497286036792916193) {
   out_3497286036792916193[0] = -nom_x[0] + true_x[0];
   out_3497286036792916193[1] = -nom_x[1] + true_x[1];
   out_3497286036792916193[2] = -nom_x[2] + true_x[2];
   out_3497286036792916193[3] = -nom_x[3] + true_x[3];
   out_3497286036792916193[4] = -nom_x[4] + true_x[4];
   out_3497286036792916193[5] = -nom_x[5] + true_x[5];
   out_3497286036792916193[6] = -nom_x[6] + true_x[6];
   out_3497286036792916193[7] = -nom_x[7] + true_x[7];
   out_3497286036792916193[8] = -nom_x[8] + true_x[8];
   out_3497286036792916193[9] = -nom_x[9] + true_x[9];
   out_3497286036792916193[10] = -nom_x[10] + true_x[10];
   out_3497286036792916193[11] = -nom_x[11] + true_x[11];
   out_3497286036792916193[12] = -nom_x[12] + true_x[12];
   out_3497286036792916193[13] = -nom_x[13] + true_x[13];
   out_3497286036792916193[14] = -nom_x[14] + true_x[14];
   out_3497286036792916193[15] = -nom_x[15] + true_x[15];
   out_3497286036792916193[16] = -nom_x[16] + true_x[16];
   out_3497286036792916193[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_8191642551332520378) {
   out_8191642551332520378[0] = 1.0;
   out_8191642551332520378[1] = 0.0;
   out_8191642551332520378[2] = 0.0;
   out_8191642551332520378[3] = 0.0;
   out_8191642551332520378[4] = 0.0;
   out_8191642551332520378[5] = 0.0;
   out_8191642551332520378[6] = 0.0;
   out_8191642551332520378[7] = 0.0;
   out_8191642551332520378[8] = 0.0;
   out_8191642551332520378[9] = 0.0;
   out_8191642551332520378[10] = 0.0;
   out_8191642551332520378[11] = 0.0;
   out_8191642551332520378[12] = 0.0;
   out_8191642551332520378[13] = 0.0;
   out_8191642551332520378[14] = 0.0;
   out_8191642551332520378[15] = 0.0;
   out_8191642551332520378[16] = 0.0;
   out_8191642551332520378[17] = 0.0;
   out_8191642551332520378[18] = 0.0;
   out_8191642551332520378[19] = 1.0;
   out_8191642551332520378[20] = 0.0;
   out_8191642551332520378[21] = 0.0;
   out_8191642551332520378[22] = 0.0;
   out_8191642551332520378[23] = 0.0;
   out_8191642551332520378[24] = 0.0;
   out_8191642551332520378[25] = 0.0;
   out_8191642551332520378[26] = 0.0;
   out_8191642551332520378[27] = 0.0;
   out_8191642551332520378[28] = 0.0;
   out_8191642551332520378[29] = 0.0;
   out_8191642551332520378[30] = 0.0;
   out_8191642551332520378[31] = 0.0;
   out_8191642551332520378[32] = 0.0;
   out_8191642551332520378[33] = 0.0;
   out_8191642551332520378[34] = 0.0;
   out_8191642551332520378[35] = 0.0;
   out_8191642551332520378[36] = 0.0;
   out_8191642551332520378[37] = 0.0;
   out_8191642551332520378[38] = 1.0;
   out_8191642551332520378[39] = 0.0;
   out_8191642551332520378[40] = 0.0;
   out_8191642551332520378[41] = 0.0;
   out_8191642551332520378[42] = 0.0;
   out_8191642551332520378[43] = 0.0;
   out_8191642551332520378[44] = 0.0;
   out_8191642551332520378[45] = 0.0;
   out_8191642551332520378[46] = 0.0;
   out_8191642551332520378[47] = 0.0;
   out_8191642551332520378[48] = 0.0;
   out_8191642551332520378[49] = 0.0;
   out_8191642551332520378[50] = 0.0;
   out_8191642551332520378[51] = 0.0;
   out_8191642551332520378[52] = 0.0;
   out_8191642551332520378[53] = 0.0;
   out_8191642551332520378[54] = 0.0;
   out_8191642551332520378[55] = 0.0;
   out_8191642551332520378[56] = 0.0;
   out_8191642551332520378[57] = 1.0;
   out_8191642551332520378[58] = 0.0;
   out_8191642551332520378[59] = 0.0;
   out_8191642551332520378[60] = 0.0;
   out_8191642551332520378[61] = 0.0;
   out_8191642551332520378[62] = 0.0;
   out_8191642551332520378[63] = 0.0;
   out_8191642551332520378[64] = 0.0;
   out_8191642551332520378[65] = 0.0;
   out_8191642551332520378[66] = 0.0;
   out_8191642551332520378[67] = 0.0;
   out_8191642551332520378[68] = 0.0;
   out_8191642551332520378[69] = 0.0;
   out_8191642551332520378[70] = 0.0;
   out_8191642551332520378[71] = 0.0;
   out_8191642551332520378[72] = 0.0;
   out_8191642551332520378[73] = 0.0;
   out_8191642551332520378[74] = 0.0;
   out_8191642551332520378[75] = 0.0;
   out_8191642551332520378[76] = 1.0;
   out_8191642551332520378[77] = 0.0;
   out_8191642551332520378[78] = 0.0;
   out_8191642551332520378[79] = 0.0;
   out_8191642551332520378[80] = 0.0;
   out_8191642551332520378[81] = 0.0;
   out_8191642551332520378[82] = 0.0;
   out_8191642551332520378[83] = 0.0;
   out_8191642551332520378[84] = 0.0;
   out_8191642551332520378[85] = 0.0;
   out_8191642551332520378[86] = 0.0;
   out_8191642551332520378[87] = 0.0;
   out_8191642551332520378[88] = 0.0;
   out_8191642551332520378[89] = 0.0;
   out_8191642551332520378[90] = 0.0;
   out_8191642551332520378[91] = 0.0;
   out_8191642551332520378[92] = 0.0;
   out_8191642551332520378[93] = 0.0;
   out_8191642551332520378[94] = 0.0;
   out_8191642551332520378[95] = 1.0;
   out_8191642551332520378[96] = 0.0;
   out_8191642551332520378[97] = 0.0;
   out_8191642551332520378[98] = 0.0;
   out_8191642551332520378[99] = 0.0;
   out_8191642551332520378[100] = 0.0;
   out_8191642551332520378[101] = 0.0;
   out_8191642551332520378[102] = 0.0;
   out_8191642551332520378[103] = 0.0;
   out_8191642551332520378[104] = 0.0;
   out_8191642551332520378[105] = 0.0;
   out_8191642551332520378[106] = 0.0;
   out_8191642551332520378[107] = 0.0;
   out_8191642551332520378[108] = 0.0;
   out_8191642551332520378[109] = 0.0;
   out_8191642551332520378[110] = 0.0;
   out_8191642551332520378[111] = 0.0;
   out_8191642551332520378[112] = 0.0;
   out_8191642551332520378[113] = 0.0;
   out_8191642551332520378[114] = 1.0;
   out_8191642551332520378[115] = 0.0;
   out_8191642551332520378[116] = 0.0;
   out_8191642551332520378[117] = 0.0;
   out_8191642551332520378[118] = 0.0;
   out_8191642551332520378[119] = 0.0;
   out_8191642551332520378[120] = 0.0;
   out_8191642551332520378[121] = 0.0;
   out_8191642551332520378[122] = 0.0;
   out_8191642551332520378[123] = 0.0;
   out_8191642551332520378[124] = 0.0;
   out_8191642551332520378[125] = 0.0;
   out_8191642551332520378[126] = 0.0;
   out_8191642551332520378[127] = 0.0;
   out_8191642551332520378[128] = 0.0;
   out_8191642551332520378[129] = 0.0;
   out_8191642551332520378[130] = 0.0;
   out_8191642551332520378[131] = 0.0;
   out_8191642551332520378[132] = 0.0;
   out_8191642551332520378[133] = 1.0;
   out_8191642551332520378[134] = 0.0;
   out_8191642551332520378[135] = 0.0;
   out_8191642551332520378[136] = 0.0;
   out_8191642551332520378[137] = 0.0;
   out_8191642551332520378[138] = 0.0;
   out_8191642551332520378[139] = 0.0;
   out_8191642551332520378[140] = 0.0;
   out_8191642551332520378[141] = 0.0;
   out_8191642551332520378[142] = 0.0;
   out_8191642551332520378[143] = 0.0;
   out_8191642551332520378[144] = 0.0;
   out_8191642551332520378[145] = 0.0;
   out_8191642551332520378[146] = 0.0;
   out_8191642551332520378[147] = 0.0;
   out_8191642551332520378[148] = 0.0;
   out_8191642551332520378[149] = 0.0;
   out_8191642551332520378[150] = 0.0;
   out_8191642551332520378[151] = 0.0;
   out_8191642551332520378[152] = 1.0;
   out_8191642551332520378[153] = 0.0;
   out_8191642551332520378[154] = 0.0;
   out_8191642551332520378[155] = 0.0;
   out_8191642551332520378[156] = 0.0;
   out_8191642551332520378[157] = 0.0;
   out_8191642551332520378[158] = 0.0;
   out_8191642551332520378[159] = 0.0;
   out_8191642551332520378[160] = 0.0;
   out_8191642551332520378[161] = 0.0;
   out_8191642551332520378[162] = 0.0;
   out_8191642551332520378[163] = 0.0;
   out_8191642551332520378[164] = 0.0;
   out_8191642551332520378[165] = 0.0;
   out_8191642551332520378[166] = 0.0;
   out_8191642551332520378[167] = 0.0;
   out_8191642551332520378[168] = 0.0;
   out_8191642551332520378[169] = 0.0;
   out_8191642551332520378[170] = 0.0;
   out_8191642551332520378[171] = 1.0;
   out_8191642551332520378[172] = 0.0;
   out_8191642551332520378[173] = 0.0;
   out_8191642551332520378[174] = 0.0;
   out_8191642551332520378[175] = 0.0;
   out_8191642551332520378[176] = 0.0;
   out_8191642551332520378[177] = 0.0;
   out_8191642551332520378[178] = 0.0;
   out_8191642551332520378[179] = 0.0;
   out_8191642551332520378[180] = 0.0;
   out_8191642551332520378[181] = 0.0;
   out_8191642551332520378[182] = 0.0;
   out_8191642551332520378[183] = 0.0;
   out_8191642551332520378[184] = 0.0;
   out_8191642551332520378[185] = 0.0;
   out_8191642551332520378[186] = 0.0;
   out_8191642551332520378[187] = 0.0;
   out_8191642551332520378[188] = 0.0;
   out_8191642551332520378[189] = 0.0;
   out_8191642551332520378[190] = 1.0;
   out_8191642551332520378[191] = 0.0;
   out_8191642551332520378[192] = 0.0;
   out_8191642551332520378[193] = 0.0;
   out_8191642551332520378[194] = 0.0;
   out_8191642551332520378[195] = 0.0;
   out_8191642551332520378[196] = 0.0;
   out_8191642551332520378[197] = 0.0;
   out_8191642551332520378[198] = 0.0;
   out_8191642551332520378[199] = 0.0;
   out_8191642551332520378[200] = 0.0;
   out_8191642551332520378[201] = 0.0;
   out_8191642551332520378[202] = 0.0;
   out_8191642551332520378[203] = 0.0;
   out_8191642551332520378[204] = 0.0;
   out_8191642551332520378[205] = 0.0;
   out_8191642551332520378[206] = 0.0;
   out_8191642551332520378[207] = 0.0;
   out_8191642551332520378[208] = 0.0;
   out_8191642551332520378[209] = 1.0;
   out_8191642551332520378[210] = 0.0;
   out_8191642551332520378[211] = 0.0;
   out_8191642551332520378[212] = 0.0;
   out_8191642551332520378[213] = 0.0;
   out_8191642551332520378[214] = 0.0;
   out_8191642551332520378[215] = 0.0;
   out_8191642551332520378[216] = 0.0;
   out_8191642551332520378[217] = 0.0;
   out_8191642551332520378[218] = 0.0;
   out_8191642551332520378[219] = 0.0;
   out_8191642551332520378[220] = 0.0;
   out_8191642551332520378[221] = 0.0;
   out_8191642551332520378[222] = 0.0;
   out_8191642551332520378[223] = 0.0;
   out_8191642551332520378[224] = 0.0;
   out_8191642551332520378[225] = 0.0;
   out_8191642551332520378[226] = 0.0;
   out_8191642551332520378[227] = 0.0;
   out_8191642551332520378[228] = 1.0;
   out_8191642551332520378[229] = 0.0;
   out_8191642551332520378[230] = 0.0;
   out_8191642551332520378[231] = 0.0;
   out_8191642551332520378[232] = 0.0;
   out_8191642551332520378[233] = 0.0;
   out_8191642551332520378[234] = 0.0;
   out_8191642551332520378[235] = 0.0;
   out_8191642551332520378[236] = 0.0;
   out_8191642551332520378[237] = 0.0;
   out_8191642551332520378[238] = 0.0;
   out_8191642551332520378[239] = 0.0;
   out_8191642551332520378[240] = 0.0;
   out_8191642551332520378[241] = 0.0;
   out_8191642551332520378[242] = 0.0;
   out_8191642551332520378[243] = 0.0;
   out_8191642551332520378[244] = 0.0;
   out_8191642551332520378[245] = 0.0;
   out_8191642551332520378[246] = 0.0;
   out_8191642551332520378[247] = 1.0;
   out_8191642551332520378[248] = 0.0;
   out_8191642551332520378[249] = 0.0;
   out_8191642551332520378[250] = 0.0;
   out_8191642551332520378[251] = 0.0;
   out_8191642551332520378[252] = 0.0;
   out_8191642551332520378[253] = 0.0;
   out_8191642551332520378[254] = 0.0;
   out_8191642551332520378[255] = 0.0;
   out_8191642551332520378[256] = 0.0;
   out_8191642551332520378[257] = 0.0;
   out_8191642551332520378[258] = 0.0;
   out_8191642551332520378[259] = 0.0;
   out_8191642551332520378[260] = 0.0;
   out_8191642551332520378[261] = 0.0;
   out_8191642551332520378[262] = 0.0;
   out_8191642551332520378[263] = 0.0;
   out_8191642551332520378[264] = 0.0;
   out_8191642551332520378[265] = 0.0;
   out_8191642551332520378[266] = 1.0;
   out_8191642551332520378[267] = 0.0;
   out_8191642551332520378[268] = 0.0;
   out_8191642551332520378[269] = 0.0;
   out_8191642551332520378[270] = 0.0;
   out_8191642551332520378[271] = 0.0;
   out_8191642551332520378[272] = 0.0;
   out_8191642551332520378[273] = 0.0;
   out_8191642551332520378[274] = 0.0;
   out_8191642551332520378[275] = 0.0;
   out_8191642551332520378[276] = 0.0;
   out_8191642551332520378[277] = 0.0;
   out_8191642551332520378[278] = 0.0;
   out_8191642551332520378[279] = 0.0;
   out_8191642551332520378[280] = 0.0;
   out_8191642551332520378[281] = 0.0;
   out_8191642551332520378[282] = 0.0;
   out_8191642551332520378[283] = 0.0;
   out_8191642551332520378[284] = 0.0;
   out_8191642551332520378[285] = 1.0;
   out_8191642551332520378[286] = 0.0;
   out_8191642551332520378[287] = 0.0;
   out_8191642551332520378[288] = 0.0;
   out_8191642551332520378[289] = 0.0;
   out_8191642551332520378[290] = 0.0;
   out_8191642551332520378[291] = 0.0;
   out_8191642551332520378[292] = 0.0;
   out_8191642551332520378[293] = 0.0;
   out_8191642551332520378[294] = 0.0;
   out_8191642551332520378[295] = 0.0;
   out_8191642551332520378[296] = 0.0;
   out_8191642551332520378[297] = 0.0;
   out_8191642551332520378[298] = 0.0;
   out_8191642551332520378[299] = 0.0;
   out_8191642551332520378[300] = 0.0;
   out_8191642551332520378[301] = 0.0;
   out_8191642551332520378[302] = 0.0;
   out_8191642551332520378[303] = 0.0;
   out_8191642551332520378[304] = 1.0;
   out_8191642551332520378[305] = 0.0;
   out_8191642551332520378[306] = 0.0;
   out_8191642551332520378[307] = 0.0;
   out_8191642551332520378[308] = 0.0;
   out_8191642551332520378[309] = 0.0;
   out_8191642551332520378[310] = 0.0;
   out_8191642551332520378[311] = 0.0;
   out_8191642551332520378[312] = 0.0;
   out_8191642551332520378[313] = 0.0;
   out_8191642551332520378[314] = 0.0;
   out_8191642551332520378[315] = 0.0;
   out_8191642551332520378[316] = 0.0;
   out_8191642551332520378[317] = 0.0;
   out_8191642551332520378[318] = 0.0;
   out_8191642551332520378[319] = 0.0;
   out_8191642551332520378[320] = 0.0;
   out_8191642551332520378[321] = 0.0;
   out_8191642551332520378[322] = 0.0;
   out_8191642551332520378[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_520442097723238874) {
   out_520442097723238874[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_520442097723238874[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_520442097723238874[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_520442097723238874[3] = dt*state[12] + state[3];
   out_520442097723238874[4] = dt*state[13] + state[4];
   out_520442097723238874[5] = dt*state[14] + state[5];
   out_520442097723238874[6] = state[6];
   out_520442097723238874[7] = state[7];
   out_520442097723238874[8] = state[8];
   out_520442097723238874[9] = state[9];
   out_520442097723238874[10] = state[10];
   out_520442097723238874[11] = state[11];
   out_520442097723238874[12] = state[12];
   out_520442097723238874[13] = state[13];
   out_520442097723238874[14] = state[14];
   out_520442097723238874[15] = state[15];
   out_520442097723238874[16] = state[16];
   out_520442097723238874[17] = state[17];
}
void F_fun(double *state, double dt, double *out_6584279025116758398) {
   out_6584279025116758398[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6584279025116758398[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6584279025116758398[2] = 0;
   out_6584279025116758398[3] = 0;
   out_6584279025116758398[4] = 0;
   out_6584279025116758398[5] = 0;
   out_6584279025116758398[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6584279025116758398[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6584279025116758398[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6584279025116758398[9] = 0;
   out_6584279025116758398[10] = 0;
   out_6584279025116758398[11] = 0;
   out_6584279025116758398[12] = 0;
   out_6584279025116758398[13] = 0;
   out_6584279025116758398[14] = 0;
   out_6584279025116758398[15] = 0;
   out_6584279025116758398[16] = 0;
   out_6584279025116758398[17] = 0;
   out_6584279025116758398[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6584279025116758398[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6584279025116758398[20] = 0;
   out_6584279025116758398[21] = 0;
   out_6584279025116758398[22] = 0;
   out_6584279025116758398[23] = 0;
   out_6584279025116758398[24] = 0;
   out_6584279025116758398[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6584279025116758398[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6584279025116758398[27] = 0;
   out_6584279025116758398[28] = 0;
   out_6584279025116758398[29] = 0;
   out_6584279025116758398[30] = 0;
   out_6584279025116758398[31] = 0;
   out_6584279025116758398[32] = 0;
   out_6584279025116758398[33] = 0;
   out_6584279025116758398[34] = 0;
   out_6584279025116758398[35] = 0;
   out_6584279025116758398[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6584279025116758398[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6584279025116758398[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6584279025116758398[39] = 0;
   out_6584279025116758398[40] = 0;
   out_6584279025116758398[41] = 0;
   out_6584279025116758398[42] = 0;
   out_6584279025116758398[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6584279025116758398[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6584279025116758398[45] = 0;
   out_6584279025116758398[46] = 0;
   out_6584279025116758398[47] = 0;
   out_6584279025116758398[48] = 0;
   out_6584279025116758398[49] = 0;
   out_6584279025116758398[50] = 0;
   out_6584279025116758398[51] = 0;
   out_6584279025116758398[52] = 0;
   out_6584279025116758398[53] = 0;
   out_6584279025116758398[54] = 0;
   out_6584279025116758398[55] = 0;
   out_6584279025116758398[56] = 0;
   out_6584279025116758398[57] = 1;
   out_6584279025116758398[58] = 0;
   out_6584279025116758398[59] = 0;
   out_6584279025116758398[60] = 0;
   out_6584279025116758398[61] = 0;
   out_6584279025116758398[62] = 0;
   out_6584279025116758398[63] = 0;
   out_6584279025116758398[64] = 0;
   out_6584279025116758398[65] = 0;
   out_6584279025116758398[66] = dt;
   out_6584279025116758398[67] = 0;
   out_6584279025116758398[68] = 0;
   out_6584279025116758398[69] = 0;
   out_6584279025116758398[70] = 0;
   out_6584279025116758398[71] = 0;
   out_6584279025116758398[72] = 0;
   out_6584279025116758398[73] = 0;
   out_6584279025116758398[74] = 0;
   out_6584279025116758398[75] = 0;
   out_6584279025116758398[76] = 1;
   out_6584279025116758398[77] = 0;
   out_6584279025116758398[78] = 0;
   out_6584279025116758398[79] = 0;
   out_6584279025116758398[80] = 0;
   out_6584279025116758398[81] = 0;
   out_6584279025116758398[82] = 0;
   out_6584279025116758398[83] = 0;
   out_6584279025116758398[84] = 0;
   out_6584279025116758398[85] = dt;
   out_6584279025116758398[86] = 0;
   out_6584279025116758398[87] = 0;
   out_6584279025116758398[88] = 0;
   out_6584279025116758398[89] = 0;
   out_6584279025116758398[90] = 0;
   out_6584279025116758398[91] = 0;
   out_6584279025116758398[92] = 0;
   out_6584279025116758398[93] = 0;
   out_6584279025116758398[94] = 0;
   out_6584279025116758398[95] = 1;
   out_6584279025116758398[96] = 0;
   out_6584279025116758398[97] = 0;
   out_6584279025116758398[98] = 0;
   out_6584279025116758398[99] = 0;
   out_6584279025116758398[100] = 0;
   out_6584279025116758398[101] = 0;
   out_6584279025116758398[102] = 0;
   out_6584279025116758398[103] = 0;
   out_6584279025116758398[104] = dt;
   out_6584279025116758398[105] = 0;
   out_6584279025116758398[106] = 0;
   out_6584279025116758398[107] = 0;
   out_6584279025116758398[108] = 0;
   out_6584279025116758398[109] = 0;
   out_6584279025116758398[110] = 0;
   out_6584279025116758398[111] = 0;
   out_6584279025116758398[112] = 0;
   out_6584279025116758398[113] = 0;
   out_6584279025116758398[114] = 1;
   out_6584279025116758398[115] = 0;
   out_6584279025116758398[116] = 0;
   out_6584279025116758398[117] = 0;
   out_6584279025116758398[118] = 0;
   out_6584279025116758398[119] = 0;
   out_6584279025116758398[120] = 0;
   out_6584279025116758398[121] = 0;
   out_6584279025116758398[122] = 0;
   out_6584279025116758398[123] = 0;
   out_6584279025116758398[124] = 0;
   out_6584279025116758398[125] = 0;
   out_6584279025116758398[126] = 0;
   out_6584279025116758398[127] = 0;
   out_6584279025116758398[128] = 0;
   out_6584279025116758398[129] = 0;
   out_6584279025116758398[130] = 0;
   out_6584279025116758398[131] = 0;
   out_6584279025116758398[132] = 0;
   out_6584279025116758398[133] = 1;
   out_6584279025116758398[134] = 0;
   out_6584279025116758398[135] = 0;
   out_6584279025116758398[136] = 0;
   out_6584279025116758398[137] = 0;
   out_6584279025116758398[138] = 0;
   out_6584279025116758398[139] = 0;
   out_6584279025116758398[140] = 0;
   out_6584279025116758398[141] = 0;
   out_6584279025116758398[142] = 0;
   out_6584279025116758398[143] = 0;
   out_6584279025116758398[144] = 0;
   out_6584279025116758398[145] = 0;
   out_6584279025116758398[146] = 0;
   out_6584279025116758398[147] = 0;
   out_6584279025116758398[148] = 0;
   out_6584279025116758398[149] = 0;
   out_6584279025116758398[150] = 0;
   out_6584279025116758398[151] = 0;
   out_6584279025116758398[152] = 1;
   out_6584279025116758398[153] = 0;
   out_6584279025116758398[154] = 0;
   out_6584279025116758398[155] = 0;
   out_6584279025116758398[156] = 0;
   out_6584279025116758398[157] = 0;
   out_6584279025116758398[158] = 0;
   out_6584279025116758398[159] = 0;
   out_6584279025116758398[160] = 0;
   out_6584279025116758398[161] = 0;
   out_6584279025116758398[162] = 0;
   out_6584279025116758398[163] = 0;
   out_6584279025116758398[164] = 0;
   out_6584279025116758398[165] = 0;
   out_6584279025116758398[166] = 0;
   out_6584279025116758398[167] = 0;
   out_6584279025116758398[168] = 0;
   out_6584279025116758398[169] = 0;
   out_6584279025116758398[170] = 0;
   out_6584279025116758398[171] = 1;
   out_6584279025116758398[172] = 0;
   out_6584279025116758398[173] = 0;
   out_6584279025116758398[174] = 0;
   out_6584279025116758398[175] = 0;
   out_6584279025116758398[176] = 0;
   out_6584279025116758398[177] = 0;
   out_6584279025116758398[178] = 0;
   out_6584279025116758398[179] = 0;
   out_6584279025116758398[180] = 0;
   out_6584279025116758398[181] = 0;
   out_6584279025116758398[182] = 0;
   out_6584279025116758398[183] = 0;
   out_6584279025116758398[184] = 0;
   out_6584279025116758398[185] = 0;
   out_6584279025116758398[186] = 0;
   out_6584279025116758398[187] = 0;
   out_6584279025116758398[188] = 0;
   out_6584279025116758398[189] = 0;
   out_6584279025116758398[190] = 1;
   out_6584279025116758398[191] = 0;
   out_6584279025116758398[192] = 0;
   out_6584279025116758398[193] = 0;
   out_6584279025116758398[194] = 0;
   out_6584279025116758398[195] = 0;
   out_6584279025116758398[196] = 0;
   out_6584279025116758398[197] = 0;
   out_6584279025116758398[198] = 0;
   out_6584279025116758398[199] = 0;
   out_6584279025116758398[200] = 0;
   out_6584279025116758398[201] = 0;
   out_6584279025116758398[202] = 0;
   out_6584279025116758398[203] = 0;
   out_6584279025116758398[204] = 0;
   out_6584279025116758398[205] = 0;
   out_6584279025116758398[206] = 0;
   out_6584279025116758398[207] = 0;
   out_6584279025116758398[208] = 0;
   out_6584279025116758398[209] = 1;
   out_6584279025116758398[210] = 0;
   out_6584279025116758398[211] = 0;
   out_6584279025116758398[212] = 0;
   out_6584279025116758398[213] = 0;
   out_6584279025116758398[214] = 0;
   out_6584279025116758398[215] = 0;
   out_6584279025116758398[216] = 0;
   out_6584279025116758398[217] = 0;
   out_6584279025116758398[218] = 0;
   out_6584279025116758398[219] = 0;
   out_6584279025116758398[220] = 0;
   out_6584279025116758398[221] = 0;
   out_6584279025116758398[222] = 0;
   out_6584279025116758398[223] = 0;
   out_6584279025116758398[224] = 0;
   out_6584279025116758398[225] = 0;
   out_6584279025116758398[226] = 0;
   out_6584279025116758398[227] = 0;
   out_6584279025116758398[228] = 1;
   out_6584279025116758398[229] = 0;
   out_6584279025116758398[230] = 0;
   out_6584279025116758398[231] = 0;
   out_6584279025116758398[232] = 0;
   out_6584279025116758398[233] = 0;
   out_6584279025116758398[234] = 0;
   out_6584279025116758398[235] = 0;
   out_6584279025116758398[236] = 0;
   out_6584279025116758398[237] = 0;
   out_6584279025116758398[238] = 0;
   out_6584279025116758398[239] = 0;
   out_6584279025116758398[240] = 0;
   out_6584279025116758398[241] = 0;
   out_6584279025116758398[242] = 0;
   out_6584279025116758398[243] = 0;
   out_6584279025116758398[244] = 0;
   out_6584279025116758398[245] = 0;
   out_6584279025116758398[246] = 0;
   out_6584279025116758398[247] = 1;
   out_6584279025116758398[248] = 0;
   out_6584279025116758398[249] = 0;
   out_6584279025116758398[250] = 0;
   out_6584279025116758398[251] = 0;
   out_6584279025116758398[252] = 0;
   out_6584279025116758398[253] = 0;
   out_6584279025116758398[254] = 0;
   out_6584279025116758398[255] = 0;
   out_6584279025116758398[256] = 0;
   out_6584279025116758398[257] = 0;
   out_6584279025116758398[258] = 0;
   out_6584279025116758398[259] = 0;
   out_6584279025116758398[260] = 0;
   out_6584279025116758398[261] = 0;
   out_6584279025116758398[262] = 0;
   out_6584279025116758398[263] = 0;
   out_6584279025116758398[264] = 0;
   out_6584279025116758398[265] = 0;
   out_6584279025116758398[266] = 1;
   out_6584279025116758398[267] = 0;
   out_6584279025116758398[268] = 0;
   out_6584279025116758398[269] = 0;
   out_6584279025116758398[270] = 0;
   out_6584279025116758398[271] = 0;
   out_6584279025116758398[272] = 0;
   out_6584279025116758398[273] = 0;
   out_6584279025116758398[274] = 0;
   out_6584279025116758398[275] = 0;
   out_6584279025116758398[276] = 0;
   out_6584279025116758398[277] = 0;
   out_6584279025116758398[278] = 0;
   out_6584279025116758398[279] = 0;
   out_6584279025116758398[280] = 0;
   out_6584279025116758398[281] = 0;
   out_6584279025116758398[282] = 0;
   out_6584279025116758398[283] = 0;
   out_6584279025116758398[284] = 0;
   out_6584279025116758398[285] = 1;
   out_6584279025116758398[286] = 0;
   out_6584279025116758398[287] = 0;
   out_6584279025116758398[288] = 0;
   out_6584279025116758398[289] = 0;
   out_6584279025116758398[290] = 0;
   out_6584279025116758398[291] = 0;
   out_6584279025116758398[292] = 0;
   out_6584279025116758398[293] = 0;
   out_6584279025116758398[294] = 0;
   out_6584279025116758398[295] = 0;
   out_6584279025116758398[296] = 0;
   out_6584279025116758398[297] = 0;
   out_6584279025116758398[298] = 0;
   out_6584279025116758398[299] = 0;
   out_6584279025116758398[300] = 0;
   out_6584279025116758398[301] = 0;
   out_6584279025116758398[302] = 0;
   out_6584279025116758398[303] = 0;
   out_6584279025116758398[304] = 1;
   out_6584279025116758398[305] = 0;
   out_6584279025116758398[306] = 0;
   out_6584279025116758398[307] = 0;
   out_6584279025116758398[308] = 0;
   out_6584279025116758398[309] = 0;
   out_6584279025116758398[310] = 0;
   out_6584279025116758398[311] = 0;
   out_6584279025116758398[312] = 0;
   out_6584279025116758398[313] = 0;
   out_6584279025116758398[314] = 0;
   out_6584279025116758398[315] = 0;
   out_6584279025116758398[316] = 0;
   out_6584279025116758398[317] = 0;
   out_6584279025116758398[318] = 0;
   out_6584279025116758398[319] = 0;
   out_6584279025116758398[320] = 0;
   out_6584279025116758398[321] = 0;
   out_6584279025116758398[322] = 0;
   out_6584279025116758398[323] = 1;
}
void h_4(double *state, double *unused, double *out_4978970683185074840) {
   out_4978970683185074840[0] = state[6] + state[9];
   out_4978970683185074840[1] = state[7] + state[10];
   out_4978970683185074840[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_5102583137337950503) {
   out_5102583137337950503[0] = 0;
   out_5102583137337950503[1] = 0;
   out_5102583137337950503[2] = 0;
   out_5102583137337950503[3] = 0;
   out_5102583137337950503[4] = 0;
   out_5102583137337950503[5] = 0;
   out_5102583137337950503[6] = 1;
   out_5102583137337950503[7] = 0;
   out_5102583137337950503[8] = 0;
   out_5102583137337950503[9] = 1;
   out_5102583137337950503[10] = 0;
   out_5102583137337950503[11] = 0;
   out_5102583137337950503[12] = 0;
   out_5102583137337950503[13] = 0;
   out_5102583137337950503[14] = 0;
   out_5102583137337950503[15] = 0;
   out_5102583137337950503[16] = 0;
   out_5102583137337950503[17] = 0;
   out_5102583137337950503[18] = 0;
   out_5102583137337950503[19] = 0;
   out_5102583137337950503[20] = 0;
   out_5102583137337950503[21] = 0;
   out_5102583137337950503[22] = 0;
   out_5102583137337950503[23] = 0;
   out_5102583137337950503[24] = 0;
   out_5102583137337950503[25] = 1;
   out_5102583137337950503[26] = 0;
   out_5102583137337950503[27] = 0;
   out_5102583137337950503[28] = 1;
   out_5102583137337950503[29] = 0;
   out_5102583137337950503[30] = 0;
   out_5102583137337950503[31] = 0;
   out_5102583137337950503[32] = 0;
   out_5102583137337950503[33] = 0;
   out_5102583137337950503[34] = 0;
   out_5102583137337950503[35] = 0;
   out_5102583137337950503[36] = 0;
   out_5102583137337950503[37] = 0;
   out_5102583137337950503[38] = 0;
   out_5102583137337950503[39] = 0;
   out_5102583137337950503[40] = 0;
   out_5102583137337950503[41] = 0;
   out_5102583137337950503[42] = 0;
   out_5102583137337950503[43] = 0;
   out_5102583137337950503[44] = 1;
   out_5102583137337950503[45] = 0;
   out_5102583137337950503[46] = 0;
   out_5102583137337950503[47] = 1;
   out_5102583137337950503[48] = 0;
   out_5102583137337950503[49] = 0;
   out_5102583137337950503[50] = 0;
   out_5102583137337950503[51] = 0;
   out_5102583137337950503[52] = 0;
   out_5102583137337950503[53] = 0;
}
void h_10(double *state, double *unused, double *out_7709220035694319519) {
   out_7709220035694319519[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_7709220035694319519[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_7709220035694319519[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_1634938432463718473) {
   out_1634938432463718473[0] = 0;
   out_1634938432463718473[1] = 9.8100000000000005*cos(state[1]);
   out_1634938432463718473[2] = 0;
   out_1634938432463718473[3] = 0;
   out_1634938432463718473[4] = -state[8];
   out_1634938432463718473[5] = state[7];
   out_1634938432463718473[6] = 0;
   out_1634938432463718473[7] = state[5];
   out_1634938432463718473[8] = -state[4];
   out_1634938432463718473[9] = 0;
   out_1634938432463718473[10] = 0;
   out_1634938432463718473[11] = 0;
   out_1634938432463718473[12] = 1;
   out_1634938432463718473[13] = 0;
   out_1634938432463718473[14] = 0;
   out_1634938432463718473[15] = 1;
   out_1634938432463718473[16] = 0;
   out_1634938432463718473[17] = 0;
   out_1634938432463718473[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_1634938432463718473[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_1634938432463718473[20] = 0;
   out_1634938432463718473[21] = state[8];
   out_1634938432463718473[22] = 0;
   out_1634938432463718473[23] = -state[6];
   out_1634938432463718473[24] = -state[5];
   out_1634938432463718473[25] = 0;
   out_1634938432463718473[26] = state[3];
   out_1634938432463718473[27] = 0;
   out_1634938432463718473[28] = 0;
   out_1634938432463718473[29] = 0;
   out_1634938432463718473[30] = 0;
   out_1634938432463718473[31] = 1;
   out_1634938432463718473[32] = 0;
   out_1634938432463718473[33] = 0;
   out_1634938432463718473[34] = 1;
   out_1634938432463718473[35] = 0;
   out_1634938432463718473[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_1634938432463718473[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_1634938432463718473[38] = 0;
   out_1634938432463718473[39] = -state[7];
   out_1634938432463718473[40] = state[6];
   out_1634938432463718473[41] = 0;
   out_1634938432463718473[42] = state[4];
   out_1634938432463718473[43] = -state[3];
   out_1634938432463718473[44] = 0;
   out_1634938432463718473[45] = 0;
   out_1634938432463718473[46] = 0;
   out_1634938432463718473[47] = 0;
   out_1634938432463718473[48] = 0;
   out_1634938432463718473[49] = 0;
   out_1634938432463718473[50] = 1;
   out_1634938432463718473[51] = 0;
   out_1634938432463718473[52] = 0;
   out_1634938432463718473[53] = 1;
}
void h_13(double *state, double *unused, double *out_1264469236668480193) {
   out_1264469236668480193[0] = state[3];
   out_1264469236668480193[1] = state[4];
   out_1264469236668480193[2] = state[5];
}
void H_13(double *state, double *unused, double *out_1890309312005617702) {
   out_1890309312005617702[0] = 0;
   out_1890309312005617702[1] = 0;
   out_1890309312005617702[2] = 0;
   out_1890309312005617702[3] = 1;
   out_1890309312005617702[4] = 0;
   out_1890309312005617702[5] = 0;
   out_1890309312005617702[6] = 0;
   out_1890309312005617702[7] = 0;
   out_1890309312005617702[8] = 0;
   out_1890309312005617702[9] = 0;
   out_1890309312005617702[10] = 0;
   out_1890309312005617702[11] = 0;
   out_1890309312005617702[12] = 0;
   out_1890309312005617702[13] = 0;
   out_1890309312005617702[14] = 0;
   out_1890309312005617702[15] = 0;
   out_1890309312005617702[16] = 0;
   out_1890309312005617702[17] = 0;
   out_1890309312005617702[18] = 0;
   out_1890309312005617702[19] = 0;
   out_1890309312005617702[20] = 0;
   out_1890309312005617702[21] = 0;
   out_1890309312005617702[22] = 1;
   out_1890309312005617702[23] = 0;
   out_1890309312005617702[24] = 0;
   out_1890309312005617702[25] = 0;
   out_1890309312005617702[26] = 0;
   out_1890309312005617702[27] = 0;
   out_1890309312005617702[28] = 0;
   out_1890309312005617702[29] = 0;
   out_1890309312005617702[30] = 0;
   out_1890309312005617702[31] = 0;
   out_1890309312005617702[32] = 0;
   out_1890309312005617702[33] = 0;
   out_1890309312005617702[34] = 0;
   out_1890309312005617702[35] = 0;
   out_1890309312005617702[36] = 0;
   out_1890309312005617702[37] = 0;
   out_1890309312005617702[38] = 0;
   out_1890309312005617702[39] = 0;
   out_1890309312005617702[40] = 0;
   out_1890309312005617702[41] = 1;
   out_1890309312005617702[42] = 0;
   out_1890309312005617702[43] = 0;
   out_1890309312005617702[44] = 0;
   out_1890309312005617702[45] = 0;
   out_1890309312005617702[46] = 0;
   out_1890309312005617702[47] = 0;
   out_1890309312005617702[48] = 0;
   out_1890309312005617702[49] = 0;
   out_1890309312005617702[50] = 0;
   out_1890309312005617702[51] = 0;
   out_1890309312005617702[52] = 0;
   out_1890309312005617702[53] = 0;
}
void h_14(double *state, double *unused, double *out_7448650089492096607) {
   out_7448650089492096607[0] = state[6];
   out_7448650089492096607[1] = state[7];
   out_7448650089492096607[2] = state[8];
}
void H_14(double *state, double *unused, double *out_1139342280998465974) {
   out_1139342280998465974[0] = 0;
   out_1139342280998465974[1] = 0;
   out_1139342280998465974[2] = 0;
   out_1139342280998465974[3] = 0;
   out_1139342280998465974[4] = 0;
   out_1139342280998465974[5] = 0;
   out_1139342280998465974[6] = 1;
   out_1139342280998465974[7] = 0;
   out_1139342280998465974[8] = 0;
   out_1139342280998465974[9] = 0;
   out_1139342280998465974[10] = 0;
   out_1139342280998465974[11] = 0;
   out_1139342280998465974[12] = 0;
   out_1139342280998465974[13] = 0;
   out_1139342280998465974[14] = 0;
   out_1139342280998465974[15] = 0;
   out_1139342280998465974[16] = 0;
   out_1139342280998465974[17] = 0;
   out_1139342280998465974[18] = 0;
   out_1139342280998465974[19] = 0;
   out_1139342280998465974[20] = 0;
   out_1139342280998465974[21] = 0;
   out_1139342280998465974[22] = 0;
   out_1139342280998465974[23] = 0;
   out_1139342280998465974[24] = 0;
   out_1139342280998465974[25] = 1;
   out_1139342280998465974[26] = 0;
   out_1139342280998465974[27] = 0;
   out_1139342280998465974[28] = 0;
   out_1139342280998465974[29] = 0;
   out_1139342280998465974[30] = 0;
   out_1139342280998465974[31] = 0;
   out_1139342280998465974[32] = 0;
   out_1139342280998465974[33] = 0;
   out_1139342280998465974[34] = 0;
   out_1139342280998465974[35] = 0;
   out_1139342280998465974[36] = 0;
   out_1139342280998465974[37] = 0;
   out_1139342280998465974[38] = 0;
   out_1139342280998465974[39] = 0;
   out_1139342280998465974[40] = 0;
   out_1139342280998465974[41] = 0;
   out_1139342280998465974[42] = 0;
   out_1139342280998465974[43] = 0;
   out_1139342280998465974[44] = 1;
   out_1139342280998465974[45] = 0;
   out_1139342280998465974[46] = 0;
   out_1139342280998465974[47] = 0;
   out_1139342280998465974[48] = 0;
   out_1139342280998465974[49] = 0;
   out_1139342280998465974[50] = 0;
   out_1139342280998465974[51] = 0;
   out_1139342280998465974[52] = 0;
   out_1139342280998465974[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_4123319102707339098) {
  err_fun(nom_x, delta_x, out_4123319102707339098);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3497286036792916193) {
  inv_err_fun(nom_x, true_x, out_3497286036792916193);
}
void pose_H_mod_fun(double *state, double *out_8191642551332520378) {
  H_mod_fun(state, out_8191642551332520378);
}
void pose_f_fun(double *state, double dt, double *out_520442097723238874) {
  f_fun(state,  dt, out_520442097723238874);
}
void pose_F_fun(double *state, double dt, double *out_6584279025116758398) {
  F_fun(state,  dt, out_6584279025116758398);
}
void pose_h_4(double *state, double *unused, double *out_4978970683185074840) {
  h_4(state, unused, out_4978970683185074840);
}
void pose_H_4(double *state, double *unused, double *out_5102583137337950503) {
  H_4(state, unused, out_5102583137337950503);
}
void pose_h_10(double *state, double *unused, double *out_7709220035694319519) {
  h_10(state, unused, out_7709220035694319519);
}
void pose_H_10(double *state, double *unused, double *out_1634938432463718473) {
  H_10(state, unused, out_1634938432463718473);
}
void pose_h_13(double *state, double *unused, double *out_1264469236668480193) {
  h_13(state, unused, out_1264469236668480193);
}
void pose_H_13(double *state, double *unused, double *out_1890309312005617702) {
  H_13(state, unused, out_1890309312005617702);
}
void pose_h_14(double *state, double *unused, double *out_7448650089492096607) {
  h_14(state, unused, out_7448650089492096607);
}
void pose_H_14(double *state, double *unused, double *out_1139342280998465974) {
  H_14(state, unused, out_1139342280998465974);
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
