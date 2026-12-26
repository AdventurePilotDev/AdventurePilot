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
void err_fun(double *nom_x, double *delta_x, double *out_6426463083718475411) {
   out_6426463083718475411[0] = delta_x[0] + nom_x[0];
   out_6426463083718475411[1] = delta_x[1] + nom_x[1];
   out_6426463083718475411[2] = delta_x[2] + nom_x[2];
   out_6426463083718475411[3] = delta_x[3] + nom_x[3];
   out_6426463083718475411[4] = delta_x[4] + nom_x[4];
   out_6426463083718475411[5] = delta_x[5] + nom_x[5];
   out_6426463083718475411[6] = delta_x[6] + nom_x[6];
   out_6426463083718475411[7] = delta_x[7] + nom_x[7];
   out_6426463083718475411[8] = delta_x[8] + nom_x[8];
   out_6426463083718475411[9] = delta_x[9] + nom_x[9];
   out_6426463083718475411[10] = delta_x[10] + nom_x[10];
   out_6426463083718475411[11] = delta_x[11] + nom_x[11];
   out_6426463083718475411[12] = delta_x[12] + nom_x[12];
   out_6426463083718475411[13] = delta_x[13] + nom_x[13];
   out_6426463083718475411[14] = delta_x[14] + nom_x[14];
   out_6426463083718475411[15] = delta_x[15] + nom_x[15];
   out_6426463083718475411[16] = delta_x[16] + nom_x[16];
   out_6426463083718475411[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4764126571249993926) {
   out_4764126571249993926[0] = -nom_x[0] + true_x[0];
   out_4764126571249993926[1] = -nom_x[1] + true_x[1];
   out_4764126571249993926[2] = -nom_x[2] + true_x[2];
   out_4764126571249993926[3] = -nom_x[3] + true_x[3];
   out_4764126571249993926[4] = -nom_x[4] + true_x[4];
   out_4764126571249993926[5] = -nom_x[5] + true_x[5];
   out_4764126571249993926[6] = -nom_x[6] + true_x[6];
   out_4764126571249993926[7] = -nom_x[7] + true_x[7];
   out_4764126571249993926[8] = -nom_x[8] + true_x[8];
   out_4764126571249993926[9] = -nom_x[9] + true_x[9];
   out_4764126571249993926[10] = -nom_x[10] + true_x[10];
   out_4764126571249993926[11] = -nom_x[11] + true_x[11];
   out_4764126571249993926[12] = -nom_x[12] + true_x[12];
   out_4764126571249993926[13] = -nom_x[13] + true_x[13];
   out_4764126571249993926[14] = -nom_x[14] + true_x[14];
   out_4764126571249993926[15] = -nom_x[15] + true_x[15];
   out_4764126571249993926[16] = -nom_x[16] + true_x[16];
   out_4764126571249993926[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_8662521706469208865) {
   out_8662521706469208865[0] = 1.0;
   out_8662521706469208865[1] = 0.0;
   out_8662521706469208865[2] = 0.0;
   out_8662521706469208865[3] = 0.0;
   out_8662521706469208865[4] = 0.0;
   out_8662521706469208865[5] = 0.0;
   out_8662521706469208865[6] = 0.0;
   out_8662521706469208865[7] = 0.0;
   out_8662521706469208865[8] = 0.0;
   out_8662521706469208865[9] = 0.0;
   out_8662521706469208865[10] = 0.0;
   out_8662521706469208865[11] = 0.0;
   out_8662521706469208865[12] = 0.0;
   out_8662521706469208865[13] = 0.0;
   out_8662521706469208865[14] = 0.0;
   out_8662521706469208865[15] = 0.0;
   out_8662521706469208865[16] = 0.0;
   out_8662521706469208865[17] = 0.0;
   out_8662521706469208865[18] = 0.0;
   out_8662521706469208865[19] = 1.0;
   out_8662521706469208865[20] = 0.0;
   out_8662521706469208865[21] = 0.0;
   out_8662521706469208865[22] = 0.0;
   out_8662521706469208865[23] = 0.0;
   out_8662521706469208865[24] = 0.0;
   out_8662521706469208865[25] = 0.0;
   out_8662521706469208865[26] = 0.0;
   out_8662521706469208865[27] = 0.0;
   out_8662521706469208865[28] = 0.0;
   out_8662521706469208865[29] = 0.0;
   out_8662521706469208865[30] = 0.0;
   out_8662521706469208865[31] = 0.0;
   out_8662521706469208865[32] = 0.0;
   out_8662521706469208865[33] = 0.0;
   out_8662521706469208865[34] = 0.0;
   out_8662521706469208865[35] = 0.0;
   out_8662521706469208865[36] = 0.0;
   out_8662521706469208865[37] = 0.0;
   out_8662521706469208865[38] = 1.0;
   out_8662521706469208865[39] = 0.0;
   out_8662521706469208865[40] = 0.0;
   out_8662521706469208865[41] = 0.0;
   out_8662521706469208865[42] = 0.0;
   out_8662521706469208865[43] = 0.0;
   out_8662521706469208865[44] = 0.0;
   out_8662521706469208865[45] = 0.0;
   out_8662521706469208865[46] = 0.0;
   out_8662521706469208865[47] = 0.0;
   out_8662521706469208865[48] = 0.0;
   out_8662521706469208865[49] = 0.0;
   out_8662521706469208865[50] = 0.0;
   out_8662521706469208865[51] = 0.0;
   out_8662521706469208865[52] = 0.0;
   out_8662521706469208865[53] = 0.0;
   out_8662521706469208865[54] = 0.0;
   out_8662521706469208865[55] = 0.0;
   out_8662521706469208865[56] = 0.0;
   out_8662521706469208865[57] = 1.0;
   out_8662521706469208865[58] = 0.0;
   out_8662521706469208865[59] = 0.0;
   out_8662521706469208865[60] = 0.0;
   out_8662521706469208865[61] = 0.0;
   out_8662521706469208865[62] = 0.0;
   out_8662521706469208865[63] = 0.0;
   out_8662521706469208865[64] = 0.0;
   out_8662521706469208865[65] = 0.0;
   out_8662521706469208865[66] = 0.0;
   out_8662521706469208865[67] = 0.0;
   out_8662521706469208865[68] = 0.0;
   out_8662521706469208865[69] = 0.0;
   out_8662521706469208865[70] = 0.0;
   out_8662521706469208865[71] = 0.0;
   out_8662521706469208865[72] = 0.0;
   out_8662521706469208865[73] = 0.0;
   out_8662521706469208865[74] = 0.0;
   out_8662521706469208865[75] = 0.0;
   out_8662521706469208865[76] = 1.0;
   out_8662521706469208865[77] = 0.0;
   out_8662521706469208865[78] = 0.0;
   out_8662521706469208865[79] = 0.0;
   out_8662521706469208865[80] = 0.0;
   out_8662521706469208865[81] = 0.0;
   out_8662521706469208865[82] = 0.0;
   out_8662521706469208865[83] = 0.0;
   out_8662521706469208865[84] = 0.0;
   out_8662521706469208865[85] = 0.0;
   out_8662521706469208865[86] = 0.0;
   out_8662521706469208865[87] = 0.0;
   out_8662521706469208865[88] = 0.0;
   out_8662521706469208865[89] = 0.0;
   out_8662521706469208865[90] = 0.0;
   out_8662521706469208865[91] = 0.0;
   out_8662521706469208865[92] = 0.0;
   out_8662521706469208865[93] = 0.0;
   out_8662521706469208865[94] = 0.0;
   out_8662521706469208865[95] = 1.0;
   out_8662521706469208865[96] = 0.0;
   out_8662521706469208865[97] = 0.0;
   out_8662521706469208865[98] = 0.0;
   out_8662521706469208865[99] = 0.0;
   out_8662521706469208865[100] = 0.0;
   out_8662521706469208865[101] = 0.0;
   out_8662521706469208865[102] = 0.0;
   out_8662521706469208865[103] = 0.0;
   out_8662521706469208865[104] = 0.0;
   out_8662521706469208865[105] = 0.0;
   out_8662521706469208865[106] = 0.0;
   out_8662521706469208865[107] = 0.0;
   out_8662521706469208865[108] = 0.0;
   out_8662521706469208865[109] = 0.0;
   out_8662521706469208865[110] = 0.0;
   out_8662521706469208865[111] = 0.0;
   out_8662521706469208865[112] = 0.0;
   out_8662521706469208865[113] = 0.0;
   out_8662521706469208865[114] = 1.0;
   out_8662521706469208865[115] = 0.0;
   out_8662521706469208865[116] = 0.0;
   out_8662521706469208865[117] = 0.0;
   out_8662521706469208865[118] = 0.0;
   out_8662521706469208865[119] = 0.0;
   out_8662521706469208865[120] = 0.0;
   out_8662521706469208865[121] = 0.0;
   out_8662521706469208865[122] = 0.0;
   out_8662521706469208865[123] = 0.0;
   out_8662521706469208865[124] = 0.0;
   out_8662521706469208865[125] = 0.0;
   out_8662521706469208865[126] = 0.0;
   out_8662521706469208865[127] = 0.0;
   out_8662521706469208865[128] = 0.0;
   out_8662521706469208865[129] = 0.0;
   out_8662521706469208865[130] = 0.0;
   out_8662521706469208865[131] = 0.0;
   out_8662521706469208865[132] = 0.0;
   out_8662521706469208865[133] = 1.0;
   out_8662521706469208865[134] = 0.0;
   out_8662521706469208865[135] = 0.0;
   out_8662521706469208865[136] = 0.0;
   out_8662521706469208865[137] = 0.0;
   out_8662521706469208865[138] = 0.0;
   out_8662521706469208865[139] = 0.0;
   out_8662521706469208865[140] = 0.0;
   out_8662521706469208865[141] = 0.0;
   out_8662521706469208865[142] = 0.0;
   out_8662521706469208865[143] = 0.0;
   out_8662521706469208865[144] = 0.0;
   out_8662521706469208865[145] = 0.0;
   out_8662521706469208865[146] = 0.0;
   out_8662521706469208865[147] = 0.0;
   out_8662521706469208865[148] = 0.0;
   out_8662521706469208865[149] = 0.0;
   out_8662521706469208865[150] = 0.0;
   out_8662521706469208865[151] = 0.0;
   out_8662521706469208865[152] = 1.0;
   out_8662521706469208865[153] = 0.0;
   out_8662521706469208865[154] = 0.0;
   out_8662521706469208865[155] = 0.0;
   out_8662521706469208865[156] = 0.0;
   out_8662521706469208865[157] = 0.0;
   out_8662521706469208865[158] = 0.0;
   out_8662521706469208865[159] = 0.0;
   out_8662521706469208865[160] = 0.0;
   out_8662521706469208865[161] = 0.0;
   out_8662521706469208865[162] = 0.0;
   out_8662521706469208865[163] = 0.0;
   out_8662521706469208865[164] = 0.0;
   out_8662521706469208865[165] = 0.0;
   out_8662521706469208865[166] = 0.0;
   out_8662521706469208865[167] = 0.0;
   out_8662521706469208865[168] = 0.0;
   out_8662521706469208865[169] = 0.0;
   out_8662521706469208865[170] = 0.0;
   out_8662521706469208865[171] = 1.0;
   out_8662521706469208865[172] = 0.0;
   out_8662521706469208865[173] = 0.0;
   out_8662521706469208865[174] = 0.0;
   out_8662521706469208865[175] = 0.0;
   out_8662521706469208865[176] = 0.0;
   out_8662521706469208865[177] = 0.0;
   out_8662521706469208865[178] = 0.0;
   out_8662521706469208865[179] = 0.0;
   out_8662521706469208865[180] = 0.0;
   out_8662521706469208865[181] = 0.0;
   out_8662521706469208865[182] = 0.0;
   out_8662521706469208865[183] = 0.0;
   out_8662521706469208865[184] = 0.0;
   out_8662521706469208865[185] = 0.0;
   out_8662521706469208865[186] = 0.0;
   out_8662521706469208865[187] = 0.0;
   out_8662521706469208865[188] = 0.0;
   out_8662521706469208865[189] = 0.0;
   out_8662521706469208865[190] = 1.0;
   out_8662521706469208865[191] = 0.0;
   out_8662521706469208865[192] = 0.0;
   out_8662521706469208865[193] = 0.0;
   out_8662521706469208865[194] = 0.0;
   out_8662521706469208865[195] = 0.0;
   out_8662521706469208865[196] = 0.0;
   out_8662521706469208865[197] = 0.0;
   out_8662521706469208865[198] = 0.0;
   out_8662521706469208865[199] = 0.0;
   out_8662521706469208865[200] = 0.0;
   out_8662521706469208865[201] = 0.0;
   out_8662521706469208865[202] = 0.0;
   out_8662521706469208865[203] = 0.0;
   out_8662521706469208865[204] = 0.0;
   out_8662521706469208865[205] = 0.0;
   out_8662521706469208865[206] = 0.0;
   out_8662521706469208865[207] = 0.0;
   out_8662521706469208865[208] = 0.0;
   out_8662521706469208865[209] = 1.0;
   out_8662521706469208865[210] = 0.0;
   out_8662521706469208865[211] = 0.0;
   out_8662521706469208865[212] = 0.0;
   out_8662521706469208865[213] = 0.0;
   out_8662521706469208865[214] = 0.0;
   out_8662521706469208865[215] = 0.0;
   out_8662521706469208865[216] = 0.0;
   out_8662521706469208865[217] = 0.0;
   out_8662521706469208865[218] = 0.0;
   out_8662521706469208865[219] = 0.0;
   out_8662521706469208865[220] = 0.0;
   out_8662521706469208865[221] = 0.0;
   out_8662521706469208865[222] = 0.0;
   out_8662521706469208865[223] = 0.0;
   out_8662521706469208865[224] = 0.0;
   out_8662521706469208865[225] = 0.0;
   out_8662521706469208865[226] = 0.0;
   out_8662521706469208865[227] = 0.0;
   out_8662521706469208865[228] = 1.0;
   out_8662521706469208865[229] = 0.0;
   out_8662521706469208865[230] = 0.0;
   out_8662521706469208865[231] = 0.0;
   out_8662521706469208865[232] = 0.0;
   out_8662521706469208865[233] = 0.0;
   out_8662521706469208865[234] = 0.0;
   out_8662521706469208865[235] = 0.0;
   out_8662521706469208865[236] = 0.0;
   out_8662521706469208865[237] = 0.0;
   out_8662521706469208865[238] = 0.0;
   out_8662521706469208865[239] = 0.0;
   out_8662521706469208865[240] = 0.0;
   out_8662521706469208865[241] = 0.0;
   out_8662521706469208865[242] = 0.0;
   out_8662521706469208865[243] = 0.0;
   out_8662521706469208865[244] = 0.0;
   out_8662521706469208865[245] = 0.0;
   out_8662521706469208865[246] = 0.0;
   out_8662521706469208865[247] = 1.0;
   out_8662521706469208865[248] = 0.0;
   out_8662521706469208865[249] = 0.0;
   out_8662521706469208865[250] = 0.0;
   out_8662521706469208865[251] = 0.0;
   out_8662521706469208865[252] = 0.0;
   out_8662521706469208865[253] = 0.0;
   out_8662521706469208865[254] = 0.0;
   out_8662521706469208865[255] = 0.0;
   out_8662521706469208865[256] = 0.0;
   out_8662521706469208865[257] = 0.0;
   out_8662521706469208865[258] = 0.0;
   out_8662521706469208865[259] = 0.0;
   out_8662521706469208865[260] = 0.0;
   out_8662521706469208865[261] = 0.0;
   out_8662521706469208865[262] = 0.0;
   out_8662521706469208865[263] = 0.0;
   out_8662521706469208865[264] = 0.0;
   out_8662521706469208865[265] = 0.0;
   out_8662521706469208865[266] = 1.0;
   out_8662521706469208865[267] = 0.0;
   out_8662521706469208865[268] = 0.0;
   out_8662521706469208865[269] = 0.0;
   out_8662521706469208865[270] = 0.0;
   out_8662521706469208865[271] = 0.0;
   out_8662521706469208865[272] = 0.0;
   out_8662521706469208865[273] = 0.0;
   out_8662521706469208865[274] = 0.0;
   out_8662521706469208865[275] = 0.0;
   out_8662521706469208865[276] = 0.0;
   out_8662521706469208865[277] = 0.0;
   out_8662521706469208865[278] = 0.0;
   out_8662521706469208865[279] = 0.0;
   out_8662521706469208865[280] = 0.0;
   out_8662521706469208865[281] = 0.0;
   out_8662521706469208865[282] = 0.0;
   out_8662521706469208865[283] = 0.0;
   out_8662521706469208865[284] = 0.0;
   out_8662521706469208865[285] = 1.0;
   out_8662521706469208865[286] = 0.0;
   out_8662521706469208865[287] = 0.0;
   out_8662521706469208865[288] = 0.0;
   out_8662521706469208865[289] = 0.0;
   out_8662521706469208865[290] = 0.0;
   out_8662521706469208865[291] = 0.0;
   out_8662521706469208865[292] = 0.0;
   out_8662521706469208865[293] = 0.0;
   out_8662521706469208865[294] = 0.0;
   out_8662521706469208865[295] = 0.0;
   out_8662521706469208865[296] = 0.0;
   out_8662521706469208865[297] = 0.0;
   out_8662521706469208865[298] = 0.0;
   out_8662521706469208865[299] = 0.0;
   out_8662521706469208865[300] = 0.0;
   out_8662521706469208865[301] = 0.0;
   out_8662521706469208865[302] = 0.0;
   out_8662521706469208865[303] = 0.0;
   out_8662521706469208865[304] = 1.0;
   out_8662521706469208865[305] = 0.0;
   out_8662521706469208865[306] = 0.0;
   out_8662521706469208865[307] = 0.0;
   out_8662521706469208865[308] = 0.0;
   out_8662521706469208865[309] = 0.0;
   out_8662521706469208865[310] = 0.0;
   out_8662521706469208865[311] = 0.0;
   out_8662521706469208865[312] = 0.0;
   out_8662521706469208865[313] = 0.0;
   out_8662521706469208865[314] = 0.0;
   out_8662521706469208865[315] = 0.0;
   out_8662521706469208865[316] = 0.0;
   out_8662521706469208865[317] = 0.0;
   out_8662521706469208865[318] = 0.0;
   out_8662521706469208865[319] = 0.0;
   out_8662521706469208865[320] = 0.0;
   out_8662521706469208865[321] = 0.0;
   out_8662521706469208865[322] = 0.0;
   out_8662521706469208865[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_6320764885835602100) {
   out_6320764885835602100[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_6320764885835602100[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_6320764885835602100[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_6320764885835602100[3] = dt*state[12] + state[3];
   out_6320764885835602100[4] = dt*state[13] + state[4];
   out_6320764885835602100[5] = dt*state[14] + state[5];
   out_6320764885835602100[6] = state[6];
   out_6320764885835602100[7] = state[7];
   out_6320764885835602100[8] = state[8];
   out_6320764885835602100[9] = state[9];
   out_6320764885835602100[10] = state[10];
   out_6320764885835602100[11] = state[11];
   out_6320764885835602100[12] = state[12];
   out_6320764885835602100[13] = state[13];
   out_6320764885835602100[14] = state[14];
   out_6320764885835602100[15] = state[15];
   out_6320764885835602100[16] = state[16];
   out_6320764885835602100[17] = state[17];
}
void F_fun(double *state, double dt, double *out_183906200626629674) {
   out_183906200626629674[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_183906200626629674[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_183906200626629674[2] = 0;
   out_183906200626629674[3] = 0;
   out_183906200626629674[4] = 0;
   out_183906200626629674[5] = 0;
   out_183906200626629674[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_183906200626629674[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_183906200626629674[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_183906200626629674[9] = 0;
   out_183906200626629674[10] = 0;
   out_183906200626629674[11] = 0;
   out_183906200626629674[12] = 0;
   out_183906200626629674[13] = 0;
   out_183906200626629674[14] = 0;
   out_183906200626629674[15] = 0;
   out_183906200626629674[16] = 0;
   out_183906200626629674[17] = 0;
   out_183906200626629674[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_183906200626629674[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_183906200626629674[20] = 0;
   out_183906200626629674[21] = 0;
   out_183906200626629674[22] = 0;
   out_183906200626629674[23] = 0;
   out_183906200626629674[24] = 0;
   out_183906200626629674[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_183906200626629674[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_183906200626629674[27] = 0;
   out_183906200626629674[28] = 0;
   out_183906200626629674[29] = 0;
   out_183906200626629674[30] = 0;
   out_183906200626629674[31] = 0;
   out_183906200626629674[32] = 0;
   out_183906200626629674[33] = 0;
   out_183906200626629674[34] = 0;
   out_183906200626629674[35] = 0;
   out_183906200626629674[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_183906200626629674[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_183906200626629674[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_183906200626629674[39] = 0;
   out_183906200626629674[40] = 0;
   out_183906200626629674[41] = 0;
   out_183906200626629674[42] = 0;
   out_183906200626629674[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_183906200626629674[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_183906200626629674[45] = 0;
   out_183906200626629674[46] = 0;
   out_183906200626629674[47] = 0;
   out_183906200626629674[48] = 0;
   out_183906200626629674[49] = 0;
   out_183906200626629674[50] = 0;
   out_183906200626629674[51] = 0;
   out_183906200626629674[52] = 0;
   out_183906200626629674[53] = 0;
   out_183906200626629674[54] = 0;
   out_183906200626629674[55] = 0;
   out_183906200626629674[56] = 0;
   out_183906200626629674[57] = 1;
   out_183906200626629674[58] = 0;
   out_183906200626629674[59] = 0;
   out_183906200626629674[60] = 0;
   out_183906200626629674[61] = 0;
   out_183906200626629674[62] = 0;
   out_183906200626629674[63] = 0;
   out_183906200626629674[64] = 0;
   out_183906200626629674[65] = 0;
   out_183906200626629674[66] = dt;
   out_183906200626629674[67] = 0;
   out_183906200626629674[68] = 0;
   out_183906200626629674[69] = 0;
   out_183906200626629674[70] = 0;
   out_183906200626629674[71] = 0;
   out_183906200626629674[72] = 0;
   out_183906200626629674[73] = 0;
   out_183906200626629674[74] = 0;
   out_183906200626629674[75] = 0;
   out_183906200626629674[76] = 1;
   out_183906200626629674[77] = 0;
   out_183906200626629674[78] = 0;
   out_183906200626629674[79] = 0;
   out_183906200626629674[80] = 0;
   out_183906200626629674[81] = 0;
   out_183906200626629674[82] = 0;
   out_183906200626629674[83] = 0;
   out_183906200626629674[84] = 0;
   out_183906200626629674[85] = dt;
   out_183906200626629674[86] = 0;
   out_183906200626629674[87] = 0;
   out_183906200626629674[88] = 0;
   out_183906200626629674[89] = 0;
   out_183906200626629674[90] = 0;
   out_183906200626629674[91] = 0;
   out_183906200626629674[92] = 0;
   out_183906200626629674[93] = 0;
   out_183906200626629674[94] = 0;
   out_183906200626629674[95] = 1;
   out_183906200626629674[96] = 0;
   out_183906200626629674[97] = 0;
   out_183906200626629674[98] = 0;
   out_183906200626629674[99] = 0;
   out_183906200626629674[100] = 0;
   out_183906200626629674[101] = 0;
   out_183906200626629674[102] = 0;
   out_183906200626629674[103] = 0;
   out_183906200626629674[104] = dt;
   out_183906200626629674[105] = 0;
   out_183906200626629674[106] = 0;
   out_183906200626629674[107] = 0;
   out_183906200626629674[108] = 0;
   out_183906200626629674[109] = 0;
   out_183906200626629674[110] = 0;
   out_183906200626629674[111] = 0;
   out_183906200626629674[112] = 0;
   out_183906200626629674[113] = 0;
   out_183906200626629674[114] = 1;
   out_183906200626629674[115] = 0;
   out_183906200626629674[116] = 0;
   out_183906200626629674[117] = 0;
   out_183906200626629674[118] = 0;
   out_183906200626629674[119] = 0;
   out_183906200626629674[120] = 0;
   out_183906200626629674[121] = 0;
   out_183906200626629674[122] = 0;
   out_183906200626629674[123] = 0;
   out_183906200626629674[124] = 0;
   out_183906200626629674[125] = 0;
   out_183906200626629674[126] = 0;
   out_183906200626629674[127] = 0;
   out_183906200626629674[128] = 0;
   out_183906200626629674[129] = 0;
   out_183906200626629674[130] = 0;
   out_183906200626629674[131] = 0;
   out_183906200626629674[132] = 0;
   out_183906200626629674[133] = 1;
   out_183906200626629674[134] = 0;
   out_183906200626629674[135] = 0;
   out_183906200626629674[136] = 0;
   out_183906200626629674[137] = 0;
   out_183906200626629674[138] = 0;
   out_183906200626629674[139] = 0;
   out_183906200626629674[140] = 0;
   out_183906200626629674[141] = 0;
   out_183906200626629674[142] = 0;
   out_183906200626629674[143] = 0;
   out_183906200626629674[144] = 0;
   out_183906200626629674[145] = 0;
   out_183906200626629674[146] = 0;
   out_183906200626629674[147] = 0;
   out_183906200626629674[148] = 0;
   out_183906200626629674[149] = 0;
   out_183906200626629674[150] = 0;
   out_183906200626629674[151] = 0;
   out_183906200626629674[152] = 1;
   out_183906200626629674[153] = 0;
   out_183906200626629674[154] = 0;
   out_183906200626629674[155] = 0;
   out_183906200626629674[156] = 0;
   out_183906200626629674[157] = 0;
   out_183906200626629674[158] = 0;
   out_183906200626629674[159] = 0;
   out_183906200626629674[160] = 0;
   out_183906200626629674[161] = 0;
   out_183906200626629674[162] = 0;
   out_183906200626629674[163] = 0;
   out_183906200626629674[164] = 0;
   out_183906200626629674[165] = 0;
   out_183906200626629674[166] = 0;
   out_183906200626629674[167] = 0;
   out_183906200626629674[168] = 0;
   out_183906200626629674[169] = 0;
   out_183906200626629674[170] = 0;
   out_183906200626629674[171] = 1;
   out_183906200626629674[172] = 0;
   out_183906200626629674[173] = 0;
   out_183906200626629674[174] = 0;
   out_183906200626629674[175] = 0;
   out_183906200626629674[176] = 0;
   out_183906200626629674[177] = 0;
   out_183906200626629674[178] = 0;
   out_183906200626629674[179] = 0;
   out_183906200626629674[180] = 0;
   out_183906200626629674[181] = 0;
   out_183906200626629674[182] = 0;
   out_183906200626629674[183] = 0;
   out_183906200626629674[184] = 0;
   out_183906200626629674[185] = 0;
   out_183906200626629674[186] = 0;
   out_183906200626629674[187] = 0;
   out_183906200626629674[188] = 0;
   out_183906200626629674[189] = 0;
   out_183906200626629674[190] = 1;
   out_183906200626629674[191] = 0;
   out_183906200626629674[192] = 0;
   out_183906200626629674[193] = 0;
   out_183906200626629674[194] = 0;
   out_183906200626629674[195] = 0;
   out_183906200626629674[196] = 0;
   out_183906200626629674[197] = 0;
   out_183906200626629674[198] = 0;
   out_183906200626629674[199] = 0;
   out_183906200626629674[200] = 0;
   out_183906200626629674[201] = 0;
   out_183906200626629674[202] = 0;
   out_183906200626629674[203] = 0;
   out_183906200626629674[204] = 0;
   out_183906200626629674[205] = 0;
   out_183906200626629674[206] = 0;
   out_183906200626629674[207] = 0;
   out_183906200626629674[208] = 0;
   out_183906200626629674[209] = 1;
   out_183906200626629674[210] = 0;
   out_183906200626629674[211] = 0;
   out_183906200626629674[212] = 0;
   out_183906200626629674[213] = 0;
   out_183906200626629674[214] = 0;
   out_183906200626629674[215] = 0;
   out_183906200626629674[216] = 0;
   out_183906200626629674[217] = 0;
   out_183906200626629674[218] = 0;
   out_183906200626629674[219] = 0;
   out_183906200626629674[220] = 0;
   out_183906200626629674[221] = 0;
   out_183906200626629674[222] = 0;
   out_183906200626629674[223] = 0;
   out_183906200626629674[224] = 0;
   out_183906200626629674[225] = 0;
   out_183906200626629674[226] = 0;
   out_183906200626629674[227] = 0;
   out_183906200626629674[228] = 1;
   out_183906200626629674[229] = 0;
   out_183906200626629674[230] = 0;
   out_183906200626629674[231] = 0;
   out_183906200626629674[232] = 0;
   out_183906200626629674[233] = 0;
   out_183906200626629674[234] = 0;
   out_183906200626629674[235] = 0;
   out_183906200626629674[236] = 0;
   out_183906200626629674[237] = 0;
   out_183906200626629674[238] = 0;
   out_183906200626629674[239] = 0;
   out_183906200626629674[240] = 0;
   out_183906200626629674[241] = 0;
   out_183906200626629674[242] = 0;
   out_183906200626629674[243] = 0;
   out_183906200626629674[244] = 0;
   out_183906200626629674[245] = 0;
   out_183906200626629674[246] = 0;
   out_183906200626629674[247] = 1;
   out_183906200626629674[248] = 0;
   out_183906200626629674[249] = 0;
   out_183906200626629674[250] = 0;
   out_183906200626629674[251] = 0;
   out_183906200626629674[252] = 0;
   out_183906200626629674[253] = 0;
   out_183906200626629674[254] = 0;
   out_183906200626629674[255] = 0;
   out_183906200626629674[256] = 0;
   out_183906200626629674[257] = 0;
   out_183906200626629674[258] = 0;
   out_183906200626629674[259] = 0;
   out_183906200626629674[260] = 0;
   out_183906200626629674[261] = 0;
   out_183906200626629674[262] = 0;
   out_183906200626629674[263] = 0;
   out_183906200626629674[264] = 0;
   out_183906200626629674[265] = 0;
   out_183906200626629674[266] = 1;
   out_183906200626629674[267] = 0;
   out_183906200626629674[268] = 0;
   out_183906200626629674[269] = 0;
   out_183906200626629674[270] = 0;
   out_183906200626629674[271] = 0;
   out_183906200626629674[272] = 0;
   out_183906200626629674[273] = 0;
   out_183906200626629674[274] = 0;
   out_183906200626629674[275] = 0;
   out_183906200626629674[276] = 0;
   out_183906200626629674[277] = 0;
   out_183906200626629674[278] = 0;
   out_183906200626629674[279] = 0;
   out_183906200626629674[280] = 0;
   out_183906200626629674[281] = 0;
   out_183906200626629674[282] = 0;
   out_183906200626629674[283] = 0;
   out_183906200626629674[284] = 0;
   out_183906200626629674[285] = 1;
   out_183906200626629674[286] = 0;
   out_183906200626629674[287] = 0;
   out_183906200626629674[288] = 0;
   out_183906200626629674[289] = 0;
   out_183906200626629674[290] = 0;
   out_183906200626629674[291] = 0;
   out_183906200626629674[292] = 0;
   out_183906200626629674[293] = 0;
   out_183906200626629674[294] = 0;
   out_183906200626629674[295] = 0;
   out_183906200626629674[296] = 0;
   out_183906200626629674[297] = 0;
   out_183906200626629674[298] = 0;
   out_183906200626629674[299] = 0;
   out_183906200626629674[300] = 0;
   out_183906200626629674[301] = 0;
   out_183906200626629674[302] = 0;
   out_183906200626629674[303] = 0;
   out_183906200626629674[304] = 1;
   out_183906200626629674[305] = 0;
   out_183906200626629674[306] = 0;
   out_183906200626629674[307] = 0;
   out_183906200626629674[308] = 0;
   out_183906200626629674[309] = 0;
   out_183906200626629674[310] = 0;
   out_183906200626629674[311] = 0;
   out_183906200626629674[312] = 0;
   out_183906200626629674[313] = 0;
   out_183906200626629674[314] = 0;
   out_183906200626629674[315] = 0;
   out_183906200626629674[316] = 0;
   out_183906200626629674[317] = 0;
   out_183906200626629674[318] = 0;
   out_183906200626629674[319] = 0;
   out_183906200626629674[320] = 0;
   out_183906200626629674[321] = 0;
   out_183906200626629674[322] = 0;
   out_183906200626629674[323] = 1;
}
void h_4(double *state, double *unused, double *out_6439855913412289352) {
   out_6439855913412289352[0] = state[6] + state[9];
   out_6439855913412289352[1] = state[7] + state[10];
   out_6439855913412289352[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_281839959588612477) {
   out_281839959588612477[0] = 0;
   out_281839959588612477[1] = 0;
   out_281839959588612477[2] = 0;
   out_281839959588612477[3] = 0;
   out_281839959588612477[4] = 0;
   out_281839959588612477[5] = 0;
   out_281839959588612477[6] = 1;
   out_281839959588612477[7] = 0;
   out_281839959588612477[8] = 0;
   out_281839959588612477[9] = 1;
   out_281839959588612477[10] = 0;
   out_281839959588612477[11] = 0;
   out_281839959588612477[12] = 0;
   out_281839959588612477[13] = 0;
   out_281839959588612477[14] = 0;
   out_281839959588612477[15] = 0;
   out_281839959588612477[16] = 0;
   out_281839959588612477[17] = 0;
   out_281839959588612477[18] = 0;
   out_281839959588612477[19] = 0;
   out_281839959588612477[20] = 0;
   out_281839959588612477[21] = 0;
   out_281839959588612477[22] = 0;
   out_281839959588612477[23] = 0;
   out_281839959588612477[24] = 0;
   out_281839959588612477[25] = 1;
   out_281839959588612477[26] = 0;
   out_281839959588612477[27] = 0;
   out_281839959588612477[28] = 1;
   out_281839959588612477[29] = 0;
   out_281839959588612477[30] = 0;
   out_281839959588612477[31] = 0;
   out_281839959588612477[32] = 0;
   out_281839959588612477[33] = 0;
   out_281839959588612477[34] = 0;
   out_281839959588612477[35] = 0;
   out_281839959588612477[36] = 0;
   out_281839959588612477[37] = 0;
   out_281839959588612477[38] = 0;
   out_281839959588612477[39] = 0;
   out_281839959588612477[40] = 0;
   out_281839959588612477[41] = 0;
   out_281839959588612477[42] = 0;
   out_281839959588612477[43] = 0;
   out_281839959588612477[44] = 1;
   out_281839959588612477[45] = 0;
   out_281839959588612477[46] = 0;
   out_281839959588612477[47] = 1;
   out_281839959588612477[48] = 0;
   out_281839959588612477[49] = 0;
   out_281839959588612477[50] = 0;
   out_281839959588612477[51] = 0;
   out_281839959588612477[52] = 0;
   out_281839959588612477[53] = 0;
}
void h_10(double *state, double *unused, double *out_2745125714744841377) {
   out_2745125714744841377[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_2745125714744841377[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_2745125714744841377[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_8171255494229460813) {
   out_8171255494229460813[0] = 0;
   out_8171255494229460813[1] = 9.8100000000000005*cos(state[1]);
   out_8171255494229460813[2] = 0;
   out_8171255494229460813[3] = 0;
   out_8171255494229460813[4] = -state[8];
   out_8171255494229460813[5] = state[7];
   out_8171255494229460813[6] = 0;
   out_8171255494229460813[7] = state[5];
   out_8171255494229460813[8] = -state[4];
   out_8171255494229460813[9] = 0;
   out_8171255494229460813[10] = 0;
   out_8171255494229460813[11] = 0;
   out_8171255494229460813[12] = 1;
   out_8171255494229460813[13] = 0;
   out_8171255494229460813[14] = 0;
   out_8171255494229460813[15] = 1;
   out_8171255494229460813[16] = 0;
   out_8171255494229460813[17] = 0;
   out_8171255494229460813[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_8171255494229460813[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_8171255494229460813[20] = 0;
   out_8171255494229460813[21] = state[8];
   out_8171255494229460813[22] = 0;
   out_8171255494229460813[23] = -state[6];
   out_8171255494229460813[24] = -state[5];
   out_8171255494229460813[25] = 0;
   out_8171255494229460813[26] = state[3];
   out_8171255494229460813[27] = 0;
   out_8171255494229460813[28] = 0;
   out_8171255494229460813[29] = 0;
   out_8171255494229460813[30] = 0;
   out_8171255494229460813[31] = 1;
   out_8171255494229460813[32] = 0;
   out_8171255494229460813[33] = 0;
   out_8171255494229460813[34] = 1;
   out_8171255494229460813[35] = 0;
   out_8171255494229460813[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_8171255494229460813[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_8171255494229460813[38] = 0;
   out_8171255494229460813[39] = -state[7];
   out_8171255494229460813[40] = state[6];
   out_8171255494229460813[41] = 0;
   out_8171255494229460813[42] = state[4];
   out_8171255494229460813[43] = -state[3];
   out_8171255494229460813[44] = 0;
   out_8171255494229460813[45] = 0;
   out_8171255494229460813[46] = 0;
   out_8171255494229460813[47] = 0;
   out_8171255494229460813[48] = 0;
   out_8171255494229460813[49] = 0;
   out_8171255494229460813[50] = 1;
   out_8171255494229460813[51] = 0;
   out_8171255494229460813[52] = 0;
   out_8171255494229460813[53] = 1;
}
void h_13(double *state, double *unused, double *out_169499262075989786) {
   out_169499262075989786[0] = state[3];
   out_169499262075989786[1] = state[4];
   out_169499262075989786[2] = state[5];
}
void H_13(double *state, double *unused, double *out_2930433865743720324) {
   out_2930433865743720324[0] = 0;
   out_2930433865743720324[1] = 0;
   out_2930433865743720324[2] = 0;
   out_2930433865743720324[3] = 1;
   out_2930433865743720324[4] = 0;
   out_2930433865743720324[5] = 0;
   out_2930433865743720324[6] = 0;
   out_2930433865743720324[7] = 0;
   out_2930433865743720324[8] = 0;
   out_2930433865743720324[9] = 0;
   out_2930433865743720324[10] = 0;
   out_2930433865743720324[11] = 0;
   out_2930433865743720324[12] = 0;
   out_2930433865743720324[13] = 0;
   out_2930433865743720324[14] = 0;
   out_2930433865743720324[15] = 0;
   out_2930433865743720324[16] = 0;
   out_2930433865743720324[17] = 0;
   out_2930433865743720324[18] = 0;
   out_2930433865743720324[19] = 0;
   out_2930433865743720324[20] = 0;
   out_2930433865743720324[21] = 0;
   out_2930433865743720324[22] = 1;
   out_2930433865743720324[23] = 0;
   out_2930433865743720324[24] = 0;
   out_2930433865743720324[25] = 0;
   out_2930433865743720324[26] = 0;
   out_2930433865743720324[27] = 0;
   out_2930433865743720324[28] = 0;
   out_2930433865743720324[29] = 0;
   out_2930433865743720324[30] = 0;
   out_2930433865743720324[31] = 0;
   out_2930433865743720324[32] = 0;
   out_2930433865743720324[33] = 0;
   out_2930433865743720324[34] = 0;
   out_2930433865743720324[35] = 0;
   out_2930433865743720324[36] = 0;
   out_2930433865743720324[37] = 0;
   out_2930433865743720324[38] = 0;
   out_2930433865743720324[39] = 0;
   out_2930433865743720324[40] = 0;
   out_2930433865743720324[41] = 1;
   out_2930433865743720324[42] = 0;
   out_2930433865743720324[43] = 0;
   out_2930433865743720324[44] = 0;
   out_2930433865743720324[45] = 0;
   out_2930433865743720324[46] = 0;
   out_2930433865743720324[47] = 0;
   out_2930433865743720324[48] = 0;
   out_2930433865743720324[49] = 0;
   out_2930433865743720324[50] = 0;
   out_2930433865743720324[51] = 0;
   out_2930433865743720324[52] = 0;
   out_2930433865743720324[53] = 0;
}
void h_14(double *state, double *unused, double *out_7477722415154223541) {
   out_7477722415154223541[0] = state[6];
   out_7477722415154223541[1] = state[7];
   out_7477722415154223541[2] = state[8];
}
void H_14(double *state, double *unused, double *out_3364628391883984773) {
   out_3364628391883984773[0] = 0;
   out_3364628391883984773[1] = 0;
   out_3364628391883984773[2] = 0;
   out_3364628391883984773[3] = 0;
   out_3364628391883984773[4] = 0;
   out_3364628391883984773[5] = 0;
   out_3364628391883984773[6] = 1;
   out_3364628391883984773[7] = 0;
   out_3364628391883984773[8] = 0;
   out_3364628391883984773[9] = 0;
   out_3364628391883984773[10] = 0;
   out_3364628391883984773[11] = 0;
   out_3364628391883984773[12] = 0;
   out_3364628391883984773[13] = 0;
   out_3364628391883984773[14] = 0;
   out_3364628391883984773[15] = 0;
   out_3364628391883984773[16] = 0;
   out_3364628391883984773[17] = 0;
   out_3364628391883984773[18] = 0;
   out_3364628391883984773[19] = 0;
   out_3364628391883984773[20] = 0;
   out_3364628391883984773[21] = 0;
   out_3364628391883984773[22] = 0;
   out_3364628391883984773[23] = 0;
   out_3364628391883984773[24] = 0;
   out_3364628391883984773[25] = 1;
   out_3364628391883984773[26] = 0;
   out_3364628391883984773[27] = 0;
   out_3364628391883984773[28] = 0;
   out_3364628391883984773[29] = 0;
   out_3364628391883984773[30] = 0;
   out_3364628391883984773[31] = 0;
   out_3364628391883984773[32] = 0;
   out_3364628391883984773[33] = 0;
   out_3364628391883984773[34] = 0;
   out_3364628391883984773[35] = 0;
   out_3364628391883984773[36] = 0;
   out_3364628391883984773[37] = 0;
   out_3364628391883984773[38] = 0;
   out_3364628391883984773[39] = 0;
   out_3364628391883984773[40] = 0;
   out_3364628391883984773[41] = 0;
   out_3364628391883984773[42] = 0;
   out_3364628391883984773[43] = 0;
   out_3364628391883984773[44] = 1;
   out_3364628391883984773[45] = 0;
   out_3364628391883984773[46] = 0;
   out_3364628391883984773[47] = 0;
   out_3364628391883984773[48] = 0;
   out_3364628391883984773[49] = 0;
   out_3364628391883984773[50] = 0;
   out_3364628391883984773[51] = 0;
   out_3364628391883984773[52] = 0;
   out_3364628391883984773[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_6426463083718475411) {
  err_fun(nom_x, delta_x, out_6426463083718475411);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4764126571249993926) {
  inv_err_fun(nom_x, true_x, out_4764126571249993926);
}
void pose_H_mod_fun(double *state, double *out_8662521706469208865) {
  H_mod_fun(state, out_8662521706469208865);
}
void pose_f_fun(double *state, double dt, double *out_6320764885835602100) {
  f_fun(state,  dt, out_6320764885835602100);
}
void pose_F_fun(double *state, double dt, double *out_183906200626629674) {
  F_fun(state,  dt, out_183906200626629674);
}
void pose_h_4(double *state, double *unused, double *out_6439855913412289352) {
  h_4(state, unused, out_6439855913412289352);
}
void pose_H_4(double *state, double *unused, double *out_281839959588612477) {
  H_4(state, unused, out_281839959588612477);
}
void pose_h_10(double *state, double *unused, double *out_2745125714744841377) {
  h_10(state, unused, out_2745125714744841377);
}
void pose_H_10(double *state, double *unused, double *out_8171255494229460813) {
  H_10(state, unused, out_8171255494229460813);
}
void pose_h_13(double *state, double *unused, double *out_169499262075989786) {
  h_13(state, unused, out_169499262075989786);
}
void pose_H_13(double *state, double *unused, double *out_2930433865743720324) {
  H_13(state, unused, out_2930433865743720324);
}
void pose_h_14(double *state, double *unused, double *out_7477722415154223541) {
  h_14(state, unused, out_7477722415154223541);
}
void pose_H_14(double *state, double *unused, double *out_3364628391883984773) {
  H_14(state, unused, out_3364628391883984773);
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
