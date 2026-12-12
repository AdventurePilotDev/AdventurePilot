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
void err_fun(double *nom_x, double *delta_x, double *out_435069173865462780) {
   out_435069173865462780[0] = delta_x[0] + nom_x[0];
   out_435069173865462780[1] = delta_x[1] + nom_x[1];
   out_435069173865462780[2] = delta_x[2] + nom_x[2];
   out_435069173865462780[3] = delta_x[3] + nom_x[3];
   out_435069173865462780[4] = delta_x[4] + nom_x[4];
   out_435069173865462780[5] = delta_x[5] + nom_x[5];
   out_435069173865462780[6] = delta_x[6] + nom_x[6];
   out_435069173865462780[7] = delta_x[7] + nom_x[7];
   out_435069173865462780[8] = delta_x[8] + nom_x[8];
   out_435069173865462780[9] = delta_x[9] + nom_x[9];
   out_435069173865462780[10] = delta_x[10] + nom_x[10];
   out_435069173865462780[11] = delta_x[11] + nom_x[11];
   out_435069173865462780[12] = delta_x[12] + nom_x[12];
   out_435069173865462780[13] = delta_x[13] + nom_x[13];
   out_435069173865462780[14] = delta_x[14] + nom_x[14];
   out_435069173865462780[15] = delta_x[15] + nom_x[15];
   out_435069173865462780[16] = delta_x[16] + nom_x[16];
   out_435069173865462780[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7708362953470444164) {
   out_7708362953470444164[0] = -nom_x[0] + true_x[0];
   out_7708362953470444164[1] = -nom_x[1] + true_x[1];
   out_7708362953470444164[2] = -nom_x[2] + true_x[2];
   out_7708362953470444164[3] = -nom_x[3] + true_x[3];
   out_7708362953470444164[4] = -nom_x[4] + true_x[4];
   out_7708362953470444164[5] = -nom_x[5] + true_x[5];
   out_7708362953470444164[6] = -nom_x[6] + true_x[6];
   out_7708362953470444164[7] = -nom_x[7] + true_x[7];
   out_7708362953470444164[8] = -nom_x[8] + true_x[8];
   out_7708362953470444164[9] = -nom_x[9] + true_x[9];
   out_7708362953470444164[10] = -nom_x[10] + true_x[10];
   out_7708362953470444164[11] = -nom_x[11] + true_x[11];
   out_7708362953470444164[12] = -nom_x[12] + true_x[12];
   out_7708362953470444164[13] = -nom_x[13] + true_x[13];
   out_7708362953470444164[14] = -nom_x[14] + true_x[14];
   out_7708362953470444164[15] = -nom_x[15] + true_x[15];
   out_7708362953470444164[16] = -nom_x[16] + true_x[16];
   out_7708362953470444164[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_6434027006382546321) {
   out_6434027006382546321[0] = 1.0;
   out_6434027006382546321[1] = 0.0;
   out_6434027006382546321[2] = 0.0;
   out_6434027006382546321[3] = 0.0;
   out_6434027006382546321[4] = 0.0;
   out_6434027006382546321[5] = 0.0;
   out_6434027006382546321[6] = 0.0;
   out_6434027006382546321[7] = 0.0;
   out_6434027006382546321[8] = 0.0;
   out_6434027006382546321[9] = 0.0;
   out_6434027006382546321[10] = 0.0;
   out_6434027006382546321[11] = 0.0;
   out_6434027006382546321[12] = 0.0;
   out_6434027006382546321[13] = 0.0;
   out_6434027006382546321[14] = 0.0;
   out_6434027006382546321[15] = 0.0;
   out_6434027006382546321[16] = 0.0;
   out_6434027006382546321[17] = 0.0;
   out_6434027006382546321[18] = 0.0;
   out_6434027006382546321[19] = 1.0;
   out_6434027006382546321[20] = 0.0;
   out_6434027006382546321[21] = 0.0;
   out_6434027006382546321[22] = 0.0;
   out_6434027006382546321[23] = 0.0;
   out_6434027006382546321[24] = 0.0;
   out_6434027006382546321[25] = 0.0;
   out_6434027006382546321[26] = 0.0;
   out_6434027006382546321[27] = 0.0;
   out_6434027006382546321[28] = 0.0;
   out_6434027006382546321[29] = 0.0;
   out_6434027006382546321[30] = 0.0;
   out_6434027006382546321[31] = 0.0;
   out_6434027006382546321[32] = 0.0;
   out_6434027006382546321[33] = 0.0;
   out_6434027006382546321[34] = 0.0;
   out_6434027006382546321[35] = 0.0;
   out_6434027006382546321[36] = 0.0;
   out_6434027006382546321[37] = 0.0;
   out_6434027006382546321[38] = 1.0;
   out_6434027006382546321[39] = 0.0;
   out_6434027006382546321[40] = 0.0;
   out_6434027006382546321[41] = 0.0;
   out_6434027006382546321[42] = 0.0;
   out_6434027006382546321[43] = 0.0;
   out_6434027006382546321[44] = 0.0;
   out_6434027006382546321[45] = 0.0;
   out_6434027006382546321[46] = 0.0;
   out_6434027006382546321[47] = 0.0;
   out_6434027006382546321[48] = 0.0;
   out_6434027006382546321[49] = 0.0;
   out_6434027006382546321[50] = 0.0;
   out_6434027006382546321[51] = 0.0;
   out_6434027006382546321[52] = 0.0;
   out_6434027006382546321[53] = 0.0;
   out_6434027006382546321[54] = 0.0;
   out_6434027006382546321[55] = 0.0;
   out_6434027006382546321[56] = 0.0;
   out_6434027006382546321[57] = 1.0;
   out_6434027006382546321[58] = 0.0;
   out_6434027006382546321[59] = 0.0;
   out_6434027006382546321[60] = 0.0;
   out_6434027006382546321[61] = 0.0;
   out_6434027006382546321[62] = 0.0;
   out_6434027006382546321[63] = 0.0;
   out_6434027006382546321[64] = 0.0;
   out_6434027006382546321[65] = 0.0;
   out_6434027006382546321[66] = 0.0;
   out_6434027006382546321[67] = 0.0;
   out_6434027006382546321[68] = 0.0;
   out_6434027006382546321[69] = 0.0;
   out_6434027006382546321[70] = 0.0;
   out_6434027006382546321[71] = 0.0;
   out_6434027006382546321[72] = 0.0;
   out_6434027006382546321[73] = 0.0;
   out_6434027006382546321[74] = 0.0;
   out_6434027006382546321[75] = 0.0;
   out_6434027006382546321[76] = 1.0;
   out_6434027006382546321[77] = 0.0;
   out_6434027006382546321[78] = 0.0;
   out_6434027006382546321[79] = 0.0;
   out_6434027006382546321[80] = 0.0;
   out_6434027006382546321[81] = 0.0;
   out_6434027006382546321[82] = 0.0;
   out_6434027006382546321[83] = 0.0;
   out_6434027006382546321[84] = 0.0;
   out_6434027006382546321[85] = 0.0;
   out_6434027006382546321[86] = 0.0;
   out_6434027006382546321[87] = 0.0;
   out_6434027006382546321[88] = 0.0;
   out_6434027006382546321[89] = 0.0;
   out_6434027006382546321[90] = 0.0;
   out_6434027006382546321[91] = 0.0;
   out_6434027006382546321[92] = 0.0;
   out_6434027006382546321[93] = 0.0;
   out_6434027006382546321[94] = 0.0;
   out_6434027006382546321[95] = 1.0;
   out_6434027006382546321[96] = 0.0;
   out_6434027006382546321[97] = 0.0;
   out_6434027006382546321[98] = 0.0;
   out_6434027006382546321[99] = 0.0;
   out_6434027006382546321[100] = 0.0;
   out_6434027006382546321[101] = 0.0;
   out_6434027006382546321[102] = 0.0;
   out_6434027006382546321[103] = 0.0;
   out_6434027006382546321[104] = 0.0;
   out_6434027006382546321[105] = 0.0;
   out_6434027006382546321[106] = 0.0;
   out_6434027006382546321[107] = 0.0;
   out_6434027006382546321[108] = 0.0;
   out_6434027006382546321[109] = 0.0;
   out_6434027006382546321[110] = 0.0;
   out_6434027006382546321[111] = 0.0;
   out_6434027006382546321[112] = 0.0;
   out_6434027006382546321[113] = 0.0;
   out_6434027006382546321[114] = 1.0;
   out_6434027006382546321[115] = 0.0;
   out_6434027006382546321[116] = 0.0;
   out_6434027006382546321[117] = 0.0;
   out_6434027006382546321[118] = 0.0;
   out_6434027006382546321[119] = 0.0;
   out_6434027006382546321[120] = 0.0;
   out_6434027006382546321[121] = 0.0;
   out_6434027006382546321[122] = 0.0;
   out_6434027006382546321[123] = 0.0;
   out_6434027006382546321[124] = 0.0;
   out_6434027006382546321[125] = 0.0;
   out_6434027006382546321[126] = 0.0;
   out_6434027006382546321[127] = 0.0;
   out_6434027006382546321[128] = 0.0;
   out_6434027006382546321[129] = 0.0;
   out_6434027006382546321[130] = 0.0;
   out_6434027006382546321[131] = 0.0;
   out_6434027006382546321[132] = 0.0;
   out_6434027006382546321[133] = 1.0;
   out_6434027006382546321[134] = 0.0;
   out_6434027006382546321[135] = 0.0;
   out_6434027006382546321[136] = 0.0;
   out_6434027006382546321[137] = 0.0;
   out_6434027006382546321[138] = 0.0;
   out_6434027006382546321[139] = 0.0;
   out_6434027006382546321[140] = 0.0;
   out_6434027006382546321[141] = 0.0;
   out_6434027006382546321[142] = 0.0;
   out_6434027006382546321[143] = 0.0;
   out_6434027006382546321[144] = 0.0;
   out_6434027006382546321[145] = 0.0;
   out_6434027006382546321[146] = 0.0;
   out_6434027006382546321[147] = 0.0;
   out_6434027006382546321[148] = 0.0;
   out_6434027006382546321[149] = 0.0;
   out_6434027006382546321[150] = 0.0;
   out_6434027006382546321[151] = 0.0;
   out_6434027006382546321[152] = 1.0;
   out_6434027006382546321[153] = 0.0;
   out_6434027006382546321[154] = 0.0;
   out_6434027006382546321[155] = 0.0;
   out_6434027006382546321[156] = 0.0;
   out_6434027006382546321[157] = 0.0;
   out_6434027006382546321[158] = 0.0;
   out_6434027006382546321[159] = 0.0;
   out_6434027006382546321[160] = 0.0;
   out_6434027006382546321[161] = 0.0;
   out_6434027006382546321[162] = 0.0;
   out_6434027006382546321[163] = 0.0;
   out_6434027006382546321[164] = 0.0;
   out_6434027006382546321[165] = 0.0;
   out_6434027006382546321[166] = 0.0;
   out_6434027006382546321[167] = 0.0;
   out_6434027006382546321[168] = 0.0;
   out_6434027006382546321[169] = 0.0;
   out_6434027006382546321[170] = 0.0;
   out_6434027006382546321[171] = 1.0;
   out_6434027006382546321[172] = 0.0;
   out_6434027006382546321[173] = 0.0;
   out_6434027006382546321[174] = 0.0;
   out_6434027006382546321[175] = 0.0;
   out_6434027006382546321[176] = 0.0;
   out_6434027006382546321[177] = 0.0;
   out_6434027006382546321[178] = 0.0;
   out_6434027006382546321[179] = 0.0;
   out_6434027006382546321[180] = 0.0;
   out_6434027006382546321[181] = 0.0;
   out_6434027006382546321[182] = 0.0;
   out_6434027006382546321[183] = 0.0;
   out_6434027006382546321[184] = 0.0;
   out_6434027006382546321[185] = 0.0;
   out_6434027006382546321[186] = 0.0;
   out_6434027006382546321[187] = 0.0;
   out_6434027006382546321[188] = 0.0;
   out_6434027006382546321[189] = 0.0;
   out_6434027006382546321[190] = 1.0;
   out_6434027006382546321[191] = 0.0;
   out_6434027006382546321[192] = 0.0;
   out_6434027006382546321[193] = 0.0;
   out_6434027006382546321[194] = 0.0;
   out_6434027006382546321[195] = 0.0;
   out_6434027006382546321[196] = 0.0;
   out_6434027006382546321[197] = 0.0;
   out_6434027006382546321[198] = 0.0;
   out_6434027006382546321[199] = 0.0;
   out_6434027006382546321[200] = 0.0;
   out_6434027006382546321[201] = 0.0;
   out_6434027006382546321[202] = 0.0;
   out_6434027006382546321[203] = 0.0;
   out_6434027006382546321[204] = 0.0;
   out_6434027006382546321[205] = 0.0;
   out_6434027006382546321[206] = 0.0;
   out_6434027006382546321[207] = 0.0;
   out_6434027006382546321[208] = 0.0;
   out_6434027006382546321[209] = 1.0;
   out_6434027006382546321[210] = 0.0;
   out_6434027006382546321[211] = 0.0;
   out_6434027006382546321[212] = 0.0;
   out_6434027006382546321[213] = 0.0;
   out_6434027006382546321[214] = 0.0;
   out_6434027006382546321[215] = 0.0;
   out_6434027006382546321[216] = 0.0;
   out_6434027006382546321[217] = 0.0;
   out_6434027006382546321[218] = 0.0;
   out_6434027006382546321[219] = 0.0;
   out_6434027006382546321[220] = 0.0;
   out_6434027006382546321[221] = 0.0;
   out_6434027006382546321[222] = 0.0;
   out_6434027006382546321[223] = 0.0;
   out_6434027006382546321[224] = 0.0;
   out_6434027006382546321[225] = 0.0;
   out_6434027006382546321[226] = 0.0;
   out_6434027006382546321[227] = 0.0;
   out_6434027006382546321[228] = 1.0;
   out_6434027006382546321[229] = 0.0;
   out_6434027006382546321[230] = 0.0;
   out_6434027006382546321[231] = 0.0;
   out_6434027006382546321[232] = 0.0;
   out_6434027006382546321[233] = 0.0;
   out_6434027006382546321[234] = 0.0;
   out_6434027006382546321[235] = 0.0;
   out_6434027006382546321[236] = 0.0;
   out_6434027006382546321[237] = 0.0;
   out_6434027006382546321[238] = 0.0;
   out_6434027006382546321[239] = 0.0;
   out_6434027006382546321[240] = 0.0;
   out_6434027006382546321[241] = 0.0;
   out_6434027006382546321[242] = 0.0;
   out_6434027006382546321[243] = 0.0;
   out_6434027006382546321[244] = 0.0;
   out_6434027006382546321[245] = 0.0;
   out_6434027006382546321[246] = 0.0;
   out_6434027006382546321[247] = 1.0;
   out_6434027006382546321[248] = 0.0;
   out_6434027006382546321[249] = 0.0;
   out_6434027006382546321[250] = 0.0;
   out_6434027006382546321[251] = 0.0;
   out_6434027006382546321[252] = 0.0;
   out_6434027006382546321[253] = 0.0;
   out_6434027006382546321[254] = 0.0;
   out_6434027006382546321[255] = 0.0;
   out_6434027006382546321[256] = 0.0;
   out_6434027006382546321[257] = 0.0;
   out_6434027006382546321[258] = 0.0;
   out_6434027006382546321[259] = 0.0;
   out_6434027006382546321[260] = 0.0;
   out_6434027006382546321[261] = 0.0;
   out_6434027006382546321[262] = 0.0;
   out_6434027006382546321[263] = 0.0;
   out_6434027006382546321[264] = 0.0;
   out_6434027006382546321[265] = 0.0;
   out_6434027006382546321[266] = 1.0;
   out_6434027006382546321[267] = 0.0;
   out_6434027006382546321[268] = 0.0;
   out_6434027006382546321[269] = 0.0;
   out_6434027006382546321[270] = 0.0;
   out_6434027006382546321[271] = 0.0;
   out_6434027006382546321[272] = 0.0;
   out_6434027006382546321[273] = 0.0;
   out_6434027006382546321[274] = 0.0;
   out_6434027006382546321[275] = 0.0;
   out_6434027006382546321[276] = 0.0;
   out_6434027006382546321[277] = 0.0;
   out_6434027006382546321[278] = 0.0;
   out_6434027006382546321[279] = 0.0;
   out_6434027006382546321[280] = 0.0;
   out_6434027006382546321[281] = 0.0;
   out_6434027006382546321[282] = 0.0;
   out_6434027006382546321[283] = 0.0;
   out_6434027006382546321[284] = 0.0;
   out_6434027006382546321[285] = 1.0;
   out_6434027006382546321[286] = 0.0;
   out_6434027006382546321[287] = 0.0;
   out_6434027006382546321[288] = 0.0;
   out_6434027006382546321[289] = 0.0;
   out_6434027006382546321[290] = 0.0;
   out_6434027006382546321[291] = 0.0;
   out_6434027006382546321[292] = 0.0;
   out_6434027006382546321[293] = 0.0;
   out_6434027006382546321[294] = 0.0;
   out_6434027006382546321[295] = 0.0;
   out_6434027006382546321[296] = 0.0;
   out_6434027006382546321[297] = 0.0;
   out_6434027006382546321[298] = 0.0;
   out_6434027006382546321[299] = 0.0;
   out_6434027006382546321[300] = 0.0;
   out_6434027006382546321[301] = 0.0;
   out_6434027006382546321[302] = 0.0;
   out_6434027006382546321[303] = 0.0;
   out_6434027006382546321[304] = 1.0;
   out_6434027006382546321[305] = 0.0;
   out_6434027006382546321[306] = 0.0;
   out_6434027006382546321[307] = 0.0;
   out_6434027006382546321[308] = 0.0;
   out_6434027006382546321[309] = 0.0;
   out_6434027006382546321[310] = 0.0;
   out_6434027006382546321[311] = 0.0;
   out_6434027006382546321[312] = 0.0;
   out_6434027006382546321[313] = 0.0;
   out_6434027006382546321[314] = 0.0;
   out_6434027006382546321[315] = 0.0;
   out_6434027006382546321[316] = 0.0;
   out_6434027006382546321[317] = 0.0;
   out_6434027006382546321[318] = 0.0;
   out_6434027006382546321[319] = 0.0;
   out_6434027006382546321[320] = 0.0;
   out_6434027006382546321[321] = 0.0;
   out_6434027006382546321[322] = 0.0;
   out_6434027006382546321[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_4118505233694462917) {
   out_4118505233694462917[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_4118505233694462917[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_4118505233694462917[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_4118505233694462917[3] = dt*state[12] + state[3];
   out_4118505233694462917[4] = dt*state[13] + state[4];
   out_4118505233694462917[5] = dt*state[14] + state[5];
   out_4118505233694462917[6] = state[6];
   out_4118505233694462917[7] = state[7];
   out_4118505233694462917[8] = state[8];
   out_4118505233694462917[9] = state[9];
   out_4118505233694462917[10] = state[10];
   out_4118505233694462917[11] = state[11];
   out_4118505233694462917[12] = state[12];
   out_4118505233694462917[13] = state[13];
   out_4118505233694462917[14] = state[14];
   out_4118505233694462917[15] = state[15];
   out_4118505233694462917[16] = state[16];
   out_4118505233694462917[17] = state[17];
}
void F_fun(double *state, double dt, double *out_589768695108582155) {
   out_589768695108582155[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_589768695108582155[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_589768695108582155[2] = 0;
   out_589768695108582155[3] = 0;
   out_589768695108582155[4] = 0;
   out_589768695108582155[5] = 0;
   out_589768695108582155[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_589768695108582155[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_589768695108582155[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_589768695108582155[9] = 0;
   out_589768695108582155[10] = 0;
   out_589768695108582155[11] = 0;
   out_589768695108582155[12] = 0;
   out_589768695108582155[13] = 0;
   out_589768695108582155[14] = 0;
   out_589768695108582155[15] = 0;
   out_589768695108582155[16] = 0;
   out_589768695108582155[17] = 0;
   out_589768695108582155[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_589768695108582155[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_589768695108582155[20] = 0;
   out_589768695108582155[21] = 0;
   out_589768695108582155[22] = 0;
   out_589768695108582155[23] = 0;
   out_589768695108582155[24] = 0;
   out_589768695108582155[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_589768695108582155[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_589768695108582155[27] = 0;
   out_589768695108582155[28] = 0;
   out_589768695108582155[29] = 0;
   out_589768695108582155[30] = 0;
   out_589768695108582155[31] = 0;
   out_589768695108582155[32] = 0;
   out_589768695108582155[33] = 0;
   out_589768695108582155[34] = 0;
   out_589768695108582155[35] = 0;
   out_589768695108582155[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_589768695108582155[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_589768695108582155[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_589768695108582155[39] = 0;
   out_589768695108582155[40] = 0;
   out_589768695108582155[41] = 0;
   out_589768695108582155[42] = 0;
   out_589768695108582155[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_589768695108582155[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_589768695108582155[45] = 0;
   out_589768695108582155[46] = 0;
   out_589768695108582155[47] = 0;
   out_589768695108582155[48] = 0;
   out_589768695108582155[49] = 0;
   out_589768695108582155[50] = 0;
   out_589768695108582155[51] = 0;
   out_589768695108582155[52] = 0;
   out_589768695108582155[53] = 0;
   out_589768695108582155[54] = 0;
   out_589768695108582155[55] = 0;
   out_589768695108582155[56] = 0;
   out_589768695108582155[57] = 1;
   out_589768695108582155[58] = 0;
   out_589768695108582155[59] = 0;
   out_589768695108582155[60] = 0;
   out_589768695108582155[61] = 0;
   out_589768695108582155[62] = 0;
   out_589768695108582155[63] = 0;
   out_589768695108582155[64] = 0;
   out_589768695108582155[65] = 0;
   out_589768695108582155[66] = dt;
   out_589768695108582155[67] = 0;
   out_589768695108582155[68] = 0;
   out_589768695108582155[69] = 0;
   out_589768695108582155[70] = 0;
   out_589768695108582155[71] = 0;
   out_589768695108582155[72] = 0;
   out_589768695108582155[73] = 0;
   out_589768695108582155[74] = 0;
   out_589768695108582155[75] = 0;
   out_589768695108582155[76] = 1;
   out_589768695108582155[77] = 0;
   out_589768695108582155[78] = 0;
   out_589768695108582155[79] = 0;
   out_589768695108582155[80] = 0;
   out_589768695108582155[81] = 0;
   out_589768695108582155[82] = 0;
   out_589768695108582155[83] = 0;
   out_589768695108582155[84] = 0;
   out_589768695108582155[85] = dt;
   out_589768695108582155[86] = 0;
   out_589768695108582155[87] = 0;
   out_589768695108582155[88] = 0;
   out_589768695108582155[89] = 0;
   out_589768695108582155[90] = 0;
   out_589768695108582155[91] = 0;
   out_589768695108582155[92] = 0;
   out_589768695108582155[93] = 0;
   out_589768695108582155[94] = 0;
   out_589768695108582155[95] = 1;
   out_589768695108582155[96] = 0;
   out_589768695108582155[97] = 0;
   out_589768695108582155[98] = 0;
   out_589768695108582155[99] = 0;
   out_589768695108582155[100] = 0;
   out_589768695108582155[101] = 0;
   out_589768695108582155[102] = 0;
   out_589768695108582155[103] = 0;
   out_589768695108582155[104] = dt;
   out_589768695108582155[105] = 0;
   out_589768695108582155[106] = 0;
   out_589768695108582155[107] = 0;
   out_589768695108582155[108] = 0;
   out_589768695108582155[109] = 0;
   out_589768695108582155[110] = 0;
   out_589768695108582155[111] = 0;
   out_589768695108582155[112] = 0;
   out_589768695108582155[113] = 0;
   out_589768695108582155[114] = 1;
   out_589768695108582155[115] = 0;
   out_589768695108582155[116] = 0;
   out_589768695108582155[117] = 0;
   out_589768695108582155[118] = 0;
   out_589768695108582155[119] = 0;
   out_589768695108582155[120] = 0;
   out_589768695108582155[121] = 0;
   out_589768695108582155[122] = 0;
   out_589768695108582155[123] = 0;
   out_589768695108582155[124] = 0;
   out_589768695108582155[125] = 0;
   out_589768695108582155[126] = 0;
   out_589768695108582155[127] = 0;
   out_589768695108582155[128] = 0;
   out_589768695108582155[129] = 0;
   out_589768695108582155[130] = 0;
   out_589768695108582155[131] = 0;
   out_589768695108582155[132] = 0;
   out_589768695108582155[133] = 1;
   out_589768695108582155[134] = 0;
   out_589768695108582155[135] = 0;
   out_589768695108582155[136] = 0;
   out_589768695108582155[137] = 0;
   out_589768695108582155[138] = 0;
   out_589768695108582155[139] = 0;
   out_589768695108582155[140] = 0;
   out_589768695108582155[141] = 0;
   out_589768695108582155[142] = 0;
   out_589768695108582155[143] = 0;
   out_589768695108582155[144] = 0;
   out_589768695108582155[145] = 0;
   out_589768695108582155[146] = 0;
   out_589768695108582155[147] = 0;
   out_589768695108582155[148] = 0;
   out_589768695108582155[149] = 0;
   out_589768695108582155[150] = 0;
   out_589768695108582155[151] = 0;
   out_589768695108582155[152] = 1;
   out_589768695108582155[153] = 0;
   out_589768695108582155[154] = 0;
   out_589768695108582155[155] = 0;
   out_589768695108582155[156] = 0;
   out_589768695108582155[157] = 0;
   out_589768695108582155[158] = 0;
   out_589768695108582155[159] = 0;
   out_589768695108582155[160] = 0;
   out_589768695108582155[161] = 0;
   out_589768695108582155[162] = 0;
   out_589768695108582155[163] = 0;
   out_589768695108582155[164] = 0;
   out_589768695108582155[165] = 0;
   out_589768695108582155[166] = 0;
   out_589768695108582155[167] = 0;
   out_589768695108582155[168] = 0;
   out_589768695108582155[169] = 0;
   out_589768695108582155[170] = 0;
   out_589768695108582155[171] = 1;
   out_589768695108582155[172] = 0;
   out_589768695108582155[173] = 0;
   out_589768695108582155[174] = 0;
   out_589768695108582155[175] = 0;
   out_589768695108582155[176] = 0;
   out_589768695108582155[177] = 0;
   out_589768695108582155[178] = 0;
   out_589768695108582155[179] = 0;
   out_589768695108582155[180] = 0;
   out_589768695108582155[181] = 0;
   out_589768695108582155[182] = 0;
   out_589768695108582155[183] = 0;
   out_589768695108582155[184] = 0;
   out_589768695108582155[185] = 0;
   out_589768695108582155[186] = 0;
   out_589768695108582155[187] = 0;
   out_589768695108582155[188] = 0;
   out_589768695108582155[189] = 0;
   out_589768695108582155[190] = 1;
   out_589768695108582155[191] = 0;
   out_589768695108582155[192] = 0;
   out_589768695108582155[193] = 0;
   out_589768695108582155[194] = 0;
   out_589768695108582155[195] = 0;
   out_589768695108582155[196] = 0;
   out_589768695108582155[197] = 0;
   out_589768695108582155[198] = 0;
   out_589768695108582155[199] = 0;
   out_589768695108582155[200] = 0;
   out_589768695108582155[201] = 0;
   out_589768695108582155[202] = 0;
   out_589768695108582155[203] = 0;
   out_589768695108582155[204] = 0;
   out_589768695108582155[205] = 0;
   out_589768695108582155[206] = 0;
   out_589768695108582155[207] = 0;
   out_589768695108582155[208] = 0;
   out_589768695108582155[209] = 1;
   out_589768695108582155[210] = 0;
   out_589768695108582155[211] = 0;
   out_589768695108582155[212] = 0;
   out_589768695108582155[213] = 0;
   out_589768695108582155[214] = 0;
   out_589768695108582155[215] = 0;
   out_589768695108582155[216] = 0;
   out_589768695108582155[217] = 0;
   out_589768695108582155[218] = 0;
   out_589768695108582155[219] = 0;
   out_589768695108582155[220] = 0;
   out_589768695108582155[221] = 0;
   out_589768695108582155[222] = 0;
   out_589768695108582155[223] = 0;
   out_589768695108582155[224] = 0;
   out_589768695108582155[225] = 0;
   out_589768695108582155[226] = 0;
   out_589768695108582155[227] = 0;
   out_589768695108582155[228] = 1;
   out_589768695108582155[229] = 0;
   out_589768695108582155[230] = 0;
   out_589768695108582155[231] = 0;
   out_589768695108582155[232] = 0;
   out_589768695108582155[233] = 0;
   out_589768695108582155[234] = 0;
   out_589768695108582155[235] = 0;
   out_589768695108582155[236] = 0;
   out_589768695108582155[237] = 0;
   out_589768695108582155[238] = 0;
   out_589768695108582155[239] = 0;
   out_589768695108582155[240] = 0;
   out_589768695108582155[241] = 0;
   out_589768695108582155[242] = 0;
   out_589768695108582155[243] = 0;
   out_589768695108582155[244] = 0;
   out_589768695108582155[245] = 0;
   out_589768695108582155[246] = 0;
   out_589768695108582155[247] = 1;
   out_589768695108582155[248] = 0;
   out_589768695108582155[249] = 0;
   out_589768695108582155[250] = 0;
   out_589768695108582155[251] = 0;
   out_589768695108582155[252] = 0;
   out_589768695108582155[253] = 0;
   out_589768695108582155[254] = 0;
   out_589768695108582155[255] = 0;
   out_589768695108582155[256] = 0;
   out_589768695108582155[257] = 0;
   out_589768695108582155[258] = 0;
   out_589768695108582155[259] = 0;
   out_589768695108582155[260] = 0;
   out_589768695108582155[261] = 0;
   out_589768695108582155[262] = 0;
   out_589768695108582155[263] = 0;
   out_589768695108582155[264] = 0;
   out_589768695108582155[265] = 0;
   out_589768695108582155[266] = 1;
   out_589768695108582155[267] = 0;
   out_589768695108582155[268] = 0;
   out_589768695108582155[269] = 0;
   out_589768695108582155[270] = 0;
   out_589768695108582155[271] = 0;
   out_589768695108582155[272] = 0;
   out_589768695108582155[273] = 0;
   out_589768695108582155[274] = 0;
   out_589768695108582155[275] = 0;
   out_589768695108582155[276] = 0;
   out_589768695108582155[277] = 0;
   out_589768695108582155[278] = 0;
   out_589768695108582155[279] = 0;
   out_589768695108582155[280] = 0;
   out_589768695108582155[281] = 0;
   out_589768695108582155[282] = 0;
   out_589768695108582155[283] = 0;
   out_589768695108582155[284] = 0;
   out_589768695108582155[285] = 1;
   out_589768695108582155[286] = 0;
   out_589768695108582155[287] = 0;
   out_589768695108582155[288] = 0;
   out_589768695108582155[289] = 0;
   out_589768695108582155[290] = 0;
   out_589768695108582155[291] = 0;
   out_589768695108582155[292] = 0;
   out_589768695108582155[293] = 0;
   out_589768695108582155[294] = 0;
   out_589768695108582155[295] = 0;
   out_589768695108582155[296] = 0;
   out_589768695108582155[297] = 0;
   out_589768695108582155[298] = 0;
   out_589768695108582155[299] = 0;
   out_589768695108582155[300] = 0;
   out_589768695108582155[301] = 0;
   out_589768695108582155[302] = 0;
   out_589768695108582155[303] = 0;
   out_589768695108582155[304] = 1;
   out_589768695108582155[305] = 0;
   out_589768695108582155[306] = 0;
   out_589768695108582155[307] = 0;
   out_589768695108582155[308] = 0;
   out_589768695108582155[309] = 0;
   out_589768695108582155[310] = 0;
   out_589768695108582155[311] = 0;
   out_589768695108582155[312] = 0;
   out_589768695108582155[313] = 0;
   out_589768695108582155[314] = 0;
   out_589768695108582155[315] = 0;
   out_589768695108582155[316] = 0;
   out_589768695108582155[317] = 0;
   out_589768695108582155[318] = 0;
   out_589768695108582155[319] = 0;
   out_589768695108582155[320] = 0;
   out_589768695108582155[321] = 0;
   out_589768695108582155[322] = 0;
   out_589768695108582155[323] = 1;
}
void h_4(double *state, double *unused, double *out_5177569395501709296) {
   out_5177569395501709296[0] = state[6] + state[9];
   out_5177569395501709296[1] = state[7] + state[10];
   out_5177569395501709296[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_5236079524499648217) {
   out_5236079524499648217[0] = 0;
   out_5236079524499648217[1] = 0;
   out_5236079524499648217[2] = 0;
   out_5236079524499648217[3] = 0;
   out_5236079524499648217[4] = 0;
   out_5236079524499648217[5] = 0;
   out_5236079524499648217[6] = 1;
   out_5236079524499648217[7] = 0;
   out_5236079524499648217[8] = 0;
   out_5236079524499648217[9] = 1;
   out_5236079524499648217[10] = 0;
   out_5236079524499648217[11] = 0;
   out_5236079524499648217[12] = 0;
   out_5236079524499648217[13] = 0;
   out_5236079524499648217[14] = 0;
   out_5236079524499648217[15] = 0;
   out_5236079524499648217[16] = 0;
   out_5236079524499648217[17] = 0;
   out_5236079524499648217[18] = 0;
   out_5236079524499648217[19] = 0;
   out_5236079524499648217[20] = 0;
   out_5236079524499648217[21] = 0;
   out_5236079524499648217[22] = 0;
   out_5236079524499648217[23] = 0;
   out_5236079524499648217[24] = 0;
   out_5236079524499648217[25] = 1;
   out_5236079524499648217[26] = 0;
   out_5236079524499648217[27] = 0;
   out_5236079524499648217[28] = 1;
   out_5236079524499648217[29] = 0;
   out_5236079524499648217[30] = 0;
   out_5236079524499648217[31] = 0;
   out_5236079524499648217[32] = 0;
   out_5236079524499648217[33] = 0;
   out_5236079524499648217[34] = 0;
   out_5236079524499648217[35] = 0;
   out_5236079524499648217[36] = 0;
   out_5236079524499648217[37] = 0;
   out_5236079524499648217[38] = 0;
   out_5236079524499648217[39] = 0;
   out_5236079524499648217[40] = 0;
   out_5236079524499648217[41] = 0;
   out_5236079524499648217[42] = 0;
   out_5236079524499648217[43] = 0;
   out_5236079524499648217[44] = 1;
   out_5236079524499648217[45] = 0;
   out_5236079524499648217[46] = 0;
   out_5236079524499648217[47] = 1;
   out_5236079524499648217[48] = 0;
   out_5236079524499648217[49] = 0;
   out_5236079524499648217[50] = 0;
   out_5236079524499648217[51] = 0;
   out_5236079524499648217[52] = 0;
   out_5236079524499648217[53] = 0;
}
void h_10(double *state, double *unused, double *out_7718441737224494942) {
   out_7718441737224494942[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_7718441737224494942[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_7718441737224494942[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_2265400465742528293) {
   out_2265400465742528293[0] = 0;
   out_2265400465742528293[1] = 9.8100000000000005*cos(state[1]);
   out_2265400465742528293[2] = 0;
   out_2265400465742528293[3] = 0;
   out_2265400465742528293[4] = -state[8];
   out_2265400465742528293[5] = state[7];
   out_2265400465742528293[6] = 0;
   out_2265400465742528293[7] = state[5];
   out_2265400465742528293[8] = -state[4];
   out_2265400465742528293[9] = 0;
   out_2265400465742528293[10] = 0;
   out_2265400465742528293[11] = 0;
   out_2265400465742528293[12] = 1;
   out_2265400465742528293[13] = 0;
   out_2265400465742528293[14] = 0;
   out_2265400465742528293[15] = 1;
   out_2265400465742528293[16] = 0;
   out_2265400465742528293[17] = 0;
   out_2265400465742528293[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_2265400465742528293[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_2265400465742528293[20] = 0;
   out_2265400465742528293[21] = state[8];
   out_2265400465742528293[22] = 0;
   out_2265400465742528293[23] = -state[6];
   out_2265400465742528293[24] = -state[5];
   out_2265400465742528293[25] = 0;
   out_2265400465742528293[26] = state[3];
   out_2265400465742528293[27] = 0;
   out_2265400465742528293[28] = 0;
   out_2265400465742528293[29] = 0;
   out_2265400465742528293[30] = 0;
   out_2265400465742528293[31] = 1;
   out_2265400465742528293[32] = 0;
   out_2265400465742528293[33] = 0;
   out_2265400465742528293[34] = 1;
   out_2265400465742528293[35] = 0;
   out_2265400465742528293[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_2265400465742528293[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_2265400465742528293[38] = 0;
   out_2265400465742528293[39] = -state[7];
   out_2265400465742528293[40] = state[6];
   out_2265400465742528293[41] = 0;
   out_2265400465742528293[42] = state[4];
   out_2265400465742528293[43] = -state[3];
   out_2265400465742528293[44] = 0;
   out_2265400465742528293[45] = 0;
   out_2265400465742528293[46] = 0;
   out_2265400465742528293[47] = 0;
   out_2265400465742528293[48] = 0;
   out_2265400465742528293[49] = 0;
   out_2265400465742528293[50] = 1;
   out_2265400465742528293[51] = 0;
   out_2265400465742528293[52] = 0;
   out_2265400465742528293[53] = 1;
}
void h_13(double *state, double *unused, double *out_5545303771652230395) {
   out_5545303771652230395[0] = state[3];
   out_5545303771652230395[1] = state[4];
   out_5545303771652230395[2] = state[5];
}
void H_13(double *state, double *unused, double *out_2023805699167315416) {
   out_2023805699167315416[0] = 0;
   out_2023805699167315416[1] = 0;
   out_2023805699167315416[2] = 0;
   out_2023805699167315416[3] = 1;
   out_2023805699167315416[4] = 0;
   out_2023805699167315416[5] = 0;
   out_2023805699167315416[6] = 0;
   out_2023805699167315416[7] = 0;
   out_2023805699167315416[8] = 0;
   out_2023805699167315416[9] = 0;
   out_2023805699167315416[10] = 0;
   out_2023805699167315416[11] = 0;
   out_2023805699167315416[12] = 0;
   out_2023805699167315416[13] = 0;
   out_2023805699167315416[14] = 0;
   out_2023805699167315416[15] = 0;
   out_2023805699167315416[16] = 0;
   out_2023805699167315416[17] = 0;
   out_2023805699167315416[18] = 0;
   out_2023805699167315416[19] = 0;
   out_2023805699167315416[20] = 0;
   out_2023805699167315416[21] = 0;
   out_2023805699167315416[22] = 1;
   out_2023805699167315416[23] = 0;
   out_2023805699167315416[24] = 0;
   out_2023805699167315416[25] = 0;
   out_2023805699167315416[26] = 0;
   out_2023805699167315416[27] = 0;
   out_2023805699167315416[28] = 0;
   out_2023805699167315416[29] = 0;
   out_2023805699167315416[30] = 0;
   out_2023805699167315416[31] = 0;
   out_2023805699167315416[32] = 0;
   out_2023805699167315416[33] = 0;
   out_2023805699167315416[34] = 0;
   out_2023805699167315416[35] = 0;
   out_2023805699167315416[36] = 0;
   out_2023805699167315416[37] = 0;
   out_2023805699167315416[38] = 0;
   out_2023805699167315416[39] = 0;
   out_2023805699167315416[40] = 0;
   out_2023805699167315416[41] = 1;
   out_2023805699167315416[42] = 0;
   out_2023805699167315416[43] = 0;
   out_2023805699167315416[44] = 0;
   out_2023805699167315416[45] = 0;
   out_2023805699167315416[46] = 0;
   out_2023805699167315416[47] = 0;
   out_2023805699167315416[48] = 0;
   out_2023805699167315416[49] = 0;
   out_2023805699167315416[50] = 0;
   out_2023805699167315416[51] = 0;
   out_2023805699167315416[52] = 0;
   out_2023805699167315416[53] = 0;
}
void h_14(double *state, double *unused, double *out_8494298547547372123) {
   out_8494298547547372123[0] = state[6];
   out_8494298547547372123[1] = state[7];
   out_8494298547547372123[2] = state[8];
}
void H_14(double *state, double *unused, double *out_8318867956795020513) {
   out_8318867956795020513[0] = 0;
   out_8318867956795020513[1] = 0;
   out_8318867956795020513[2] = 0;
   out_8318867956795020513[3] = 0;
   out_8318867956795020513[4] = 0;
   out_8318867956795020513[5] = 0;
   out_8318867956795020513[6] = 1;
   out_8318867956795020513[7] = 0;
   out_8318867956795020513[8] = 0;
   out_8318867956795020513[9] = 0;
   out_8318867956795020513[10] = 0;
   out_8318867956795020513[11] = 0;
   out_8318867956795020513[12] = 0;
   out_8318867956795020513[13] = 0;
   out_8318867956795020513[14] = 0;
   out_8318867956795020513[15] = 0;
   out_8318867956795020513[16] = 0;
   out_8318867956795020513[17] = 0;
   out_8318867956795020513[18] = 0;
   out_8318867956795020513[19] = 0;
   out_8318867956795020513[20] = 0;
   out_8318867956795020513[21] = 0;
   out_8318867956795020513[22] = 0;
   out_8318867956795020513[23] = 0;
   out_8318867956795020513[24] = 0;
   out_8318867956795020513[25] = 1;
   out_8318867956795020513[26] = 0;
   out_8318867956795020513[27] = 0;
   out_8318867956795020513[28] = 0;
   out_8318867956795020513[29] = 0;
   out_8318867956795020513[30] = 0;
   out_8318867956795020513[31] = 0;
   out_8318867956795020513[32] = 0;
   out_8318867956795020513[33] = 0;
   out_8318867956795020513[34] = 0;
   out_8318867956795020513[35] = 0;
   out_8318867956795020513[36] = 0;
   out_8318867956795020513[37] = 0;
   out_8318867956795020513[38] = 0;
   out_8318867956795020513[39] = 0;
   out_8318867956795020513[40] = 0;
   out_8318867956795020513[41] = 0;
   out_8318867956795020513[42] = 0;
   out_8318867956795020513[43] = 0;
   out_8318867956795020513[44] = 1;
   out_8318867956795020513[45] = 0;
   out_8318867956795020513[46] = 0;
   out_8318867956795020513[47] = 0;
   out_8318867956795020513[48] = 0;
   out_8318867956795020513[49] = 0;
   out_8318867956795020513[50] = 0;
   out_8318867956795020513[51] = 0;
   out_8318867956795020513[52] = 0;
   out_8318867956795020513[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_435069173865462780) {
  err_fun(nom_x, delta_x, out_435069173865462780);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7708362953470444164) {
  inv_err_fun(nom_x, true_x, out_7708362953470444164);
}
void pose_H_mod_fun(double *state, double *out_6434027006382546321) {
  H_mod_fun(state, out_6434027006382546321);
}
void pose_f_fun(double *state, double dt, double *out_4118505233694462917) {
  f_fun(state,  dt, out_4118505233694462917);
}
void pose_F_fun(double *state, double dt, double *out_589768695108582155) {
  F_fun(state,  dt, out_589768695108582155);
}
void pose_h_4(double *state, double *unused, double *out_5177569395501709296) {
  h_4(state, unused, out_5177569395501709296);
}
void pose_H_4(double *state, double *unused, double *out_5236079524499648217) {
  H_4(state, unused, out_5236079524499648217);
}
void pose_h_10(double *state, double *unused, double *out_7718441737224494942) {
  h_10(state, unused, out_7718441737224494942);
}
void pose_H_10(double *state, double *unused, double *out_2265400465742528293) {
  H_10(state, unused, out_2265400465742528293);
}
void pose_h_13(double *state, double *unused, double *out_5545303771652230395) {
  h_13(state, unused, out_5545303771652230395);
}
void pose_H_13(double *state, double *unused, double *out_2023805699167315416) {
  H_13(state, unused, out_2023805699167315416);
}
void pose_h_14(double *state, double *unused, double *out_8494298547547372123) {
  h_14(state, unused, out_8494298547547372123);
}
void pose_H_14(double *state, double *unused, double *out_8318867956795020513) {
  H_14(state, unused, out_8318867956795020513);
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
