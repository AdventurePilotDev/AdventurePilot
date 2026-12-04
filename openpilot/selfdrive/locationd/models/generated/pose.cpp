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
void err_fun(double *nom_x, double *delta_x, double *out_1244775790324309153) {
   out_1244775790324309153[0] = delta_x[0] + nom_x[0];
   out_1244775790324309153[1] = delta_x[1] + nom_x[1];
   out_1244775790324309153[2] = delta_x[2] + nom_x[2];
   out_1244775790324309153[3] = delta_x[3] + nom_x[3];
   out_1244775790324309153[4] = delta_x[4] + nom_x[4];
   out_1244775790324309153[5] = delta_x[5] + nom_x[5];
   out_1244775790324309153[6] = delta_x[6] + nom_x[6];
   out_1244775790324309153[7] = delta_x[7] + nom_x[7];
   out_1244775790324309153[8] = delta_x[8] + nom_x[8];
   out_1244775790324309153[9] = delta_x[9] + nom_x[9];
   out_1244775790324309153[10] = delta_x[10] + nom_x[10];
   out_1244775790324309153[11] = delta_x[11] + nom_x[11];
   out_1244775790324309153[12] = delta_x[12] + nom_x[12];
   out_1244775790324309153[13] = delta_x[13] + nom_x[13];
   out_1244775790324309153[14] = delta_x[14] + nom_x[14];
   out_1244775790324309153[15] = delta_x[15] + nom_x[15];
   out_1244775790324309153[16] = delta_x[16] + nom_x[16];
   out_1244775790324309153[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5958263193900381967) {
   out_5958263193900381967[0] = -nom_x[0] + true_x[0];
   out_5958263193900381967[1] = -nom_x[1] + true_x[1];
   out_5958263193900381967[2] = -nom_x[2] + true_x[2];
   out_5958263193900381967[3] = -nom_x[3] + true_x[3];
   out_5958263193900381967[4] = -nom_x[4] + true_x[4];
   out_5958263193900381967[5] = -nom_x[5] + true_x[5];
   out_5958263193900381967[6] = -nom_x[6] + true_x[6];
   out_5958263193900381967[7] = -nom_x[7] + true_x[7];
   out_5958263193900381967[8] = -nom_x[8] + true_x[8];
   out_5958263193900381967[9] = -nom_x[9] + true_x[9];
   out_5958263193900381967[10] = -nom_x[10] + true_x[10];
   out_5958263193900381967[11] = -nom_x[11] + true_x[11];
   out_5958263193900381967[12] = -nom_x[12] + true_x[12];
   out_5958263193900381967[13] = -nom_x[13] + true_x[13];
   out_5958263193900381967[14] = -nom_x[14] + true_x[14];
   out_5958263193900381967[15] = -nom_x[15] + true_x[15];
   out_5958263193900381967[16] = -nom_x[16] + true_x[16];
   out_5958263193900381967[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_2706404973546492706) {
   out_2706404973546492706[0] = 1.0;
   out_2706404973546492706[1] = 0.0;
   out_2706404973546492706[2] = 0.0;
   out_2706404973546492706[3] = 0.0;
   out_2706404973546492706[4] = 0.0;
   out_2706404973546492706[5] = 0.0;
   out_2706404973546492706[6] = 0.0;
   out_2706404973546492706[7] = 0.0;
   out_2706404973546492706[8] = 0.0;
   out_2706404973546492706[9] = 0.0;
   out_2706404973546492706[10] = 0.0;
   out_2706404973546492706[11] = 0.0;
   out_2706404973546492706[12] = 0.0;
   out_2706404973546492706[13] = 0.0;
   out_2706404973546492706[14] = 0.0;
   out_2706404973546492706[15] = 0.0;
   out_2706404973546492706[16] = 0.0;
   out_2706404973546492706[17] = 0.0;
   out_2706404973546492706[18] = 0.0;
   out_2706404973546492706[19] = 1.0;
   out_2706404973546492706[20] = 0.0;
   out_2706404973546492706[21] = 0.0;
   out_2706404973546492706[22] = 0.0;
   out_2706404973546492706[23] = 0.0;
   out_2706404973546492706[24] = 0.0;
   out_2706404973546492706[25] = 0.0;
   out_2706404973546492706[26] = 0.0;
   out_2706404973546492706[27] = 0.0;
   out_2706404973546492706[28] = 0.0;
   out_2706404973546492706[29] = 0.0;
   out_2706404973546492706[30] = 0.0;
   out_2706404973546492706[31] = 0.0;
   out_2706404973546492706[32] = 0.0;
   out_2706404973546492706[33] = 0.0;
   out_2706404973546492706[34] = 0.0;
   out_2706404973546492706[35] = 0.0;
   out_2706404973546492706[36] = 0.0;
   out_2706404973546492706[37] = 0.0;
   out_2706404973546492706[38] = 1.0;
   out_2706404973546492706[39] = 0.0;
   out_2706404973546492706[40] = 0.0;
   out_2706404973546492706[41] = 0.0;
   out_2706404973546492706[42] = 0.0;
   out_2706404973546492706[43] = 0.0;
   out_2706404973546492706[44] = 0.0;
   out_2706404973546492706[45] = 0.0;
   out_2706404973546492706[46] = 0.0;
   out_2706404973546492706[47] = 0.0;
   out_2706404973546492706[48] = 0.0;
   out_2706404973546492706[49] = 0.0;
   out_2706404973546492706[50] = 0.0;
   out_2706404973546492706[51] = 0.0;
   out_2706404973546492706[52] = 0.0;
   out_2706404973546492706[53] = 0.0;
   out_2706404973546492706[54] = 0.0;
   out_2706404973546492706[55] = 0.0;
   out_2706404973546492706[56] = 0.0;
   out_2706404973546492706[57] = 1.0;
   out_2706404973546492706[58] = 0.0;
   out_2706404973546492706[59] = 0.0;
   out_2706404973546492706[60] = 0.0;
   out_2706404973546492706[61] = 0.0;
   out_2706404973546492706[62] = 0.0;
   out_2706404973546492706[63] = 0.0;
   out_2706404973546492706[64] = 0.0;
   out_2706404973546492706[65] = 0.0;
   out_2706404973546492706[66] = 0.0;
   out_2706404973546492706[67] = 0.0;
   out_2706404973546492706[68] = 0.0;
   out_2706404973546492706[69] = 0.0;
   out_2706404973546492706[70] = 0.0;
   out_2706404973546492706[71] = 0.0;
   out_2706404973546492706[72] = 0.0;
   out_2706404973546492706[73] = 0.0;
   out_2706404973546492706[74] = 0.0;
   out_2706404973546492706[75] = 0.0;
   out_2706404973546492706[76] = 1.0;
   out_2706404973546492706[77] = 0.0;
   out_2706404973546492706[78] = 0.0;
   out_2706404973546492706[79] = 0.0;
   out_2706404973546492706[80] = 0.0;
   out_2706404973546492706[81] = 0.0;
   out_2706404973546492706[82] = 0.0;
   out_2706404973546492706[83] = 0.0;
   out_2706404973546492706[84] = 0.0;
   out_2706404973546492706[85] = 0.0;
   out_2706404973546492706[86] = 0.0;
   out_2706404973546492706[87] = 0.0;
   out_2706404973546492706[88] = 0.0;
   out_2706404973546492706[89] = 0.0;
   out_2706404973546492706[90] = 0.0;
   out_2706404973546492706[91] = 0.0;
   out_2706404973546492706[92] = 0.0;
   out_2706404973546492706[93] = 0.0;
   out_2706404973546492706[94] = 0.0;
   out_2706404973546492706[95] = 1.0;
   out_2706404973546492706[96] = 0.0;
   out_2706404973546492706[97] = 0.0;
   out_2706404973546492706[98] = 0.0;
   out_2706404973546492706[99] = 0.0;
   out_2706404973546492706[100] = 0.0;
   out_2706404973546492706[101] = 0.0;
   out_2706404973546492706[102] = 0.0;
   out_2706404973546492706[103] = 0.0;
   out_2706404973546492706[104] = 0.0;
   out_2706404973546492706[105] = 0.0;
   out_2706404973546492706[106] = 0.0;
   out_2706404973546492706[107] = 0.0;
   out_2706404973546492706[108] = 0.0;
   out_2706404973546492706[109] = 0.0;
   out_2706404973546492706[110] = 0.0;
   out_2706404973546492706[111] = 0.0;
   out_2706404973546492706[112] = 0.0;
   out_2706404973546492706[113] = 0.0;
   out_2706404973546492706[114] = 1.0;
   out_2706404973546492706[115] = 0.0;
   out_2706404973546492706[116] = 0.0;
   out_2706404973546492706[117] = 0.0;
   out_2706404973546492706[118] = 0.0;
   out_2706404973546492706[119] = 0.0;
   out_2706404973546492706[120] = 0.0;
   out_2706404973546492706[121] = 0.0;
   out_2706404973546492706[122] = 0.0;
   out_2706404973546492706[123] = 0.0;
   out_2706404973546492706[124] = 0.0;
   out_2706404973546492706[125] = 0.0;
   out_2706404973546492706[126] = 0.0;
   out_2706404973546492706[127] = 0.0;
   out_2706404973546492706[128] = 0.0;
   out_2706404973546492706[129] = 0.0;
   out_2706404973546492706[130] = 0.0;
   out_2706404973546492706[131] = 0.0;
   out_2706404973546492706[132] = 0.0;
   out_2706404973546492706[133] = 1.0;
   out_2706404973546492706[134] = 0.0;
   out_2706404973546492706[135] = 0.0;
   out_2706404973546492706[136] = 0.0;
   out_2706404973546492706[137] = 0.0;
   out_2706404973546492706[138] = 0.0;
   out_2706404973546492706[139] = 0.0;
   out_2706404973546492706[140] = 0.0;
   out_2706404973546492706[141] = 0.0;
   out_2706404973546492706[142] = 0.0;
   out_2706404973546492706[143] = 0.0;
   out_2706404973546492706[144] = 0.0;
   out_2706404973546492706[145] = 0.0;
   out_2706404973546492706[146] = 0.0;
   out_2706404973546492706[147] = 0.0;
   out_2706404973546492706[148] = 0.0;
   out_2706404973546492706[149] = 0.0;
   out_2706404973546492706[150] = 0.0;
   out_2706404973546492706[151] = 0.0;
   out_2706404973546492706[152] = 1.0;
   out_2706404973546492706[153] = 0.0;
   out_2706404973546492706[154] = 0.0;
   out_2706404973546492706[155] = 0.0;
   out_2706404973546492706[156] = 0.0;
   out_2706404973546492706[157] = 0.0;
   out_2706404973546492706[158] = 0.0;
   out_2706404973546492706[159] = 0.0;
   out_2706404973546492706[160] = 0.0;
   out_2706404973546492706[161] = 0.0;
   out_2706404973546492706[162] = 0.0;
   out_2706404973546492706[163] = 0.0;
   out_2706404973546492706[164] = 0.0;
   out_2706404973546492706[165] = 0.0;
   out_2706404973546492706[166] = 0.0;
   out_2706404973546492706[167] = 0.0;
   out_2706404973546492706[168] = 0.0;
   out_2706404973546492706[169] = 0.0;
   out_2706404973546492706[170] = 0.0;
   out_2706404973546492706[171] = 1.0;
   out_2706404973546492706[172] = 0.0;
   out_2706404973546492706[173] = 0.0;
   out_2706404973546492706[174] = 0.0;
   out_2706404973546492706[175] = 0.0;
   out_2706404973546492706[176] = 0.0;
   out_2706404973546492706[177] = 0.0;
   out_2706404973546492706[178] = 0.0;
   out_2706404973546492706[179] = 0.0;
   out_2706404973546492706[180] = 0.0;
   out_2706404973546492706[181] = 0.0;
   out_2706404973546492706[182] = 0.0;
   out_2706404973546492706[183] = 0.0;
   out_2706404973546492706[184] = 0.0;
   out_2706404973546492706[185] = 0.0;
   out_2706404973546492706[186] = 0.0;
   out_2706404973546492706[187] = 0.0;
   out_2706404973546492706[188] = 0.0;
   out_2706404973546492706[189] = 0.0;
   out_2706404973546492706[190] = 1.0;
   out_2706404973546492706[191] = 0.0;
   out_2706404973546492706[192] = 0.0;
   out_2706404973546492706[193] = 0.0;
   out_2706404973546492706[194] = 0.0;
   out_2706404973546492706[195] = 0.0;
   out_2706404973546492706[196] = 0.0;
   out_2706404973546492706[197] = 0.0;
   out_2706404973546492706[198] = 0.0;
   out_2706404973546492706[199] = 0.0;
   out_2706404973546492706[200] = 0.0;
   out_2706404973546492706[201] = 0.0;
   out_2706404973546492706[202] = 0.0;
   out_2706404973546492706[203] = 0.0;
   out_2706404973546492706[204] = 0.0;
   out_2706404973546492706[205] = 0.0;
   out_2706404973546492706[206] = 0.0;
   out_2706404973546492706[207] = 0.0;
   out_2706404973546492706[208] = 0.0;
   out_2706404973546492706[209] = 1.0;
   out_2706404973546492706[210] = 0.0;
   out_2706404973546492706[211] = 0.0;
   out_2706404973546492706[212] = 0.0;
   out_2706404973546492706[213] = 0.0;
   out_2706404973546492706[214] = 0.0;
   out_2706404973546492706[215] = 0.0;
   out_2706404973546492706[216] = 0.0;
   out_2706404973546492706[217] = 0.0;
   out_2706404973546492706[218] = 0.0;
   out_2706404973546492706[219] = 0.0;
   out_2706404973546492706[220] = 0.0;
   out_2706404973546492706[221] = 0.0;
   out_2706404973546492706[222] = 0.0;
   out_2706404973546492706[223] = 0.0;
   out_2706404973546492706[224] = 0.0;
   out_2706404973546492706[225] = 0.0;
   out_2706404973546492706[226] = 0.0;
   out_2706404973546492706[227] = 0.0;
   out_2706404973546492706[228] = 1.0;
   out_2706404973546492706[229] = 0.0;
   out_2706404973546492706[230] = 0.0;
   out_2706404973546492706[231] = 0.0;
   out_2706404973546492706[232] = 0.0;
   out_2706404973546492706[233] = 0.0;
   out_2706404973546492706[234] = 0.0;
   out_2706404973546492706[235] = 0.0;
   out_2706404973546492706[236] = 0.0;
   out_2706404973546492706[237] = 0.0;
   out_2706404973546492706[238] = 0.0;
   out_2706404973546492706[239] = 0.0;
   out_2706404973546492706[240] = 0.0;
   out_2706404973546492706[241] = 0.0;
   out_2706404973546492706[242] = 0.0;
   out_2706404973546492706[243] = 0.0;
   out_2706404973546492706[244] = 0.0;
   out_2706404973546492706[245] = 0.0;
   out_2706404973546492706[246] = 0.0;
   out_2706404973546492706[247] = 1.0;
   out_2706404973546492706[248] = 0.0;
   out_2706404973546492706[249] = 0.0;
   out_2706404973546492706[250] = 0.0;
   out_2706404973546492706[251] = 0.0;
   out_2706404973546492706[252] = 0.0;
   out_2706404973546492706[253] = 0.0;
   out_2706404973546492706[254] = 0.0;
   out_2706404973546492706[255] = 0.0;
   out_2706404973546492706[256] = 0.0;
   out_2706404973546492706[257] = 0.0;
   out_2706404973546492706[258] = 0.0;
   out_2706404973546492706[259] = 0.0;
   out_2706404973546492706[260] = 0.0;
   out_2706404973546492706[261] = 0.0;
   out_2706404973546492706[262] = 0.0;
   out_2706404973546492706[263] = 0.0;
   out_2706404973546492706[264] = 0.0;
   out_2706404973546492706[265] = 0.0;
   out_2706404973546492706[266] = 1.0;
   out_2706404973546492706[267] = 0.0;
   out_2706404973546492706[268] = 0.0;
   out_2706404973546492706[269] = 0.0;
   out_2706404973546492706[270] = 0.0;
   out_2706404973546492706[271] = 0.0;
   out_2706404973546492706[272] = 0.0;
   out_2706404973546492706[273] = 0.0;
   out_2706404973546492706[274] = 0.0;
   out_2706404973546492706[275] = 0.0;
   out_2706404973546492706[276] = 0.0;
   out_2706404973546492706[277] = 0.0;
   out_2706404973546492706[278] = 0.0;
   out_2706404973546492706[279] = 0.0;
   out_2706404973546492706[280] = 0.0;
   out_2706404973546492706[281] = 0.0;
   out_2706404973546492706[282] = 0.0;
   out_2706404973546492706[283] = 0.0;
   out_2706404973546492706[284] = 0.0;
   out_2706404973546492706[285] = 1.0;
   out_2706404973546492706[286] = 0.0;
   out_2706404973546492706[287] = 0.0;
   out_2706404973546492706[288] = 0.0;
   out_2706404973546492706[289] = 0.0;
   out_2706404973546492706[290] = 0.0;
   out_2706404973546492706[291] = 0.0;
   out_2706404973546492706[292] = 0.0;
   out_2706404973546492706[293] = 0.0;
   out_2706404973546492706[294] = 0.0;
   out_2706404973546492706[295] = 0.0;
   out_2706404973546492706[296] = 0.0;
   out_2706404973546492706[297] = 0.0;
   out_2706404973546492706[298] = 0.0;
   out_2706404973546492706[299] = 0.0;
   out_2706404973546492706[300] = 0.0;
   out_2706404973546492706[301] = 0.0;
   out_2706404973546492706[302] = 0.0;
   out_2706404973546492706[303] = 0.0;
   out_2706404973546492706[304] = 1.0;
   out_2706404973546492706[305] = 0.0;
   out_2706404973546492706[306] = 0.0;
   out_2706404973546492706[307] = 0.0;
   out_2706404973546492706[308] = 0.0;
   out_2706404973546492706[309] = 0.0;
   out_2706404973546492706[310] = 0.0;
   out_2706404973546492706[311] = 0.0;
   out_2706404973546492706[312] = 0.0;
   out_2706404973546492706[313] = 0.0;
   out_2706404973546492706[314] = 0.0;
   out_2706404973546492706[315] = 0.0;
   out_2706404973546492706[316] = 0.0;
   out_2706404973546492706[317] = 0.0;
   out_2706404973546492706[318] = 0.0;
   out_2706404973546492706[319] = 0.0;
   out_2706404973546492706[320] = 0.0;
   out_2706404973546492706[321] = 0.0;
   out_2706404973546492706[322] = 0.0;
   out_2706404973546492706[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_8021121987594943493) {
   out_8021121987594943493[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_8021121987594943493[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_8021121987594943493[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_8021121987594943493[3] = dt*state[12] + state[3];
   out_8021121987594943493[4] = dt*state[13] + state[4];
   out_8021121987594943493[5] = dt*state[14] + state[5];
   out_8021121987594943493[6] = state[6];
   out_8021121987594943493[7] = state[7];
   out_8021121987594943493[8] = state[8];
   out_8021121987594943493[9] = state[9];
   out_8021121987594943493[10] = state[10];
   out_8021121987594943493[11] = state[11];
   out_8021121987594943493[12] = state[12];
   out_8021121987594943493[13] = state[13];
   out_8021121987594943493[14] = state[14];
   out_8021121987594943493[15] = state[15];
   out_8021121987594943493[16] = state[16];
   out_8021121987594943493[17] = state[17];
}
void F_fun(double *state, double dt, double *out_7227122153728352053) {
   out_7227122153728352053[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7227122153728352053[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7227122153728352053[2] = 0;
   out_7227122153728352053[3] = 0;
   out_7227122153728352053[4] = 0;
   out_7227122153728352053[5] = 0;
   out_7227122153728352053[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7227122153728352053[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7227122153728352053[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7227122153728352053[9] = 0;
   out_7227122153728352053[10] = 0;
   out_7227122153728352053[11] = 0;
   out_7227122153728352053[12] = 0;
   out_7227122153728352053[13] = 0;
   out_7227122153728352053[14] = 0;
   out_7227122153728352053[15] = 0;
   out_7227122153728352053[16] = 0;
   out_7227122153728352053[17] = 0;
   out_7227122153728352053[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7227122153728352053[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7227122153728352053[20] = 0;
   out_7227122153728352053[21] = 0;
   out_7227122153728352053[22] = 0;
   out_7227122153728352053[23] = 0;
   out_7227122153728352053[24] = 0;
   out_7227122153728352053[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7227122153728352053[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7227122153728352053[27] = 0;
   out_7227122153728352053[28] = 0;
   out_7227122153728352053[29] = 0;
   out_7227122153728352053[30] = 0;
   out_7227122153728352053[31] = 0;
   out_7227122153728352053[32] = 0;
   out_7227122153728352053[33] = 0;
   out_7227122153728352053[34] = 0;
   out_7227122153728352053[35] = 0;
   out_7227122153728352053[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7227122153728352053[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7227122153728352053[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7227122153728352053[39] = 0;
   out_7227122153728352053[40] = 0;
   out_7227122153728352053[41] = 0;
   out_7227122153728352053[42] = 0;
   out_7227122153728352053[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7227122153728352053[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7227122153728352053[45] = 0;
   out_7227122153728352053[46] = 0;
   out_7227122153728352053[47] = 0;
   out_7227122153728352053[48] = 0;
   out_7227122153728352053[49] = 0;
   out_7227122153728352053[50] = 0;
   out_7227122153728352053[51] = 0;
   out_7227122153728352053[52] = 0;
   out_7227122153728352053[53] = 0;
   out_7227122153728352053[54] = 0;
   out_7227122153728352053[55] = 0;
   out_7227122153728352053[56] = 0;
   out_7227122153728352053[57] = 1;
   out_7227122153728352053[58] = 0;
   out_7227122153728352053[59] = 0;
   out_7227122153728352053[60] = 0;
   out_7227122153728352053[61] = 0;
   out_7227122153728352053[62] = 0;
   out_7227122153728352053[63] = 0;
   out_7227122153728352053[64] = 0;
   out_7227122153728352053[65] = 0;
   out_7227122153728352053[66] = dt;
   out_7227122153728352053[67] = 0;
   out_7227122153728352053[68] = 0;
   out_7227122153728352053[69] = 0;
   out_7227122153728352053[70] = 0;
   out_7227122153728352053[71] = 0;
   out_7227122153728352053[72] = 0;
   out_7227122153728352053[73] = 0;
   out_7227122153728352053[74] = 0;
   out_7227122153728352053[75] = 0;
   out_7227122153728352053[76] = 1;
   out_7227122153728352053[77] = 0;
   out_7227122153728352053[78] = 0;
   out_7227122153728352053[79] = 0;
   out_7227122153728352053[80] = 0;
   out_7227122153728352053[81] = 0;
   out_7227122153728352053[82] = 0;
   out_7227122153728352053[83] = 0;
   out_7227122153728352053[84] = 0;
   out_7227122153728352053[85] = dt;
   out_7227122153728352053[86] = 0;
   out_7227122153728352053[87] = 0;
   out_7227122153728352053[88] = 0;
   out_7227122153728352053[89] = 0;
   out_7227122153728352053[90] = 0;
   out_7227122153728352053[91] = 0;
   out_7227122153728352053[92] = 0;
   out_7227122153728352053[93] = 0;
   out_7227122153728352053[94] = 0;
   out_7227122153728352053[95] = 1;
   out_7227122153728352053[96] = 0;
   out_7227122153728352053[97] = 0;
   out_7227122153728352053[98] = 0;
   out_7227122153728352053[99] = 0;
   out_7227122153728352053[100] = 0;
   out_7227122153728352053[101] = 0;
   out_7227122153728352053[102] = 0;
   out_7227122153728352053[103] = 0;
   out_7227122153728352053[104] = dt;
   out_7227122153728352053[105] = 0;
   out_7227122153728352053[106] = 0;
   out_7227122153728352053[107] = 0;
   out_7227122153728352053[108] = 0;
   out_7227122153728352053[109] = 0;
   out_7227122153728352053[110] = 0;
   out_7227122153728352053[111] = 0;
   out_7227122153728352053[112] = 0;
   out_7227122153728352053[113] = 0;
   out_7227122153728352053[114] = 1;
   out_7227122153728352053[115] = 0;
   out_7227122153728352053[116] = 0;
   out_7227122153728352053[117] = 0;
   out_7227122153728352053[118] = 0;
   out_7227122153728352053[119] = 0;
   out_7227122153728352053[120] = 0;
   out_7227122153728352053[121] = 0;
   out_7227122153728352053[122] = 0;
   out_7227122153728352053[123] = 0;
   out_7227122153728352053[124] = 0;
   out_7227122153728352053[125] = 0;
   out_7227122153728352053[126] = 0;
   out_7227122153728352053[127] = 0;
   out_7227122153728352053[128] = 0;
   out_7227122153728352053[129] = 0;
   out_7227122153728352053[130] = 0;
   out_7227122153728352053[131] = 0;
   out_7227122153728352053[132] = 0;
   out_7227122153728352053[133] = 1;
   out_7227122153728352053[134] = 0;
   out_7227122153728352053[135] = 0;
   out_7227122153728352053[136] = 0;
   out_7227122153728352053[137] = 0;
   out_7227122153728352053[138] = 0;
   out_7227122153728352053[139] = 0;
   out_7227122153728352053[140] = 0;
   out_7227122153728352053[141] = 0;
   out_7227122153728352053[142] = 0;
   out_7227122153728352053[143] = 0;
   out_7227122153728352053[144] = 0;
   out_7227122153728352053[145] = 0;
   out_7227122153728352053[146] = 0;
   out_7227122153728352053[147] = 0;
   out_7227122153728352053[148] = 0;
   out_7227122153728352053[149] = 0;
   out_7227122153728352053[150] = 0;
   out_7227122153728352053[151] = 0;
   out_7227122153728352053[152] = 1;
   out_7227122153728352053[153] = 0;
   out_7227122153728352053[154] = 0;
   out_7227122153728352053[155] = 0;
   out_7227122153728352053[156] = 0;
   out_7227122153728352053[157] = 0;
   out_7227122153728352053[158] = 0;
   out_7227122153728352053[159] = 0;
   out_7227122153728352053[160] = 0;
   out_7227122153728352053[161] = 0;
   out_7227122153728352053[162] = 0;
   out_7227122153728352053[163] = 0;
   out_7227122153728352053[164] = 0;
   out_7227122153728352053[165] = 0;
   out_7227122153728352053[166] = 0;
   out_7227122153728352053[167] = 0;
   out_7227122153728352053[168] = 0;
   out_7227122153728352053[169] = 0;
   out_7227122153728352053[170] = 0;
   out_7227122153728352053[171] = 1;
   out_7227122153728352053[172] = 0;
   out_7227122153728352053[173] = 0;
   out_7227122153728352053[174] = 0;
   out_7227122153728352053[175] = 0;
   out_7227122153728352053[176] = 0;
   out_7227122153728352053[177] = 0;
   out_7227122153728352053[178] = 0;
   out_7227122153728352053[179] = 0;
   out_7227122153728352053[180] = 0;
   out_7227122153728352053[181] = 0;
   out_7227122153728352053[182] = 0;
   out_7227122153728352053[183] = 0;
   out_7227122153728352053[184] = 0;
   out_7227122153728352053[185] = 0;
   out_7227122153728352053[186] = 0;
   out_7227122153728352053[187] = 0;
   out_7227122153728352053[188] = 0;
   out_7227122153728352053[189] = 0;
   out_7227122153728352053[190] = 1;
   out_7227122153728352053[191] = 0;
   out_7227122153728352053[192] = 0;
   out_7227122153728352053[193] = 0;
   out_7227122153728352053[194] = 0;
   out_7227122153728352053[195] = 0;
   out_7227122153728352053[196] = 0;
   out_7227122153728352053[197] = 0;
   out_7227122153728352053[198] = 0;
   out_7227122153728352053[199] = 0;
   out_7227122153728352053[200] = 0;
   out_7227122153728352053[201] = 0;
   out_7227122153728352053[202] = 0;
   out_7227122153728352053[203] = 0;
   out_7227122153728352053[204] = 0;
   out_7227122153728352053[205] = 0;
   out_7227122153728352053[206] = 0;
   out_7227122153728352053[207] = 0;
   out_7227122153728352053[208] = 0;
   out_7227122153728352053[209] = 1;
   out_7227122153728352053[210] = 0;
   out_7227122153728352053[211] = 0;
   out_7227122153728352053[212] = 0;
   out_7227122153728352053[213] = 0;
   out_7227122153728352053[214] = 0;
   out_7227122153728352053[215] = 0;
   out_7227122153728352053[216] = 0;
   out_7227122153728352053[217] = 0;
   out_7227122153728352053[218] = 0;
   out_7227122153728352053[219] = 0;
   out_7227122153728352053[220] = 0;
   out_7227122153728352053[221] = 0;
   out_7227122153728352053[222] = 0;
   out_7227122153728352053[223] = 0;
   out_7227122153728352053[224] = 0;
   out_7227122153728352053[225] = 0;
   out_7227122153728352053[226] = 0;
   out_7227122153728352053[227] = 0;
   out_7227122153728352053[228] = 1;
   out_7227122153728352053[229] = 0;
   out_7227122153728352053[230] = 0;
   out_7227122153728352053[231] = 0;
   out_7227122153728352053[232] = 0;
   out_7227122153728352053[233] = 0;
   out_7227122153728352053[234] = 0;
   out_7227122153728352053[235] = 0;
   out_7227122153728352053[236] = 0;
   out_7227122153728352053[237] = 0;
   out_7227122153728352053[238] = 0;
   out_7227122153728352053[239] = 0;
   out_7227122153728352053[240] = 0;
   out_7227122153728352053[241] = 0;
   out_7227122153728352053[242] = 0;
   out_7227122153728352053[243] = 0;
   out_7227122153728352053[244] = 0;
   out_7227122153728352053[245] = 0;
   out_7227122153728352053[246] = 0;
   out_7227122153728352053[247] = 1;
   out_7227122153728352053[248] = 0;
   out_7227122153728352053[249] = 0;
   out_7227122153728352053[250] = 0;
   out_7227122153728352053[251] = 0;
   out_7227122153728352053[252] = 0;
   out_7227122153728352053[253] = 0;
   out_7227122153728352053[254] = 0;
   out_7227122153728352053[255] = 0;
   out_7227122153728352053[256] = 0;
   out_7227122153728352053[257] = 0;
   out_7227122153728352053[258] = 0;
   out_7227122153728352053[259] = 0;
   out_7227122153728352053[260] = 0;
   out_7227122153728352053[261] = 0;
   out_7227122153728352053[262] = 0;
   out_7227122153728352053[263] = 0;
   out_7227122153728352053[264] = 0;
   out_7227122153728352053[265] = 0;
   out_7227122153728352053[266] = 1;
   out_7227122153728352053[267] = 0;
   out_7227122153728352053[268] = 0;
   out_7227122153728352053[269] = 0;
   out_7227122153728352053[270] = 0;
   out_7227122153728352053[271] = 0;
   out_7227122153728352053[272] = 0;
   out_7227122153728352053[273] = 0;
   out_7227122153728352053[274] = 0;
   out_7227122153728352053[275] = 0;
   out_7227122153728352053[276] = 0;
   out_7227122153728352053[277] = 0;
   out_7227122153728352053[278] = 0;
   out_7227122153728352053[279] = 0;
   out_7227122153728352053[280] = 0;
   out_7227122153728352053[281] = 0;
   out_7227122153728352053[282] = 0;
   out_7227122153728352053[283] = 0;
   out_7227122153728352053[284] = 0;
   out_7227122153728352053[285] = 1;
   out_7227122153728352053[286] = 0;
   out_7227122153728352053[287] = 0;
   out_7227122153728352053[288] = 0;
   out_7227122153728352053[289] = 0;
   out_7227122153728352053[290] = 0;
   out_7227122153728352053[291] = 0;
   out_7227122153728352053[292] = 0;
   out_7227122153728352053[293] = 0;
   out_7227122153728352053[294] = 0;
   out_7227122153728352053[295] = 0;
   out_7227122153728352053[296] = 0;
   out_7227122153728352053[297] = 0;
   out_7227122153728352053[298] = 0;
   out_7227122153728352053[299] = 0;
   out_7227122153728352053[300] = 0;
   out_7227122153728352053[301] = 0;
   out_7227122153728352053[302] = 0;
   out_7227122153728352053[303] = 0;
   out_7227122153728352053[304] = 1;
   out_7227122153728352053[305] = 0;
   out_7227122153728352053[306] = 0;
   out_7227122153728352053[307] = 0;
   out_7227122153728352053[308] = 0;
   out_7227122153728352053[309] = 0;
   out_7227122153728352053[310] = 0;
   out_7227122153728352053[311] = 0;
   out_7227122153728352053[312] = 0;
   out_7227122153728352053[313] = 0;
   out_7227122153728352053[314] = 0;
   out_7227122153728352053[315] = 0;
   out_7227122153728352053[316] = 0;
   out_7227122153728352053[317] = 0;
   out_7227122153728352053[318] = 0;
   out_7227122153728352053[319] = 0;
   out_7227122153728352053[320] = 0;
   out_7227122153728352053[321] = 0;
   out_7227122153728352053[322] = 0;
   out_7227122153728352053[323] = 1;
}
void h_4(double *state, double *unused, double *out_2983260279006955628) {
   out_2983260279006955628[0] = state[6] + state[9];
   out_2983260279006955628[1] = state[7] + state[10];
   out_2983260279006955628[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_1508457491663594602) {
   out_1508457491663594602[0] = 0;
   out_1508457491663594602[1] = 0;
   out_1508457491663594602[2] = 0;
   out_1508457491663594602[3] = 0;
   out_1508457491663594602[4] = 0;
   out_1508457491663594602[5] = 0;
   out_1508457491663594602[6] = 1;
   out_1508457491663594602[7] = 0;
   out_1508457491663594602[8] = 0;
   out_1508457491663594602[9] = 1;
   out_1508457491663594602[10] = 0;
   out_1508457491663594602[11] = 0;
   out_1508457491663594602[12] = 0;
   out_1508457491663594602[13] = 0;
   out_1508457491663594602[14] = 0;
   out_1508457491663594602[15] = 0;
   out_1508457491663594602[16] = 0;
   out_1508457491663594602[17] = 0;
   out_1508457491663594602[18] = 0;
   out_1508457491663594602[19] = 0;
   out_1508457491663594602[20] = 0;
   out_1508457491663594602[21] = 0;
   out_1508457491663594602[22] = 0;
   out_1508457491663594602[23] = 0;
   out_1508457491663594602[24] = 0;
   out_1508457491663594602[25] = 1;
   out_1508457491663594602[26] = 0;
   out_1508457491663594602[27] = 0;
   out_1508457491663594602[28] = 1;
   out_1508457491663594602[29] = 0;
   out_1508457491663594602[30] = 0;
   out_1508457491663594602[31] = 0;
   out_1508457491663594602[32] = 0;
   out_1508457491663594602[33] = 0;
   out_1508457491663594602[34] = 0;
   out_1508457491663594602[35] = 0;
   out_1508457491663594602[36] = 0;
   out_1508457491663594602[37] = 0;
   out_1508457491663594602[38] = 0;
   out_1508457491663594602[39] = 0;
   out_1508457491663594602[40] = 0;
   out_1508457491663594602[41] = 0;
   out_1508457491663594602[42] = 0;
   out_1508457491663594602[43] = 0;
   out_1508457491663594602[44] = 1;
   out_1508457491663594602[45] = 0;
   out_1508457491663594602[46] = 0;
   out_1508457491663594602[47] = 1;
   out_1508457491663594602[48] = 0;
   out_1508457491663594602[49] = 0;
   out_1508457491663594602[50] = 0;
   out_1508457491663594602[51] = 0;
   out_1508457491663594602[52] = 0;
   out_1508457491663594602[53] = 0;
}
void h_10(double *state, double *unused, double *out_3015440585028748272) {
   out_3015440585028748272[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_3015440585028748272[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_3015440585028748272[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_5727908315932970387) {
   out_5727908315932970387[0] = 0;
   out_5727908315932970387[1] = 9.8100000000000005*cos(state[1]);
   out_5727908315932970387[2] = 0;
   out_5727908315932970387[3] = 0;
   out_5727908315932970387[4] = -state[8];
   out_5727908315932970387[5] = state[7];
   out_5727908315932970387[6] = 0;
   out_5727908315932970387[7] = state[5];
   out_5727908315932970387[8] = -state[4];
   out_5727908315932970387[9] = 0;
   out_5727908315932970387[10] = 0;
   out_5727908315932970387[11] = 0;
   out_5727908315932970387[12] = 1;
   out_5727908315932970387[13] = 0;
   out_5727908315932970387[14] = 0;
   out_5727908315932970387[15] = 1;
   out_5727908315932970387[16] = 0;
   out_5727908315932970387[17] = 0;
   out_5727908315932970387[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_5727908315932970387[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_5727908315932970387[20] = 0;
   out_5727908315932970387[21] = state[8];
   out_5727908315932970387[22] = 0;
   out_5727908315932970387[23] = -state[6];
   out_5727908315932970387[24] = -state[5];
   out_5727908315932970387[25] = 0;
   out_5727908315932970387[26] = state[3];
   out_5727908315932970387[27] = 0;
   out_5727908315932970387[28] = 0;
   out_5727908315932970387[29] = 0;
   out_5727908315932970387[30] = 0;
   out_5727908315932970387[31] = 1;
   out_5727908315932970387[32] = 0;
   out_5727908315932970387[33] = 0;
   out_5727908315932970387[34] = 1;
   out_5727908315932970387[35] = 0;
   out_5727908315932970387[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_5727908315932970387[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_5727908315932970387[38] = 0;
   out_5727908315932970387[39] = -state[7];
   out_5727908315932970387[40] = state[6];
   out_5727908315932970387[41] = 0;
   out_5727908315932970387[42] = state[4];
   out_5727908315932970387[43] = -state[3];
   out_5727908315932970387[44] = 0;
   out_5727908315932970387[45] = 0;
   out_5727908315932970387[46] = 0;
   out_5727908315932970387[47] = 0;
   out_5727908315932970387[48] = 0;
   out_5727908315932970387[49] = 0;
   out_5727908315932970387[50] = 1;
   out_5727908315932970387[51] = 0;
   out_5727908315932970387[52] = 0;
   out_5727908315932970387[53] = 1;
}
void h_13(double *state, double *unused, double *out_9104184477344786467) {
   out_9104184477344786467[0] = state[3];
   out_9104184477344786467[1] = state[4];
   out_9104184477344786467[2] = state[5];
}
void H_13(double *state, double *unused, double *out_5342212954966118626) {
   out_5342212954966118626[0] = 0;
   out_5342212954966118626[1] = 0;
   out_5342212954966118626[2] = 0;
   out_5342212954966118626[3] = 1;
   out_5342212954966118626[4] = 0;
   out_5342212954966118626[5] = 0;
   out_5342212954966118626[6] = 0;
   out_5342212954966118626[7] = 0;
   out_5342212954966118626[8] = 0;
   out_5342212954966118626[9] = 0;
   out_5342212954966118626[10] = 0;
   out_5342212954966118626[11] = 0;
   out_5342212954966118626[12] = 0;
   out_5342212954966118626[13] = 0;
   out_5342212954966118626[14] = 0;
   out_5342212954966118626[15] = 0;
   out_5342212954966118626[16] = 0;
   out_5342212954966118626[17] = 0;
   out_5342212954966118626[18] = 0;
   out_5342212954966118626[19] = 0;
   out_5342212954966118626[20] = 0;
   out_5342212954966118626[21] = 0;
   out_5342212954966118626[22] = 1;
   out_5342212954966118626[23] = 0;
   out_5342212954966118626[24] = 0;
   out_5342212954966118626[25] = 0;
   out_5342212954966118626[26] = 0;
   out_5342212954966118626[27] = 0;
   out_5342212954966118626[28] = 0;
   out_5342212954966118626[29] = 0;
   out_5342212954966118626[30] = 0;
   out_5342212954966118626[31] = 0;
   out_5342212954966118626[32] = 0;
   out_5342212954966118626[33] = 0;
   out_5342212954966118626[34] = 0;
   out_5342212954966118626[35] = 0;
   out_5342212954966118626[36] = 0;
   out_5342212954966118626[37] = 0;
   out_5342212954966118626[38] = 0;
   out_5342212954966118626[39] = 0;
   out_5342212954966118626[40] = 0;
   out_5342212954966118626[41] = 1;
   out_5342212954966118626[42] = 0;
   out_5342212954966118626[43] = 0;
   out_5342212954966118626[44] = 0;
   out_5342212954966118626[45] = 0;
   out_5342212954966118626[46] = 0;
   out_5342212954966118626[47] = 0;
   out_5342212954966118626[48] = 0;
   out_5342212954966118626[49] = 0;
   out_5342212954966118626[50] = 0;
   out_5342212954966118626[51] = 0;
   out_5342212954966118626[52] = 0;
   out_5342212954966118626[53] = 0;
}
void h_14(double *state, double *unused, double *out_3188935125283398652) {
   out_3188935125283398652[0] = state[6];
   out_3188935125283398652[1] = state[7];
   out_3188935125283398652[2] = state[8];
}
void H_14(double *state, double *unused, double *out_4591245923958966898) {
   out_4591245923958966898[0] = 0;
   out_4591245923958966898[1] = 0;
   out_4591245923958966898[2] = 0;
   out_4591245923958966898[3] = 0;
   out_4591245923958966898[4] = 0;
   out_4591245923958966898[5] = 0;
   out_4591245923958966898[6] = 1;
   out_4591245923958966898[7] = 0;
   out_4591245923958966898[8] = 0;
   out_4591245923958966898[9] = 0;
   out_4591245923958966898[10] = 0;
   out_4591245923958966898[11] = 0;
   out_4591245923958966898[12] = 0;
   out_4591245923958966898[13] = 0;
   out_4591245923958966898[14] = 0;
   out_4591245923958966898[15] = 0;
   out_4591245923958966898[16] = 0;
   out_4591245923958966898[17] = 0;
   out_4591245923958966898[18] = 0;
   out_4591245923958966898[19] = 0;
   out_4591245923958966898[20] = 0;
   out_4591245923958966898[21] = 0;
   out_4591245923958966898[22] = 0;
   out_4591245923958966898[23] = 0;
   out_4591245923958966898[24] = 0;
   out_4591245923958966898[25] = 1;
   out_4591245923958966898[26] = 0;
   out_4591245923958966898[27] = 0;
   out_4591245923958966898[28] = 0;
   out_4591245923958966898[29] = 0;
   out_4591245923958966898[30] = 0;
   out_4591245923958966898[31] = 0;
   out_4591245923958966898[32] = 0;
   out_4591245923958966898[33] = 0;
   out_4591245923958966898[34] = 0;
   out_4591245923958966898[35] = 0;
   out_4591245923958966898[36] = 0;
   out_4591245923958966898[37] = 0;
   out_4591245923958966898[38] = 0;
   out_4591245923958966898[39] = 0;
   out_4591245923958966898[40] = 0;
   out_4591245923958966898[41] = 0;
   out_4591245923958966898[42] = 0;
   out_4591245923958966898[43] = 0;
   out_4591245923958966898[44] = 1;
   out_4591245923958966898[45] = 0;
   out_4591245923958966898[46] = 0;
   out_4591245923958966898[47] = 0;
   out_4591245923958966898[48] = 0;
   out_4591245923958966898[49] = 0;
   out_4591245923958966898[50] = 0;
   out_4591245923958966898[51] = 0;
   out_4591245923958966898[52] = 0;
   out_4591245923958966898[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_1244775790324309153) {
  err_fun(nom_x, delta_x, out_1244775790324309153);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5958263193900381967) {
  inv_err_fun(nom_x, true_x, out_5958263193900381967);
}
void pose_H_mod_fun(double *state, double *out_2706404973546492706) {
  H_mod_fun(state, out_2706404973546492706);
}
void pose_f_fun(double *state, double dt, double *out_8021121987594943493) {
  f_fun(state,  dt, out_8021121987594943493);
}
void pose_F_fun(double *state, double dt, double *out_7227122153728352053) {
  F_fun(state,  dt, out_7227122153728352053);
}
void pose_h_4(double *state, double *unused, double *out_2983260279006955628) {
  h_4(state, unused, out_2983260279006955628);
}
void pose_H_4(double *state, double *unused, double *out_1508457491663594602) {
  H_4(state, unused, out_1508457491663594602);
}
void pose_h_10(double *state, double *unused, double *out_3015440585028748272) {
  h_10(state, unused, out_3015440585028748272);
}
void pose_H_10(double *state, double *unused, double *out_5727908315932970387) {
  H_10(state, unused, out_5727908315932970387);
}
void pose_h_13(double *state, double *unused, double *out_9104184477344786467) {
  h_13(state, unused, out_9104184477344786467);
}
void pose_H_13(double *state, double *unused, double *out_5342212954966118626) {
  H_13(state, unused, out_5342212954966118626);
}
void pose_h_14(double *state, double *unused, double *out_3188935125283398652) {
  h_14(state, unused, out_3188935125283398652);
}
void pose_H_14(double *state, double *unused, double *out_4591245923958966898) {
  H_14(state, unused, out_4591245923958966898);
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
