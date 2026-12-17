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
void err_fun(double *nom_x, double *delta_x, double *out_4730175571721146646) {
   out_4730175571721146646[0] = delta_x[0] + nom_x[0];
   out_4730175571721146646[1] = delta_x[1] + nom_x[1];
   out_4730175571721146646[2] = delta_x[2] + nom_x[2];
   out_4730175571721146646[3] = delta_x[3] + nom_x[3];
   out_4730175571721146646[4] = delta_x[4] + nom_x[4];
   out_4730175571721146646[5] = delta_x[5] + nom_x[5];
   out_4730175571721146646[6] = delta_x[6] + nom_x[6];
   out_4730175571721146646[7] = delta_x[7] + nom_x[7];
   out_4730175571721146646[8] = delta_x[8] + nom_x[8];
   out_4730175571721146646[9] = delta_x[9] + nom_x[9];
   out_4730175571721146646[10] = delta_x[10] + nom_x[10];
   out_4730175571721146646[11] = delta_x[11] + nom_x[11];
   out_4730175571721146646[12] = delta_x[12] + nom_x[12];
   out_4730175571721146646[13] = delta_x[13] + nom_x[13];
   out_4730175571721146646[14] = delta_x[14] + nom_x[14];
   out_4730175571721146646[15] = delta_x[15] + nom_x[15];
   out_4730175571721146646[16] = delta_x[16] + nom_x[16];
   out_4730175571721146646[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_401263606157179144) {
   out_401263606157179144[0] = -nom_x[0] + true_x[0];
   out_401263606157179144[1] = -nom_x[1] + true_x[1];
   out_401263606157179144[2] = -nom_x[2] + true_x[2];
   out_401263606157179144[3] = -nom_x[3] + true_x[3];
   out_401263606157179144[4] = -nom_x[4] + true_x[4];
   out_401263606157179144[5] = -nom_x[5] + true_x[5];
   out_401263606157179144[6] = -nom_x[6] + true_x[6];
   out_401263606157179144[7] = -nom_x[7] + true_x[7];
   out_401263606157179144[8] = -nom_x[8] + true_x[8];
   out_401263606157179144[9] = -nom_x[9] + true_x[9];
   out_401263606157179144[10] = -nom_x[10] + true_x[10];
   out_401263606157179144[11] = -nom_x[11] + true_x[11];
   out_401263606157179144[12] = -nom_x[12] + true_x[12];
   out_401263606157179144[13] = -nom_x[13] + true_x[13];
   out_401263606157179144[14] = -nom_x[14] + true_x[14];
   out_401263606157179144[15] = -nom_x[15] + true_x[15];
   out_401263606157179144[16] = -nom_x[16] + true_x[16];
   out_401263606157179144[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_5564041206949532806) {
   out_5564041206949532806[0] = 1.0;
   out_5564041206949532806[1] = 0.0;
   out_5564041206949532806[2] = 0.0;
   out_5564041206949532806[3] = 0.0;
   out_5564041206949532806[4] = 0.0;
   out_5564041206949532806[5] = 0.0;
   out_5564041206949532806[6] = 0.0;
   out_5564041206949532806[7] = 0.0;
   out_5564041206949532806[8] = 0.0;
   out_5564041206949532806[9] = 0.0;
   out_5564041206949532806[10] = 0.0;
   out_5564041206949532806[11] = 0.0;
   out_5564041206949532806[12] = 0.0;
   out_5564041206949532806[13] = 0.0;
   out_5564041206949532806[14] = 0.0;
   out_5564041206949532806[15] = 0.0;
   out_5564041206949532806[16] = 0.0;
   out_5564041206949532806[17] = 0.0;
   out_5564041206949532806[18] = 0.0;
   out_5564041206949532806[19] = 1.0;
   out_5564041206949532806[20] = 0.0;
   out_5564041206949532806[21] = 0.0;
   out_5564041206949532806[22] = 0.0;
   out_5564041206949532806[23] = 0.0;
   out_5564041206949532806[24] = 0.0;
   out_5564041206949532806[25] = 0.0;
   out_5564041206949532806[26] = 0.0;
   out_5564041206949532806[27] = 0.0;
   out_5564041206949532806[28] = 0.0;
   out_5564041206949532806[29] = 0.0;
   out_5564041206949532806[30] = 0.0;
   out_5564041206949532806[31] = 0.0;
   out_5564041206949532806[32] = 0.0;
   out_5564041206949532806[33] = 0.0;
   out_5564041206949532806[34] = 0.0;
   out_5564041206949532806[35] = 0.0;
   out_5564041206949532806[36] = 0.0;
   out_5564041206949532806[37] = 0.0;
   out_5564041206949532806[38] = 1.0;
   out_5564041206949532806[39] = 0.0;
   out_5564041206949532806[40] = 0.0;
   out_5564041206949532806[41] = 0.0;
   out_5564041206949532806[42] = 0.0;
   out_5564041206949532806[43] = 0.0;
   out_5564041206949532806[44] = 0.0;
   out_5564041206949532806[45] = 0.0;
   out_5564041206949532806[46] = 0.0;
   out_5564041206949532806[47] = 0.0;
   out_5564041206949532806[48] = 0.0;
   out_5564041206949532806[49] = 0.0;
   out_5564041206949532806[50] = 0.0;
   out_5564041206949532806[51] = 0.0;
   out_5564041206949532806[52] = 0.0;
   out_5564041206949532806[53] = 0.0;
   out_5564041206949532806[54] = 0.0;
   out_5564041206949532806[55] = 0.0;
   out_5564041206949532806[56] = 0.0;
   out_5564041206949532806[57] = 1.0;
   out_5564041206949532806[58] = 0.0;
   out_5564041206949532806[59] = 0.0;
   out_5564041206949532806[60] = 0.0;
   out_5564041206949532806[61] = 0.0;
   out_5564041206949532806[62] = 0.0;
   out_5564041206949532806[63] = 0.0;
   out_5564041206949532806[64] = 0.0;
   out_5564041206949532806[65] = 0.0;
   out_5564041206949532806[66] = 0.0;
   out_5564041206949532806[67] = 0.0;
   out_5564041206949532806[68] = 0.0;
   out_5564041206949532806[69] = 0.0;
   out_5564041206949532806[70] = 0.0;
   out_5564041206949532806[71] = 0.0;
   out_5564041206949532806[72] = 0.0;
   out_5564041206949532806[73] = 0.0;
   out_5564041206949532806[74] = 0.0;
   out_5564041206949532806[75] = 0.0;
   out_5564041206949532806[76] = 1.0;
   out_5564041206949532806[77] = 0.0;
   out_5564041206949532806[78] = 0.0;
   out_5564041206949532806[79] = 0.0;
   out_5564041206949532806[80] = 0.0;
   out_5564041206949532806[81] = 0.0;
   out_5564041206949532806[82] = 0.0;
   out_5564041206949532806[83] = 0.0;
   out_5564041206949532806[84] = 0.0;
   out_5564041206949532806[85] = 0.0;
   out_5564041206949532806[86] = 0.0;
   out_5564041206949532806[87] = 0.0;
   out_5564041206949532806[88] = 0.0;
   out_5564041206949532806[89] = 0.0;
   out_5564041206949532806[90] = 0.0;
   out_5564041206949532806[91] = 0.0;
   out_5564041206949532806[92] = 0.0;
   out_5564041206949532806[93] = 0.0;
   out_5564041206949532806[94] = 0.0;
   out_5564041206949532806[95] = 1.0;
   out_5564041206949532806[96] = 0.0;
   out_5564041206949532806[97] = 0.0;
   out_5564041206949532806[98] = 0.0;
   out_5564041206949532806[99] = 0.0;
   out_5564041206949532806[100] = 0.0;
   out_5564041206949532806[101] = 0.0;
   out_5564041206949532806[102] = 0.0;
   out_5564041206949532806[103] = 0.0;
   out_5564041206949532806[104] = 0.0;
   out_5564041206949532806[105] = 0.0;
   out_5564041206949532806[106] = 0.0;
   out_5564041206949532806[107] = 0.0;
   out_5564041206949532806[108] = 0.0;
   out_5564041206949532806[109] = 0.0;
   out_5564041206949532806[110] = 0.0;
   out_5564041206949532806[111] = 0.0;
   out_5564041206949532806[112] = 0.0;
   out_5564041206949532806[113] = 0.0;
   out_5564041206949532806[114] = 1.0;
   out_5564041206949532806[115] = 0.0;
   out_5564041206949532806[116] = 0.0;
   out_5564041206949532806[117] = 0.0;
   out_5564041206949532806[118] = 0.0;
   out_5564041206949532806[119] = 0.0;
   out_5564041206949532806[120] = 0.0;
   out_5564041206949532806[121] = 0.0;
   out_5564041206949532806[122] = 0.0;
   out_5564041206949532806[123] = 0.0;
   out_5564041206949532806[124] = 0.0;
   out_5564041206949532806[125] = 0.0;
   out_5564041206949532806[126] = 0.0;
   out_5564041206949532806[127] = 0.0;
   out_5564041206949532806[128] = 0.0;
   out_5564041206949532806[129] = 0.0;
   out_5564041206949532806[130] = 0.0;
   out_5564041206949532806[131] = 0.0;
   out_5564041206949532806[132] = 0.0;
   out_5564041206949532806[133] = 1.0;
   out_5564041206949532806[134] = 0.0;
   out_5564041206949532806[135] = 0.0;
   out_5564041206949532806[136] = 0.0;
   out_5564041206949532806[137] = 0.0;
   out_5564041206949532806[138] = 0.0;
   out_5564041206949532806[139] = 0.0;
   out_5564041206949532806[140] = 0.0;
   out_5564041206949532806[141] = 0.0;
   out_5564041206949532806[142] = 0.0;
   out_5564041206949532806[143] = 0.0;
   out_5564041206949532806[144] = 0.0;
   out_5564041206949532806[145] = 0.0;
   out_5564041206949532806[146] = 0.0;
   out_5564041206949532806[147] = 0.0;
   out_5564041206949532806[148] = 0.0;
   out_5564041206949532806[149] = 0.0;
   out_5564041206949532806[150] = 0.0;
   out_5564041206949532806[151] = 0.0;
   out_5564041206949532806[152] = 1.0;
   out_5564041206949532806[153] = 0.0;
   out_5564041206949532806[154] = 0.0;
   out_5564041206949532806[155] = 0.0;
   out_5564041206949532806[156] = 0.0;
   out_5564041206949532806[157] = 0.0;
   out_5564041206949532806[158] = 0.0;
   out_5564041206949532806[159] = 0.0;
   out_5564041206949532806[160] = 0.0;
   out_5564041206949532806[161] = 0.0;
   out_5564041206949532806[162] = 0.0;
   out_5564041206949532806[163] = 0.0;
   out_5564041206949532806[164] = 0.0;
   out_5564041206949532806[165] = 0.0;
   out_5564041206949532806[166] = 0.0;
   out_5564041206949532806[167] = 0.0;
   out_5564041206949532806[168] = 0.0;
   out_5564041206949532806[169] = 0.0;
   out_5564041206949532806[170] = 0.0;
   out_5564041206949532806[171] = 1.0;
   out_5564041206949532806[172] = 0.0;
   out_5564041206949532806[173] = 0.0;
   out_5564041206949532806[174] = 0.0;
   out_5564041206949532806[175] = 0.0;
   out_5564041206949532806[176] = 0.0;
   out_5564041206949532806[177] = 0.0;
   out_5564041206949532806[178] = 0.0;
   out_5564041206949532806[179] = 0.0;
   out_5564041206949532806[180] = 0.0;
   out_5564041206949532806[181] = 0.0;
   out_5564041206949532806[182] = 0.0;
   out_5564041206949532806[183] = 0.0;
   out_5564041206949532806[184] = 0.0;
   out_5564041206949532806[185] = 0.0;
   out_5564041206949532806[186] = 0.0;
   out_5564041206949532806[187] = 0.0;
   out_5564041206949532806[188] = 0.0;
   out_5564041206949532806[189] = 0.0;
   out_5564041206949532806[190] = 1.0;
   out_5564041206949532806[191] = 0.0;
   out_5564041206949532806[192] = 0.0;
   out_5564041206949532806[193] = 0.0;
   out_5564041206949532806[194] = 0.0;
   out_5564041206949532806[195] = 0.0;
   out_5564041206949532806[196] = 0.0;
   out_5564041206949532806[197] = 0.0;
   out_5564041206949532806[198] = 0.0;
   out_5564041206949532806[199] = 0.0;
   out_5564041206949532806[200] = 0.0;
   out_5564041206949532806[201] = 0.0;
   out_5564041206949532806[202] = 0.0;
   out_5564041206949532806[203] = 0.0;
   out_5564041206949532806[204] = 0.0;
   out_5564041206949532806[205] = 0.0;
   out_5564041206949532806[206] = 0.0;
   out_5564041206949532806[207] = 0.0;
   out_5564041206949532806[208] = 0.0;
   out_5564041206949532806[209] = 1.0;
   out_5564041206949532806[210] = 0.0;
   out_5564041206949532806[211] = 0.0;
   out_5564041206949532806[212] = 0.0;
   out_5564041206949532806[213] = 0.0;
   out_5564041206949532806[214] = 0.0;
   out_5564041206949532806[215] = 0.0;
   out_5564041206949532806[216] = 0.0;
   out_5564041206949532806[217] = 0.0;
   out_5564041206949532806[218] = 0.0;
   out_5564041206949532806[219] = 0.0;
   out_5564041206949532806[220] = 0.0;
   out_5564041206949532806[221] = 0.0;
   out_5564041206949532806[222] = 0.0;
   out_5564041206949532806[223] = 0.0;
   out_5564041206949532806[224] = 0.0;
   out_5564041206949532806[225] = 0.0;
   out_5564041206949532806[226] = 0.0;
   out_5564041206949532806[227] = 0.0;
   out_5564041206949532806[228] = 1.0;
   out_5564041206949532806[229] = 0.0;
   out_5564041206949532806[230] = 0.0;
   out_5564041206949532806[231] = 0.0;
   out_5564041206949532806[232] = 0.0;
   out_5564041206949532806[233] = 0.0;
   out_5564041206949532806[234] = 0.0;
   out_5564041206949532806[235] = 0.0;
   out_5564041206949532806[236] = 0.0;
   out_5564041206949532806[237] = 0.0;
   out_5564041206949532806[238] = 0.0;
   out_5564041206949532806[239] = 0.0;
   out_5564041206949532806[240] = 0.0;
   out_5564041206949532806[241] = 0.0;
   out_5564041206949532806[242] = 0.0;
   out_5564041206949532806[243] = 0.0;
   out_5564041206949532806[244] = 0.0;
   out_5564041206949532806[245] = 0.0;
   out_5564041206949532806[246] = 0.0;
   out_5564041206949532806[247] = 1.0;
   out_5564041206949532806[248] = 0.0;
   out_5564041206949532806[249] = 0.0;
   out_5564041206949532806[250] = 0.0;
   out_5564041206949532806[251] = 0.0;
   out_5564041206949532806[252] = 0.0;
   out_5564041206949532806[253] = 0.0;
   out_5564041206949532806[254] = 0.0;
   out_5564041206949532806[255] = 0.0;
   out_5564041206949532806[256] = 0.0;
   out_5564041206949532806[257] = 0.0;
   out_5564041206949532806[258] = 0.0;
   out_5564041206949532806[259] = 0.0;
   out_5564041206949532806[260] = 0.0;
   out_5564041206949532806[261] = 0.0;
   out_5564041206949532806[262] = 0.0;
   out_5564041206949532806[263] = 0.0;
   out_5564041206949532806[264] = 0.0;
   out_5564041206949532806[265] = 0.0;
   out_5564041206949532806[266] = 1.0;
   out_5564041206949532806[267] = 0.0;
   out_5564041206949532806[268] = 0.0;
   out_5564041206949532806[269] = 0.0;
   out_5564041206949532806[270] = 0.0;
   out_5564041206949532806[271] = 0.0;
   out_5564041206949532806[272] = 0.0;
   out_5564041206949532806[273] = 0.0;
   out_5564041206949532806[274] = 0.0;
   out_5564041206949532806[275] = 0.0;
   out_5564041206949532806[276] = 0.0;
   out_5564041206949532806[277] = 0.0;
   out_5564041206949532806[278] = 0.0;
   out_5564041206949532806[279] = 0.0;
   out_5564041206949532806[280] = 0.0;
   out_5564041206949532806[281] = 0.0;
   out_5564041206949532806[282] = 0.0;
   out_5564041206949532806[283] = 0.0;
   out_5564041206949532806[284] = 0.0;
   out_5564041206949532806[285] = 1.0;
   out_5564041206949532806[286] = 0.0;
   out_5564041206949532806[287] = 0.0;
   out_5564041206949532806[288] = 0.0;
   out_5564041206949532806[289] = 0.0;
   out_5564041206949532806[290] = 0.0;
   out_5564041206949532806[291] = 0.0;
   out_5564041206949532806[292] = 0.0;
   out_5564041206949532806[293] = 0.0;
   out_5564041206949532806[294] = 0.0;
   out_5564041206949532806[295] = 0.0;
   out_5564041206949532806[296] = 0.0;
   out_5564041206949532806[297] = 0.0;
   out_5564041206949532806[298] = 0.0;
   out_5564041206949532806[299] = 0.0;
   out_5564041206949532806[300] = 0.0;
   out_5564041206949532806[301] = 0.0;
   out_5564041206949532806[302] = 0.0;
   out_5564041206949532806[303] = 0.0;
   out_5564041206949532806[304] = 1.0;
   out_5564041206949532806[305] = 0.0;
   out_5564041206949532806[306] = 0.0;
   out_5564041206949532806[307] = 0.0;
   out_5564041206949532806[308] = 0.0;
   out_5564041206949532806[309] = 0.0;
   out_5564041206949532806[310] = 0.0;
   out_5564041206949532806[311] = 0.0;
   out_5564041206949532806[312] = 0.0;
   out_5564041206949532806[313] = 0.0;
   out_5564041206949532806[314] = 0.0;
   out_5564041206949532806[315] = 0.0;
   out_5564041206949532806[316] = 0.0;
   out_5564041206949532806[317] = 0.0;
   out_5564041206949532806[318] = 0.0;
   out_5564041206949532806[319] = 0.0;
   out_5564041206949532806[320] = 0.0;
   out_5564041206949532806[321] = 0.0;
   out_5564041206949532806[322] = 0.0;
   out_5564041206949532806[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_2071423381786571760) {
   out_2071423381786571760[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_2071423381786571760[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_2071423381786571760[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_2071423381786571760[3] = dt*state[12] + state[3];
   out_2071423381786571760[4] = dt*state[13] + state[4];
   out_2071423381786571760[5] = dt*state[14] + state[5];
   out_2071423381786571760[6] = state[6];
   out_2071423381786571760[7] = state[7];
   out_2071423381786571760[8] = state[8];
   out_2071423381786571760[9] = state[9];
   out_2071423381786571760[10] = state[10];
   out_2071423381786571760[11] = state[11];
   out_2071423381786571760[12] = state[12];
   out_2071423381786571760[13] = state[13];
   out_2071423381786571760[14] = state[14];
   out_2071423381786571760[15] = state[15];
   out_2071423381786571760[16] = state[16];
   out_2071423381786571760[17] = state[17];
}
void F_fun(double *state, double dt, double *out_4787563091795090781) {
   out_4787563091795090781[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4787563091795090781[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4787563091795090781[2] = 0;
   out_4787563091795090781[3] = 0;
   out_4787563091795090781[4] = 0;
   out_4787563091795090781[5] = 0;
   out_4787563091795090781[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4787563091795090781[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4787563091795090781[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4787563091795090781[9] = 0;
   out_4787563091795090781[10] = 0;
   out_4787563091795090781[11] = 0;
   out_4787563091795090781[12] = 0;
   out_4787563091795090781[13] = 0;
   out_4787563091795090781[14] = 0;
   out_4787563091795090781[15] = 0;
   out_4787563091795090781[16] = 0;
   out_4787563091795090781[17] = 0;
   out_4787563091795090781[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4787563091795090781[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4787563091795090781[20] = 0;
   out_4787563091795090781[21] = 0;
   out_4787563091795090781[22] = 0;
   out_4787563091795090781[23] = 0;
   out_4787563091795090781[24] = 0;
   out_4787563091795090781[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4787563091795090781[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4787563091795090781[27] = 0;
   out_4787563091795090781[28] = 0;
   out_4787563091795090781[29] = 0;
   out_4787563091795090781[30] = 0;
   out_4787563091795090781[31] = 0;
   out_4787563091795090781[32] = 0;
   out_4787563091795090781[33] = 0;
   out_4787563091795090781[34] = 0;
   out_4787563091795090781[35] = 0;
   out_4787563091795090781[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4787563091795090781[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4787563091795090781[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4787563091795090781[39] = 0;
   out_4787563091795090781[40] = 0;
   out_4787563091795090781[41] = 0;
   out_4787563091795090781[42] = 0;
   out_4787563091795090781[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4787563091795090781[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4787563091795090781[45] = 0;
   out_4787563091795090781[46] = 0;
   out_4787563091795090781[47] = 0;
   out_4787563091795090781[48] = 0;
   out_4787563091795090781[49] = 0;
   out_4787563091795090781[50] = 0;
   out_4787563091795090781[51] = 0;
   out_4787563091795090781[52] = 0;
   out_4787563091795090781[53] = 0;
   out_4787563091795090781[54] = 0;
   out_4787563091795090781[55] = 0;
   out_4787563091795090781[56] = 0;
   out_4787563091795090781[57] = 1;
   out_4787563091795090781[58] = 0;
   out_4787563091795090781[59] = 0;
   out_4787563091795090781[60] = 0;
   out_4787563091795090781[61] = 0;
   out_4787563091795090781[62] = 0;
   out_4787563091795090781[63] = 0;
   out_4787563091795090781[64] = 0;
   out_4787563091795090781[65] = 0;
   out_4787563091795090781[66] = dt;
   out_4787563091795090781[67] = 0;
   out_4787563091795090781[68] = 0;
   out_4787563091795090781[69] = 0;
   out_4787563091795090781[70] = 0;
   out_4787563091795090781[71] = 0;
   out_4787563091795090781[72] = 0;
   out_4787563091795090781[73] = 0;
   out_4787563091795090781[74] = 0;
   out_4787563091795090781[75] = 0;
   out_4787563091795090781[76] = 1;
   out_4787563091795090781[77] = 0;
   out_4787563091795090781[78] = 0;
   out_4787563091795090781[79] = 0;
   out_4787563091795090781[80] = 0;
   out_4787563091795090781[81] = 0;
   out_4787563091795090781[82] = 0;
   out_4787563091795090781[83] = 0;
   out_4787563091795090781[84] = 0;
   out_4787563091795090781[85] = dt;
   out_4787563091795090781[86] = 0;
   out_4787563091795090781[87] = 0;
   out_4787563091795090781[88] = 0;
   out_4787563091795090781[89] = 0;
   out_4787563091795090781[90] = 0;
   out_4787563091795090781[91] = 0;
   out_4787563091795090781[92] = 0;
   out_4787563091795090781[93] = 0;
   out_4787563091795090781[94] = 0;
   out_4787563091795090781[95] = 1;
   out_4787563091795090781[96] = 0;
   out_4787563091795090781[97] = 0;
   out_4787563091795090781[98] = 0;
   out_4787563091795090781[99] = 0;
   out_4787563091795090781[100] = 0;
   out_4787563091795090781[101] = 0;
   out_4787563091795090781[102] = 0;
   out_4787563091795090781[103] = 0;
   out_4787563091795090781[104] = dt;
   out_4787563091795090781[105] = 0;
   out_4787563091795090781[106] = 0;
   out_4787563091795090781[107] = 0;
   out_4787563091795090781[108] = 0;
   out_4787563091795090781[109] = 0;
   out_4787563091795090781[110] = 0;
   out_4787563091795090781[111] = 0;
   out_4787563091795090781[112] = 0;
   out_4787563091795090781[113] = 0;
   out_4787563091795090781[114] = 1;
   out_4787563091795090781[115] = 0;
   out_4787563091795090781[116] = 0;
   out_4787563091795090781[117] = 0;
   out_4787563091795090781[118] = 0;
   out_4787563091795090781[119] = 0;
   out_4787563091795090781[120] = 0;
   out_4787563091795090781[121] = 0;
   out_4787563091795090781[122] = 0;
   out_4787563091795090781[123] = 0;
   out_4787563091795090781[124] = 0;
   out_4787563091795090781[125] = 0;
   out_4787563091795090781[126] = 0;
   out_4787563091795090781[127] = 0;
   out_4787563091795090781[128] = 0;
   out_4787563091795090781[129] = 0;
   out_4787563091795090781[130] = 0;
   out_4787563091795090781[131] = 0;
   out_4787563091795090781[132] = 0;
   out_4787563091795090781[133] = 1;
   out_4787563091795090781[134] = 0;
   out_4787563091795090781[135] = 0;
   out_4787563091795090781[136] = 0;
   out_4787563091795090781[137] = 0;
   out_4787563091795090781[138] = 0;
   out_4787563091795090781[139] = 0;
   out_4787563091795090781[140] = 0;
   out_4787563091795090781[141] = 0;
   out_4787563091795090781[142] = 0;
   out_4787563091795090781[143] = 0;
   out_4787563091795090781[144] = 0;
   out_4787563091795090781[145] = 0;
   out_4787563091795090781[146] = 0;
   out_4787563091795090781[147] = 0;
   out_4787563091795090781[148] = 0;
   out_4787563091795090781[149] = 0;
   out_4787563091795090781[150] = 0;
   out_4787563091795090781[151] = 0;
   out_4787563091795090781[152] = 1;
   out_4787563091795090781[153] = 0;
   out_4787563091795090781[154] = 0;
   out_4787563091795090781[155] = 0;
   out_4787563091795090781[156] = 0;
   out_4787563091795090781[157] = 0;
   out_4787563091795090781[158] = 0;
   out_4787563091795090781[159] = 0;
   out_4787563091795090781[160] = 0;
   out_4787563091795090781[161] = 0;
   out_4787563091795090781[162] = 0;
   out_4787563091795090781[163] = 0;
   out_4787563091795090781[164] = 0;
   out_4787563091795090781[165] = 0;
   out_4787563091795090781[166] = 0;
   out_4787563091795090781[167] = 0;
   out_4787563091795090781[168] = 0;
   out_4787563091795090781[169] = 0;
   out_4787563091795090781[170] = 0;
   out_4787563091795090781[171] = 1;
   out_4787563091795090781[172] = 0;
   out_4787563091795090781[173] = 0;
   out_4787563091795090781[174] = 0;
   out_4787563091795090781[175] = 0;
   out_4787563091795090781[176] = 0;
   out_4787563091795090781[177] = 0;
   out_4787563091795090781[178] = 0;
   out_4787563091795090781[179] = 0;
   out_4787563091795090781[180] = 0;
   out_4787563091795090781[181] = 0;
   out_4787563091795090781[182] = 0;
   out_4787563091795090781[183] = 0;
   out_4787563091795090781[184] = 0;
   out_4787563091795090781[185] = 0;
   out_4787563091795090781[186] = 0;
   out_4787563091795090781[187] = 0;
   out_4787563091795090781[188] = 0;
   out_4787563091795090781[189] = 0;
   out_4787563091795090781[190] = 1;
   out_4787563091795090781[191] = 0;
   out_4787563091795090781[192] = 0;
   out_4787563091795090781[193] = 0;
   out_4787563091795090781[194] = 0;
   out_4787563091795090781[195] = 0;
   out_4787563091795090781[196] = 0;
   out_4787563091795090781[197] = 0;
   out_4787563091795090781[198] = 0;
   out_4787563091795090781[199] = 0;
   out_4787563091795090781[200] = 0;
   out_4787563091795090781[201] = 0;
   out_4787563091795090781[202] = 0;
   out_4787563091795090781[203] = 0;
   out_4787563091795090781[204] = 0;
   out_4787563091795090781[205] = 0;
   out_4787563091795090781[206] = 0;
   out_4787563091795090781[207] = 0;
   out_4787563091795090781[208] = 0;
   out_4787563091795090781[209] = 1;
   out_4787563091795090781[210] = 0;
   out_4787563091795090781[211] = 0;
   out_4787563091795090781[212] = 0;
   out_4787563091795090781[213] = 0;
   out_4787563091795090781[214] = 0;
   out_4787563091795090781[215] = 0;
   out_4787563091795090781[216] = 0;
   out_4787563091795090781[217] = 0;
   out_4787563091795090781[218] = 0;
   out_4787563091795090781[219] = 0;
   out_4787563091795090781[220] = 0;
   out_4787563091795090781[221] = 0;
   out_4787563091795090781[222] = 0;
   out_4787563091795090781[223] = 0;
   out_4787563091795090781[224] = 0;
   out_4787563091795090781[225] = 0;
   out_4787563091795090781[226] = 0;
   out_4787563091795090781[227] = 0;
   out_4787563091795090781[228] = 1;
   out_4787563091795090781[229] = 0;
   out_4787563091795090781[230] = 0;
   out_4787563091795090781[231] = 0;
   out_4787563091795090781[232] = 0;
   out_4787563091795090781[233] = 0;
   out_4787563091795090781[234] = 0;
   out_4787563091795090781[235] = 0;
   out_4787563091795090781[236] = 0;
   out_4787563091795090781[237] = 0;
   out_4787563091795090781[238] = 0;
   out_4787563091795090781[239] = 0;
   out_4787563091795090781[240] = 0;
   out_4787563091795090781[241] = 0;
   out_4787563091795090781[242] = 0;
   out_4787563091795090781[243] = 0;
   out_4787563091795090781[244] = 0;
   out_4787563091795090781[245] = 0;
   out_4787563091795090781[246] = 0;
   out_4787563091795090781[247] = 1;
   out_4787563091795090781[248] = 0;
   out_4787563091795090781[249] = 0;
   out_4787563091795090781[250] = 0;
   out_4787563091795090781[251] = 0;
   out_4787563091795090781[252] = 0;
   out_4787563091795090781[253] = 0;
   out_4787563091795090781[254] = 0;
   out_4787563091795090781[255] = 0;
   out_4787563091795090781[256] = 0;
   out_4787563091795090781[257] = 0;
   out_4787563091795090781[258] = 0;
   out_4787563091795090781[259] = 0;
   out_4787563091795090781[260] = 0;
   out_4787563091795090781[261] = 0;
   out_4787563091795090781[262] = 0;
   out_4787563091795090781[263] = 0;
   out_4787563091795090781[264] = 0;
   out_4787563091795090781[265] = 0;
   out_4787563091795090781[266] = 1;
   out_4787563091795090781[267] = 0;
   out_4787563091795090781[268] = 0;
   out_4787563091795090781[269] = 0;
   out_4787563091795090781[270] = 0;
   out_4787563091795090781[271] = 0;
   out_4787563091795090781[272] = 0;
   out_4787563091795090781[273] = 0;
   out_4787563091795090781[274] = 0;
   out_4787563091795090781[275] = 0;
   out_4787563091795090781[276] = 0;
   out_4787563091795090781[277] = 0;
   out_4787563091795090781[278] = 0;
   out_4787563091795090781[279] = 0;
   out_4787563091795090781[280] = 0;
   out_4787563091795090781[281] = 0;
   out_4787563091795090781[282] = 0;
   out_4787563091795090781[283] = 0;
   out_4787563091795090781[284] = 0;
   out_4787563091795090781[285] = 1;
   out_4787563091795090781[286] = 0;
   out_4787563091795090781[287] = 0;
   out_4787563091795090781[288] = 0;
   out_4787563091795090781[289] = 0;
   out_4787563091795090781[290] = 0;
   out_4787563091795090781[291] = 0;
   out_4787563091795090781[292] = 0;
   out_4787563091795090781[293] = 0;
   out_4787563091795090781[294] = 0;
   out_4787563091795090781[295] = 0;
   out_4787563091795090781[296] = 0;
   out_4787563091795090781[297] = 0;
   out_4787563091795090781[298] = 0;
   out_4787563091795090781[299] = 0;
   out_4787563091795090781[300] = 0;
   out_4787563091795090781[301] = 0;
   out_4787563091795090781[302] = 0;
   out_4787563091795090781[303] = 0;
   out_4787563091795090781[304] = 1;
   out_4787563091795090781[305] = 0;
   out_4787563091795090781[306] = 0;
   out_4787563091795090781[307] = 0;
   out_4787563091795090781[308] = 0;
   out_4787563091795090781[309] = 0;
   out_4787563091795090781[310] = 0;
   out_4787563091795090781[311] = 0;
   out_4787563091795090781[312] = 0;
   out_4787563091795090781[313] = 0;
   out_4787563091795090781[314] = 0;
   out_4787563091795090781[315] = 0;
   out_4787563091795090781[316] = 0;
   out_4787563091795090781[317] = 0;
   out_4787563091795090781[318] = 0;
   out_4787563091795090781[319] = 0;
   out_4787563091795090781[320] = 0;
   out_4787563091795090781[321] = 0;
   out_4787563091795090781[322] = 0;
   out_4787563091795090781[323] = 1;
}
void h_4(double *state, double *unused, double *out_9111790595015401416) {
   out_9111790595015401416[0] = state[6] + state[9];
   out_9111790595015401416[1] = state[7] + state[10];
   out_9111790595015401416[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_4366093725066634702) {
   out_4366093725066634702[0] = 0;
   out_4366093725066634702[1] = 0;
   out_4366093725066634702[2] = 0;
   out_4366093725066634702[3] = 0;
   out_4366093725066634702[4] = 0;
   out_4366093725066634702[5] = 0;
   out_4366093725066634702[6] = 1;
   out_4366093725066634702[7] = 0;
   out_4366093725066634702[8] = 0;
   out_4366093725066634702[9] = 1;
   out_4366093725066634702[10] = 0;
   out_4366093725066634702[11] = 0;
   out_4366093725066634702[12] = 0;
   out_4366093725066634702[13] = 0;
   out_4366093725066634702[14] = 0;
   out_4366093725066634702[15] = 0;
   out_4366093725066634702[16] = 0;
   out_4366093725066634702[17] = 0;
   out_4366093725066634702[18] = 0;
   out_4366093725066634702[19] = 0;
   out_4366093725066634702[20] = 0;
   out_4366093725066634702[21] = 0;
   out_4366093725066634702[22] = 0;
   out_4366093725066634702[23] = 0;
   out_4366093725066634702[24] = 0;
   out_4366093725066634702[25] = 1;
   out_4366093725066634702[26] = 0;
   out_4366093725066634702[27] = 0;
   out_4366093725066634702[28] = 1;
   out_4366093725066634702[29] = 0;
   out_4366093725066634702[30] = 0;
   out_4366093725066634702[31] = 0;
   out_4366093725066634702[32] = 0;
   out_4366093725066634702[33] = 0;
   out_4366093725066634702[34] = 0;
   out_4366093725066634702[35] = 0;
   out_4366093725066634702[36] = 0;
   out_4366093725066634702[37] = 0;
   out_4366093725066634702[38] = 0;
   out_4366093725066634702[39] = 0;
   out_4366093725066634702[40] = 0;
   out_4366093725066634702[41] = 0;
   out_4366093725066634702[42] = 0;
   out_4366093725066634702[43] = 0;
   out_4366093725066634702[44] = 1;
   out_4366093725066634702[45] = 0;
   out_4366093725066634702[46] = 0;
   out_4366093725066634702[47] = 1;
   out_4366093725066634702[48] = 0;
   out_4366093725066634702[49] = 0;
   out_4366093725066634702[50] = 0;
   out_4366093725066634702[51] = 0;
   out_4366093725066634702[52] = 0;
   out_4366093725066634702[53] = 0;
}
void h_10(double *state, double *unused, double *out_7445594412950972928) {
   out_7445594412950972928[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_7445594412950972928[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_7445594412950972928[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_3045708124260396539) {
   out_3045708124260396539[0] = 0;
   out_3045708124260396539[1] = 9.8100000000000005*cos(state[1]);
   out_3045708124260396539[2] = 0;
   out_3045708124260396539[3] = 0;
   out_3045708124260396539[4] = -state[8];
   out_3045708124260396539[5] = state[7];
   out_3045708124260396539[6] = 0;
   out_3045708124260396539[7] = state[5];
   out_3045708124260396539[8] = -state[4];
   out_3045708124260396539[9] = 0;
   out_3045708124260396539[10] = 0;
   out_3045708124260396539[11] = 0;
   out_3045708124260396539[12] = 1;
   out_3045708124260396539[13] = 0;
   out_3045708124260396539[14] = 0;
   out_3045708124260396539[15] = 1;
   out_3045708124260396539[16] = 0;
   out_3045708124260396539[17] = 0;
   out_3045708124260396539[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_3045708124260396539[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_3045708124260396539[20] = 0;
   out_3045708124260396539[21] = state[8];
   out_3045708124260396539[22] = 0;
   out_3045708124260396539[23] = -state[6];
   out_3045708124260396539[24] = -state[5];
   out_3045708124260396539[25] = 0;
   out_3045708124260396539[26] = state[3];
   out_3045708124260396539[27] = 0;
   out_3045708124260396539[28] = 0;
   out_3045708124260396539[29] = 0;
   out_3045708124260396539[30] = 0;
   out_3045708124260396539[31] = 1;
   out_3045708124260396539[32] = 0;
   out_3045708124260396539[33] = 0;
   out_3045708124260396539[34] = 1;
   out_3045708124260396539[35] = 0;
   out_3045708124260396539[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_3045708124260396539[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_3045708124260396539[38] = 0;
   out_3045708124260396539[39] = -state[7];
   out_3045708124260396539[40] = state[6];
   out_3045708124260396539[41] = 0;
   out_3045708124260396539[42] = state[4];
   out_3045708124260396539[43] = -state[3];
   out_3045708124260396539[44] = 0;
   out_3045708124260396539[45] = 0;
   out_3045708124260396539[46] = 0;
   out_3045708124260396539[47] = 0;
   out_3045708124260396539[48] = 0;
   out_3045708124260396539[49] = 0;
   out_3045708124260396539[50] = 1;
   out_3045708124260396539[51] = 0;
   out_3045708124260396539[52] = 0;
   out_3045708124260396539[53] = 1;
}
void h_13(double *state, double *unused, double *out_7149181176229038671) {
   out_7149181176229038671[0] = state[3];
   out_7149181176229038671[1] = state[4];
   out_7149181176229038671[2] = state[5];
}
void H_13(double *state, double *unused, double *out_1153819899734301901) {
   out_1153819899734301901[0] = 0;
   out_1153819899734301901[1] = 0;
   out_1153819899734301901[2] = 0;
   out_1153819899734301901[3] = 1;
   out_1153819899734301901[4] = 0;
   out_1153819899734301901[5] = 0;
   out_1153819899734301901[6] = 0;
   out_1153819899734301901[7] = 0;
   out_1153819899734301901[8] = 0;
   out_1153819899734301901[9] = 0;
   out_1153819899734301901[10] = 0;
   out_1153819899734301901[11] = 0;
   out_1153819899734301901[12] = 0;
   out_1153819899734301901[13] = 0;
   out_1153819899734301901[14] = 0;
   out_1153819899734301901[15] = 0;
   out_1153819899734301901[16] = 0;
   out_1153819899734301901[17] = 0;
   out_1153819899734301901[18] = 0;
   out_1153819899734301901[19] = 0;
   out_1153819899734301901[20] = 0;
   out_1153819899734301901[21] = 0;
   out_1153819899734301901[22] = 1;
   out_1153819899734301901[23] = 0;
   out_1153819899734301901[24] = 0;
   out_1153819899734301901[25] = 0;
   out_1153819899734301901[26] = 0;
   out_1153819899734301901[27] = 0;
   out_1153819899734301901[28] = 0;
   out_1153819899734301901[29] = 0;
   out_1153819899734301901[30] = 0;
   out_1153819899734301901[31] = 0;
   out_1153819899734301901[32] = 0;
   out_1153819899734301901[33] = 0;
   out_1153819899734301901[34] = 0;
   out_1153819899734301901[35] = 0;
   out_1153819899734301901[36] = 0;
   out_1153819899734301901[37] = 0;
   out_1153819899734301901[38] = 0;
   out_1153819899734301901[39] = 0;
   out_1153819899734301901[40] = 0;
   out_1153819899734301901[41] = 1;
   out_1153819899734301901[42] = 0;
   out_1153819899734301901[43] = 0;
   out_1153819899734301901[44] = 0;
   out_1153819899734301901[45] = 0;
   out_1153819899734301901[46] = 0;
   out_1153819899734301901[47] = 0;
   out_1153819899734301901[48] = 0;
   out_1153819899734301901[49] = 0;
   out_1153819899734301901[50] = 0;
   out_1153819899734301901[51] = 0;
   out_1153819899734301901[52] = 0;
   out_1153819899734301901[53] = 0;
}
void h_14(double *state, double *unused, double *out_1826174932136168560) {
   out_1826174932136168560[0] = state[6];
   out_1826174932136168560[1] = state[7];
   out_1826174932136168560[2] = state[8];
}
void H_14(double *state, double *unused, double *out_402852868727150173) {
   out_402852868727150173[0] = 0;
   out_402852868727150173[1] = 0;
   out_402852868727150173[2] = 0;
   out_402852868727150173[3] = 0;
   out_402852868727150173[4] = 0;
   out_402852868727150173[5] = 0;
   out_402852868727150173[6] = 1;
   out_402852868727150173[7] = 0;
   out_402852868727150173[8] = 0;
   out_402852868727150173[9] = 0;
   out_402852868727150173[10] = 0;
   out_402852868727150173[11] = 0;
   out_402852868727150173[12] = 0;
   out_402852868727150173[13] = 0;
   out_402852868727150173[14] = 0;
   out_402852868727150173[15] = 0;
   out_402852868727150173[16] = 0;
   out_402852868727150173[17] = 0;
   out_402852868727150173[18] = 0;
   out_402852868727150173[19] = 0;
   out_402852868727150173[20] = 0;
   out_402852868727150173[21] = 0;
   out_402852868727150173[22] = 0;
   out_402852868727150173[23] = 0;
   out_402852868727150173[24] = 0;
   out_402852868727150173[25] = 1;
   out_402852868727150173[26] = 0;
   out_402852868727150173[27] = 0;
   out_402852868727150173[28] = 0;
   out_402852868727150173[29] = 0;
   out_402852868727150173[30] = 0;
   out_402852868727150173[31] = 0;
   out_402852868727150173[32] = 0;
   out_402852868727150173[33] = 0;
   out_402852868727150173[34] = 0;
   out_402852868727150173[35] = 0;
   out_402852868727150173[36] = 0;
   out_402852868727150173[37] = 0;
   out_402852868727150173[38] = 0;
   out_402852868727150173[39] = 0;
   out_402852868727150173[40] = 0;
   out_402852868727150173[41] = 0;
   out_402852868727150173[42] = 0;
   out_402852868727150173[43] = 0;
   out_402852868727150173[44] = 1;
   out_402852868727150173[45] = 0;
   out_402852868727150173[46] = 0;
   out_402852868727150173[47] = 0;
   out_402852868727150173[48] = 0;
   out_402852868727150173[49] = 0;
   out_402852868727150173[50] = 0;
   out_402852868727150173[51] = 0;
   out_402852868727150173[52] = 0;
   out_402852868727150173[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_4730175571721146646) {
  err_fun(nom_x, delta_x, out_4730175571721146646);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_401263606157179144) {
  inv_err_fun(nom_x, true_x, out_401263606157179144);
}
void pose_H_mod_fun(double *state, double *out_5564041206949532806) {
  H_mod_fun(state, out_5564041206949532806);
}
void pose_f_fun(double *state, double dt, double *out_2071423381786571760) {
  f_fun(state,  dt, out_2071423381786571760);
}
void pose_F_fun(double *state, double dt, double *out_4787563091795090781) {
  F_fun(state,  dt, out_4787563091795090781);
}
void pose_h_4(double *state, double *unused, double *out_9111790595015401416) {
  h_4(state, unused, out_9111790595015401416);
}
void pose_H_4(double *state, double *unused, double *out_4366093725066634702) {
  H_4(state, unused, out_4366093725066634702);
}
void pose_h_10(double *state, double *unused, double *out_7445594412950972928) {
  h_10(state, unused, out_7445594412950972928);
}
void pose_H_10(double *state, double *unused, double *out_3045708124260396539) {
  H_10(state, unused, out_3045708124260396539);
}
void pose_h_13(double *state, double *unused, double *out_7149181176229038671) {
  h_13(state, unused, out_7149181176229038671);
}
void pose_H_13(double *state, double *unused, double *out_1153819899734301901) {
  H_13(state, unused, out_1153819899734301901);
}
void pose_h_14(double *state, double *unused, double *out_1826174932136168560) {
  h_14(state, unused, out_1826174932136168560);
}
void pose_H_14(double *state, double *unused, double *out_402852868727150173) {
  H_14(state, unused, out_402852868727150173);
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
