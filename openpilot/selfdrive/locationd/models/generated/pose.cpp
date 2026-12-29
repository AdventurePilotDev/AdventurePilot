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
void err_fun(double *nom_x, double *delta_x, double *out_7306137406364930013) {
   out_7306137406364930013[0] = delta_x[0] + nom_x[0];
   out_7306137406364930013[1] = delta_x[1] + nom_x[1];
   out_7306137406364930013[2] = delta_x[2] + nom_x[2];
   out_7306137406364930013[3] = delta_x[3] + nom_x[3];
   out_7306137406364930013[4] = delta_x[4] + nom_x[4];
   out_7306137406364930013[5] = delta_x[5] + nom_x[5];
   out_7306137406364930013[6] = delta_x[6] + nom_x[6];
   out_7306137406364930013[7] = delta_x[7] + nom_x[7];
   out_7306137406364930013[8] = delta_x[8] + nom_x[8];
   out_7306137406364930013[9] = delta_x[9] + nom_x[9];
   out_7306137406364930013[10] = delta_x[10] + nom_x[10];
   out_7306137406364930013[11] = delta_x[11] + nom_x[11];
   out_7306137406364930013[12] = delta_x[12] + nom_x[12];
   out_7306137406364930013[13] = delta_x[13] + nom_x[13];
   out_7306137406364930013[14] = delta_x[14] + nom_x[14];
   out_7306137406364930013[15] = delta_x[15] + nom_x[15];
   out_7306137406364930013[16] = delta_x[16] + nom_x[16];
   out_7306137406364930013[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7731985541572101803) {
   out_7731985541572101803[0] = -nom_x[0] + true_x[0];
   out_7731985541572101803[1] = -nom_x[1] + true_x[1];
   out_7731985541572101803[2] = -nom_x[2] + true_x[2];
   out_7731985541572101803[3] = -nom_x[3] + true_x[3];
   out_7731985541572101803[4] = -nom_x[4] + true_x[4];
   out_7731985541572101803[5] = -nom_x[5] + true_x[5];
   out_7731985541572101803[6] = -nom_x[6] + true_x[6];
   out_7731985541572101803[7] = -nom_x[7] + true_x[7];
   out_7731985541572101803[8] = -nom_x[8] + true_x[8];
   out_7731985541572101803[9] = -nom_x[9] + true_x[9];
   out_7731985541572101803[10] = -nom_x[10] + true_x[10];
   out_7731985541572101803[11] = -nom_x[11] + true_x[11];
   out_7731985541572101803[12] = -nom_x[12] + true_x[12];
   out_7731985541572101803[13] = -nom_x[13] + true_x[13];
   out_7731985541572101803[14] = -nom_x[14] + true_x[14];
   out_7731985541572101803[15] = -nom_x[15] + true_x[15];
   out_7731985541572101803[16] = -nom_x[16] + true_x[16];
   out_7731985541572101803[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_2357892514343662519) {
   out_2357892514343662519[0] = 1.0;
   out_2357892514343662519[1] = 0.0;
   out_2357892514343662519[2] = 0.0;
   out_2357892514343662519[3] = 0.0;
   out_2357892514343662519[4] = 0.0;
   out_2357892514343662519[5] = 0.0;
   out_2357892514343662519[6] = 0.0;
   out_2357892514343662519[7] = 0.0;
   out_2357892514343662519[8] = 0.0;
   out_2357892514343662519[9] = 0.0;
   out_2357892514343662519[10] = 0.0;
   out_2357892514343662519[11] = 0.0;
   out_2357892514343662519[12] = 0.0;
   out_2357892514343662519[13] = 0.0;
   out_2357892514343662519[14] = 0.0;
   out_2357892514343662519[15] = 0.0;
   out_2357892514343662519[16] = 0.0;
   out_2357892514343662519[17] = 0.0;
   out_2357892514343662519[18] = 0.0;
   out_2357892514343662519[19] = 1.0;
   out_2357892514343662519[20] = 0.0;
   out_2357892514343662519[21] = 0.0;
   out_2357892514343662519[22] = 0.0;
   out_2357892514343662519[23] = 0.0;
   out_2357892514343662519[24] = 0.0;
   out_2357892514343662519[25] = 0.0;
   out_2357892514343662519[26] = 0.0;
   out_2357892514343662519[27] = 0.0;
   out_2357892514343662519[28] = 0.0;
   out_2357892514343662519[29] = 0.0;
   out_2357892514343662519[30] = 0.0;
   out_2357892514343662519[31] = 0.0;
   out_2357892514343662519[32] = 0.0;
   out_2357892514343662519[33] = 0.0;
   out_2357892514343662519[34] = 0.0;
   out_2357892514343662519[35] = 0.0;
   out_2357892514343662519[36] = 0.0;
   out_2357892514343662519[37] = 0.0;
   out_2357892514343662519[38] = 1.0;
   out_2357892514343662519[39] = 0.0;
   out_2357892514343662519[40] = 0.0;
   out_2357892514343662519[41] = 0.0;
   out_2357892514343662519[42] = 0.0;
   out_2357892514343662519[43] = 0.0;
   out_2357892514343662519[44] = 0.0;
   out_2357892514343662519[45] = 0.0;
   out_2357892514343662519[46] = 0.0;
   out_2357892514343662519[47] = 0.0;
   out_2357892514343662519[48] = 0.0;
   out_2357892514343662519[49] = 0.0;
   out_2357892514343662519[50] = 0.0;
   out_2357892514343662519[51] = 0.0;
   out_2357892514343662519[52] = 0.0;
   out_2357892514343662519[53] = 0.0;
   out_2357892514343662519[54] = 0.0;
   out_2357892514343662519[55] = 0.0;
   out_2357892514343662519[56] = 0.0;
   out_2357892514343662519[57] = 1.0;
   out_2357892514343662519[58] = 0.0;
   out_2357892514343662519[59] = 0.0;
   out_2357892514343662519[60] = 0.0;
   out_2357892514343662519[61] = 0.0;
   out_2357892514343662519[62] = 0.0;
   out_2357892514343662519[63] = 0.0;
   out_2357892514343662519[64] = 0.0;
   out_2357892514343662519[65] = 0.0;
   out_2357892514343662519[66] = 0.0;
   out_2357892514343662519[67] = 0.0;
   out_2357892514343662519[68] = 0.0;
   out_2357892514343662519[69] = 0.0;
   out_2357892514343662519[70] = 0.0;
   out_2357892514343662519[71] = 0.0;
   out_2357892514343662519[72] = 0.0;
   out_2357892514343662519[73] = 0.0;
   out_2357892514343662519[74] = 0.0;
   out_2357892514343662519[75] = 0.0;
   out_2357892514343662519[76] = 1.0;
   out_2357892514343662519[77] = 0.0;
   out_2357892514343662519[78] = 0.0;
   out_2357892514343662519[79] = 0.0;
   out_2357892514343662519[80] = 0.0;
   out_2357892514343662519[81] = 0.0;
   out_2357892514343662519[82] = 0.0;
   out_2357892514343662519[83] = 0.0;
   out_2357892514343662519[84] = 0.0;
   out_2357892514343662519[85] = 0.0;
   out_2357892514343662519[86] = 0.0;
   out_2357892514343662519[87] = 0.0;
   out_2357892514343662519[88] = 0.0;
   out_2357892514343662519[89] = 0.0;
   out_2357892514343662519[90] = 0.0;
   out_2357892514343662519[91] = 0.0;
   out_2357892514343662519[92] = 0.0;
   out_2357892514343662519[93] = 0.0;
   out_2357892514343662519[94] = 0.0;
   out_2357892514343662519[95] = 1.0;
   out_2357892514343662519[96] = 0.0;
   out_2357892514343662519[97] = 0.0;
   out_2357892514343662519[98] = 0.0;
   out_2357892514343662519[99] = 0.0;
   out_2357892514343662519[100] = 0.0;
   out_2357892514343662519[101] = 0.0;
   out_2357892514343662519[102] = 0.0;
   out_2357892514343662519[103] = 0.0;
   out_2357892514343662519[104] = 0.0;
   out_2357892514343662519[105] = 0.0;
   out_2357892514343662519[106] = 0.0;
   out_2357892514343662519[107] = 0.0;
   out_2357892514343662519[108] = 0.0;
   out_2357892514343662519[109] = 0.0;
   out_2357892514343662519[110] = 0.0;
   out_2357892514343662519[111] = 0.0;
   out_2357892514343662519[112] = 0.0;
   out_2357892514343662519[113] = 0.0;
   out_2357892514343662519[114] = 1.0;
   out_2357892514343662519[115] = 0.0;
   out_2357892514343662519[116] = 0.0;
   out_2357892514343662519[117] = 0.0;
   out_2357892514343662519[118] = 0.0;
   out_2357892514343662519[119] = 0.0;
   out_2357892514343662519[120] = 0.0;
   out_2357892514343662519[121] = 0.0;
   out_2357892514343662519[122] = 0.0;
   out_2357892514343662519[123] = 0.0;
   out_2357892514343662519[124] = 0.0;
   out_2357892514343662519[125] = 0.0;
   out_2357892514343662519[126] = 0.0;
   out_2357892514343662519[127] = 0.0;
   out_2357892514343662519[128] = 0.0;
   out_2357892514343662519[129] = 0.0;
   out_2357892514343662519[130] = 0.0;
   out_2357892514343662519[131] = 0.0;
   out_2357892514343662519[132] = 0.0;
   out_2357892514343662519[133] = 1.0;
   out_2357892514343662519[134] = 0.0;
   out_2357892514343662519[135] = 0.0;
   out_2357892514343662519[136] = 0.0;
   out_2357892514343662519[137] = 0.0;
   out_2357892514343662519[138] = 0.0;
   out_2357892514343662519[139] = 0.0;
   out_2357892514343662519[140] = 0.0;
   out_2357892514343662519[141] = 0.0;
   out_2357892514343662519[142] = 0.0;
   out_2357892514343662519[143] = 0.0;
   out_2357892514343662519[144] = 0.0;
   out_2357892514343662519[145] = 0.0;
   out_2357892514343662519[146] = 0.0;
   out_2357892514343662519[147] = 0.0;
   out_2357892514343662519[148] = 0.0;
   out_2357892514343662519[149] = 0.0;
   out_2357892514343662519[150] = 0.0;
   out_2357892514343662519[151] = 0.0;
   out_2357892514343662519[152] = 1.0;
   out_2357892514343662519[153] = 0.0;
   out_2357892514343662519[154] = 0.0;
   out_2357892514343662519[155] = 0.0;
   out_2357892514343662519[156] = 0.0;
   out_2357892514343662519[157] = 0.0;
   out_2357892514343662519[158] = 0.0;
   out_2357892514343662519[159] = 0.0;
   out_2357892514343662519[160] = 0.0;
   out_2357892514343662519[161] = 0.0;
   out_2357892514343662519[162] = 0.0;
   out_2357892514343662519[163] = 0.0;
   out_2357892514343662519[164] = 0.0;
   out_2357892514343662519[165] = 0.0;
   out_2357892514343662519[166] = 0.0;
   out_2357892514343662519[167] = 0.0;
   out_2357892514343662519[168] = 0.0;
   out_2357892514343662519[169] = 0.0;
   out_2357892514343662519[170] = 0.0;
   out_2357892514343662519[171] = 1.0;
   out_2357892514343662519[172] = 0.0;
   out_2357892514343662519[173] = 0.0;
   out_2357892514343662519[174] = 0.0;
   out_2357892514343662519[175] = 0.0;
   out_2357892514343662519[176] = 0.0;
   out_2357892514343662519[177] = 0.0;
   out_2357892514343662519[178] = 0.0;
   out_2357892514343662519[179] = 0.0;
   out_2357892514343662519[180] = 0.0;
   out_2357892514343662519[181] = 0.0;
   out_2357892514343662519[182] = 0.0;
   out_2357892514343662519[183] = 0.0;
   out_2357892514343662519[184] = 0.0;
   out_2357892514343662519[185] = 0.0;
   out_2357892514343662519[186] = 0.0;
   out_2357892514343662519[187] = 0.0;
   out_2357892514343662519[188] = 0.0;
   out_2357892514343662519[189] = 0.0;
   out_2357892514343662519[190] = 1.0;
   out_2357892514343662519[191] = 0.0;
   out_2357892514343662519[192] = 0.0;
   out_2357892514343662519[193] = 0.0;
   out_2357892514343662519[194] = 0.0;
   out_2357892514343662519[195] = 0.0;
   out_2357892514343662519[196] = 0.0;
   out_2357892514343662519[197] = 0.0;
   out_2357892514343662519[198] = 0.0;
   out_2357892514343662519[199] = 0.0;
   out_2357892514343662519[200] = 0.0;
   out_2357892514343662519[201] = 0.0;
   out_2357892514343662519[202] = 0.0;
   out_2357892514343662519[203] = 0.0;
   out_2357892514343662519[204] = 0.0;
   out_2357892514343662519[205] = 0.0;
   out_2357892514343662519[206] = 0.0;
   out_2357892514343662519[207] = 0.0;
   out_2357892514343662519[208] = 0.0;
   out_2357892514343662519[209] = 1.0;
   out_2357892514343662519[210] = 0.0;
   out_2357892514343662519[211] = 0.0;
   out_2357892514343662519[212] = 0.0;
   out_2357892514343662519[213] = 0.0;
   out_2357892514343662519[214] = 0.0;
   out_2357892514343662519[215] = 0.0;
   out_2357892514343662519[216] = 0.0;
   out_2357892514343662519[217] = 0.0;
   out_2357892514343662519[218] = 0.0;
   out_2357892514343662519[219] = 0.0;
   out_2357892514343662519[220] = 0.0;
   out_2357892514343662519[221] = 0.0;
   out_2357892514343662519[222] = 0.0;
   out_2357892514343662519[223] = 0.0;
   out_2357892514343662519[224] = 0.0;
   out_2357892514343662519[225] = 0.0;
   out_2357892514343662519[226] = 0.0;
   out_2357892514343662519[227] = 0.0;
   out_2357892514343662519[228] = 1.0;
   out_2357892514343662519[229] = 0.0;
   out_2357892514343662519[230] = 0.0;
   out_2357892514343662519[231] = 0.0;
   out_2357892514343662519[232] = 0.0;
   out_2357892514343662519[233] = 0.0;
   out_2357892514343662519[234] = 0.0;
   out_2357892514343662519[235] = 0.0;
   out_2357892514343662519[236] = 0.0;
   out_2357892514343662519[237] = 0.0;
   out_2357892514343662519[238] = 0.0;
   out_2357892514343662519[239] = 0.0;
   out_2357892514343662519[240] = 0.0;
   out_2357892514343662519[241] = 0.0;
   out_2357892514343662519[242] = 0.0;
   out_2357892514343662519[243] = 0.0;
   out_2357892514343662519[244] = 0.0;
   out_2357892514343662519[245] = 0.0;
   out_2357892514343662519[246] = 0.0;
   out_2357892514343662519[247] = 1.0;
   out_2357892514343662519[248] = 0.0;
   out_2357892514343662519[249] = 0.0;
   out_2357892514343662519[250] = 0.0;
   out_2357892514343662519[251] = 0.0;
   out_2357892514343662519[252] = 0.0;
   out_2357892514343662519[253] = 0.0;
   out_2357892514343662519[254] = 0.0;
   out_2357892514343662519[255] = 0.0;
   out_2357892514343662519[256] = 0.0;
   out_2357892514343662519[257] = 0.0;
   out_2357892514343662519[258] = 0.0;
   out_2357892514343662519[259] = 0.0;
   out_2357892514343662519[260] = 0.0;
   out_2357892514343662519[261] = 0.0;
   out_2357892514343662519[262] = 0.0;
   out_2357892514343662519[263] = 0.0;
   out_2357892514343662519[264] = 0.0;
   out_2357892514343662519[265] = 0.0;
   out_2357892514343662519[266] = 1.0;
   out_2357892514343662519[267] = 0.0;
   out_2357892514343662519[268] = 0.0;
   out_2357892514343662519[269] = 0.0;
   out_2357892514343662519[270] = 0.0;
   out_2357892514343662519[271] = 0.0;
   out_2357892514343662519[272] = 0.0;
   out_2357892514343662519[273] = 0.0;
   out_2357892514343662519[274] = 0.0;
   out_2357892514343662519[275] = 0.0;
   out_2357892514343662519[276] = 0.0;
   out_2357892514343662519[277] = 0.0;
   out_2357892514343662519[278] = 0.0;
   out_2357892514343662519[279] = 0.0;
   out_2357892514343662519[280] = 0.0;
   out_2357892514343662519[281] = 0.0;
   out_2357892514343662519[282] = 0.0;
   out_2357892514343662519[283] = 0.0;
   out_2357892514343662519[284] = 0.0;
   out_2357892514343662519[285] = 1.0;
   out_2357892514343662519[286] = 0.0;
   out_2357892514343662519[287] = 0.0;
   out_2357892514343662519[288] = 0.0;
   out_2357892514343662519[289] = 0.0;
   out_2357892514343662519[290] = 0.0;
   out_2357892514343662519[291] = 0.0;
   out_2357892514343662519[292] = 0.0;
   out_2357892514343662519[293] = 0.0;
   out_2357892514343662519[294] = 0.0;
   out_2357892514343662519[295] = 0.0;
   out_2357892514343662519[296] = 0.0;
   out_2357892514343662519[297] = 0.0;
   out_2357892514343662519[298] = 0.0;
   out_2357892514343662519[299] = 0.0;
   out_2357892514343662519[300] = 0.0;
   out_2357892514343662519[301] = 0.0;
   out_2357892514343662519[302] = 0.0;
   out_2357892514343662519[303] = 0.0;
   out_2357892514343662519[304] = 1.0;
   out_2357892514343662519[305] = 0.0;
   out_2357892514343662519[306] = 0.0;
   out_2357892514343662519[307] = 0.0;
   out_2357892514343662519[308] = 0.0;
   out_2357892514343662519[309] = 0.0;
   out_2357892514343662519[310] = 0.0;
   out_2357892514343662519[311] = 0.0;
   out_2357892514343662519[312] = 0.0;
   out_2357892514343662519[313] = 0.0;
   out_2357892514343662519[314] = 0.0;
   out_2357892514343662519[315] = 0.0;
   out_2357892514343662519[316] = 0.0;
   out_2357892514343662519[317] = 0.0;
   out_2357892514343662519[318] = 0.0;
   out_2357892514343662519[319] = 0.0;
   out_2357892514343662519[320] = 0.0;
   out_2357892514343662519[321] = 0.0;
   out_2357892514343662519[322] = 0.0;
   out_2357892514343662519[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_9209317393000621669) {
   out_9209317393000621669[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_9209317393000621669[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_9209317393000621669[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_9209317393000621669[3] = dt*state[12] + state[3];
   out_9209317393000621669[4] = dt*state[13] + state[4];
   out_9209317393000621669[5] = dt*state[14] + state[5];
   out_9209317393000621669[6] = state[6];
   out_9209317393000621669[7] = state[7];
   out_9209317393000621669[8] = state[8];
   out_9209317393000621669[9] = state[9];
   out_9209317393000621669[10] = state[10];
   out_9209317393000621669[11] = state[11];
   out_9209317393000621669[12] = state[12];
   out_9209317393000621669[13] = state[13];
   out_9209317393000621669[14] = state[14];
   out_9209317393000621669[15] = state[15];
   out_9209317393000621669[16] = state[16];
   out_9209317393000621669[17] = state[17];
}
void F_fun(double *state, double dt, double *out_3363876115489172373) {
   out_3363876115489172373[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3363876115489172373[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3363876115489172373[2] = 0;
   out_3363876115489172373[3] = 0;
   out_3363876115489172373[4] = 0;
   out_3363876115489172373[5] = 0;
   out_3363876115489172373[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3363876115489172373[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3363876115489172373[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3363876115489172373[9] = 0;
   out_3363876115489172373[10] = 0;
   out_3363876115489172373[11] = 0;
   out_3363876115489172373[12] = 0;
   out_3363876115489172373[13] = 0;
   out_3363876115489172373[14] = 0;
   out_3363876115489172373[15] = 0;
   out_3363876115489172373[16] = 0;
   out_3363876115489172373[17] = 0;
   out_3363876115489172373[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3363876115489172373[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3363876115489172373[20] = 0;
   out_3363876115489172373[21] = 0;
   out_3363876115489172373[22] = 0;
   out_3363876115489172373[23] = 0;
   out_3363876115489172373[24] = 0;
   out_3363876115489172373[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3363876115489172373[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3363876115489172373[27] = 0;
   out_3363876115489172373[28] = 0;
   out_3363876115489172373[29] = 0;
   out_3363876115489172373[30] = 0;
   out_3363876115489172373[31] = 0;
   out_3363876115489172373[32] = 0;
   out_3363876115489172373[33] = 0;
   out_3363876115489172373[34] = 0;
   out_3363876115489172373[35] = 0;
   out_3363876115489172373[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3363876115489172373[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3363876115489172373[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3363876115489172373[39] = 0;
   out_3363876115489172373[40] = 0;
   out_3363876115489172373[41] = 0;
   out_3363876115489172373[42] = 0;
   out_3363876115489172373[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3363876115489172373[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3363876115489172373[45] = 0;
   out_3363876115489172373[46] = 0;
   out_3363876115489172373[47] = 0;
   out_3363876115489172373[48] = 0;
   out_3363876115489172373[49] = 0;
   out_3363876115489172373[50] = 0;
   out_3363876115489172373[51] = 0;
   out_3363876115489172373[52] = 0;
   out_3363876115489172373[53] = 0;
   out_3363876115489172373[54] = 0;
   out_3363876115489172373[55] = 0;
   out_3363876115489172373[56] = 0;
   out_3363876115489172373[57] = 1;
   out_3363876115489172373[58] = 0;
   out_3363876115489172373[59] = 0;
   out_3363876115489172373[60] = 0;
   out_3363876115489172373[61] = 0;
   out_3363876115489172373[62] = 0;
   out_3363876115489172373[63] = 0;
   out_3363876115489172373[64] = 0;
   out_3363876115489172373[65] = 0;
   out_3363876115489172373[66] = dt;
   out_3363876115489172373[67] = 0;
   out_3363876115489172373[68] = 0;
   out_3363876115489172373[69] = 0;
   out_3363876115489172373[70] = 0;
   out_3363876115489172373[71] = 0;
   out_3363876115489172373[72] = 0;
   out_3363876115489172373[73] = 0;
   out_3363876115489172373[74] = 0;
   out_3363876115489172373[75] = 0;
   out_3363876115489172373[76] = 1;
   out_3363876115489172373[77] = 0;
   out_3363876115489172373[78] = 0;
   out_3363876115489172373[79] = 0;
   out_3363876115489172373[80] = 0;
   out_3363876115489172373[81] = 0;
   out_3363876115489172373[82] = 0;
   out_3363876115489172373[83] = 0;
   out_3363876115489172373[84] = 0;
   out_3363876115489172373[85] = dt;
   out_3363876115489172373[86] = 0;
   out_3363876115489172373[87] = 0;
   out_3363876115489172373[88] = 0;
   out_3363876115489172373[89] = 0;
   out_3363876115489172373[90] = 0;
   out_3363876115489172373[91] = 0;
   out_3363876115489172373[92] = 0;
   out_3363876115489172373[93] = 0;
   out_3363876115489172373[94] = 0;
   out_3363876115489172373[95] = 1;
   out_3363876115489172373[96] = 0;
   out_3363876115489172373[97] = 0;
   out_3363876115489172373[98] = 0;
   out_3363876115489172373[99] = 0;
   out_3363876115489172373[100] = 0;
   out_3363876115489172373[101] = 0;
   out_3363876115489172373[102] = 0;
   out_3363876115489172373[103] = 0;
   out_3363876115489172373[104] = dt;
   out_3363876115489172373[105] = 0;
   out_3363876115489172373[106] = 0;
   out_3363876115489172373[107] = 0;
   out_3363876115489172373[108] = 0;
   out_3363876115489172373[109] = 0;
   out_3363876115489172373[110] = 0;
   out_3363876115489172373[111] = 0;
   out_3363876115489172373[112] = 0;
   out_3363876115489172373[113] = 0;
   out_3363876115489172373[114] = 1;
   out_3363876115489172373[115] = 0;
   out_3363876115489172373[116] = 0;
   out_3363876115489172373[117] = 0;
   out_3363876115489172373[118] = 0;
   out_3363876115489172373[119] = 0;
   out_3363876115489172373[120] = 0;
   out_3363876115489172373[121] = 0;
   out_3363876115489172373[122] = 0;
   out_3363876115489172373[123] = 0;
   out_3363876115489172373[124] = 0;
   out_3363876115489172373[125] = 0;
   out_3363876115489172373[126] = 0;
   out_3363876115489172373[127] = 0;
   out_3363876115489172373[128] = 0;
   out_3363876115489172373[129] = 0;
   out_3363876115489172373[130] = 0;
   out_3363876115489172373[131] = 0;
   out_3363876115489172373[132] = 0;
   out_3363876115489172373[133] = 1;
   out_3363876115489172373[134] = 0;
   out_3363876115489172373[135] = 0;
   out_3363876115489172373[136] = 0;
   out_3363876115489172373[137] = 0;
   out_3363876115489172373[138] = 0;
   out_3363876115489172373[139] = 0;
   out_3363876115489172373[140] = 0;
   out_3363876115489172373[141] = 0;
   out_3363876115489172373[142] = 0;
   out_3363876115489172373[143] = 0;
   out_3363876115489172373[144] = 0;
   out_3363876115489172373[145] = 0;
   out_3363876115489172373[146] = 0;
   out_3363876115489172373[147] = 0;
   out_3363876115489172373[148] = 0;
   out_3363876115489172373[149] = 0;
   out_3363876115489172373[150] = 0;
   out_3363876115489172373[151] = 0;
   out_3363876115489172373[152] = 1;
   out_3363876115489172373[153] = 0;
   out_3363876115489172373[154] = 0;
   out_3363876115489172373[155] = 0;
   out_3363876115489172373[156] = 0;
   out_3363876115489172373[157] = 0;
   out_3363876115489172373[158] = 0;
   out_3363876115489172373[159] = 0;
   out_3363876115489172373[160] = 0;
   out_3363876115489172373[161] = 0;
   out_3363876115489172373[162] = 0;
   out_3363876115489172373[163] = 0;
   out_3363876115489172373[164] = 0;
   out_3363876115489172373[165] = 0;
   out_3363876115489172373[166] = 0;
   out_3363876115489172373[167] = 0;
   out_3363876115489172373[168] = 0;
   out_3363876115489172373[169] = 0;
   out_3363876115489172373[170] = 0;
   out_3363876115489172373[171] = 1;
   out_3363876115489172373[172] = 0;
   out_3363876115489172373[173] = 0;
   out_3363876115489172373[174] = 0;
   out_3363876115489172373[175] = 0;
   out_3363876115489172373[176] = 0;
   out_3363876115489172373[177] = 0;
   out_3363876115489172373[178] = 0;
   out_3363876115489172373[179] = 0;
   out_3363876115489172373[180] = 0;
   out_3363876115489172373[181] = 0;
   out_3363876115489172373[182] = 0;
   out_3363876115489172373[183] = 0;
   out_3363876115489172373[184] = 0;
   out_3363876115489172373[185] = 0;
   out_3363876115489172373[186] = 0;
   out_3363876115489172373[187] = 0;
   out_3363876115489172373[188] = 0;
   out_3363876115489172373[189] = 0;
   out_3363876115489172373[190] = 1;
   out_3363876115489172373[191] = 0;
   out_3363876115489172373[192] = 0;
   out_3363876115489172373[193] = 0;
   out_3363876115489172373[194] = 0;
   out_3363876115489172373[195] = 0;
   out_3363876115489172373[196] = 0;
   out_3363876115489172373[197] = 0;
   out_3363876115489172373[198] = 0;
   out_3363876115489172373[199] = 0;
   out_3363876115489172373[200] = 0;
   out_3363876115489172373[201] = 0;
   out_3363876115489172373[202] = 0;
   out_3363876115489172373[203] = 0;
   out_3363876115489172373[204] = 0;
   out_3363876115489172373[205] = 0;
   out_3363876115489172373[206] = 0;
   out_3363876115489172373[207] = 0;
   out_3363876115489172373[208] = 0;
   out_3363876115489172373[209] = 1;
   out_3363876115489172373[210] = 0;
   out_3363876115489172373[211] = 0;
   out_3363876115489172373[212] = 0;
   out_3363876115489172373[213] = 0;
   out_3363876115489172373[214] = 0;
   out_3363876115489172373[215] = 0;
   out_3363876115489172373[216] = 0;
   out_3363876115489172373[217] = 0;
   out_3363876115489172373[218] = 0;
   out_3363876115489172373[219] = 0;
   out_3363876115489172373[220] = 0;
   out_3363876115489172373[221] = 0;
   out_3363876115489172373[222] = 0;
   out_3363876115489172373[223] = 0;
   out_3363876115489172373[224] = 0;
   out_3363876115489172373[225] = 0;
   out_3363876115489172373[226] = 0;
   out_3363876115489172373[227] = 0;
   out_3363876115489172373[228] = 1;
   out_3363876115489172373[229] = 0;
   out_3363876115489172373[230] = 0;
   out_3363876115489172373[231] = 0;
   out_3363876115489172373[232] = 0;
   out_3363876115489172373[233] = 0;
   out_3363876115489172373[234] = 0;
   out_3363876115489172373[235] = 0;
   out_3363876115489172373[236] = 0;
   out_3363876115489172373[237] = 0;
   out_3363876115489172373[238] = 0;
   out_3363876115489172373[239] = 0;
   out_3363876115489172373[240] = 0;
   out_3363876115489172373[241] = 0;
   out_3363876115489172373[242] = 0;
   out_3363876115489172373[243] = 0;
   out_3363876115489172373[244] = 0;
   out_3363876115489172373[245] = 0;
   out_3363876115489172373[246] = 0;
   out_3363876115489172373[247] = 1;
   out_3363876115489172373[248] = 0;
   out_3363876115489172373[249] = 0;
   out_3363876115489172373[250] = 0;
   out_3363876115489172373[251] = 0;
   out_3363876115489172373[252] = 0;
   out_3363876115489172373[253] = 0;
   out_3363876115489172373[254] = 0;
   out_3363876115489172373[255] = 0;
   out_3363876115489172373[256] = 0;
   out_3363876115489172373[257] = 0;
   out_3363876115489172373[258] = 0;
   out_3363876115489172373[259] = 0;
   out_3363876115489172373[260] = 0;
   out_3363876115489172373[261] = 0;
   out_3363876115489172373[262] = 0;
   out_3363876115489172373[263] = 0;
   out_3363876115489172373[264] = 0;
   out_3363876115489172373[265] = 0;
   out_3363876115489172373[266] = 1;
   out_3363876115489172373[267] = 0;
   out_3363876115489172373[268] = 0;
   out_3363876115489172373[269] = 0;
   out_3363876115489172373[270] = 0;
   out_3363876115489172373[271] = 0;
   out_3363876115489172373[272] = 0;
   out_3363876115489172373[273] = 0;
   out_3363876115489172373[274] = 0;
   out_3363876115489172373[275] = 0;
   out_3363876115489172373[276] = 0;
   out_3363876115489172373[277] = 0;
   out_3363876115489172373[278] = 0;
   out_3363876115489172373[279] = 0;
   out_3363876115489172373[280] = 0;
   out_3363876115489172373[281] = 0;
   out_3363876115489172373[282] = 0;
   out_3363876115489172373[283] = 0;
   out_3363876115489172373[284] = 0;
   out_3363876115489172373[285] = 1;
   out_3363876115489172373[286] = 0;
   out_3363876115489172373[287] = 0;
   out_3363876115489172373[288] = 0;
   out_3363876115489172373[289] = 0;
   out_3363876115489172373[290] = 0;
   out_3363876115489172373[291] = 0;
   out_3363876115489172373[292] = 0;
   out_3363876115489172373[293] = 0;
   out_3363876115489172373[294] = 0;
   out_3363876115489172373[295] = 0;
   out_3363876115489172373[296] = 0;
   out_3363876115489172373[297] = 0;
   out_3363876115489172373[298] = 0;
   out_3363876115489172373[299] = 0;
   out_3363876115489172373[300] = 0;
   out_3363876115489172373[301] = 0;
   out_3363876115489172373[302] = 0;
   out_3363876115489172373[303] = 0;
   out_3363876115489172373[304] = 1;
   out_3363876115489172373[305] = 0;
   out_3363876115489172373[306] = 0;
   out_3363876115489172373[307] = 0;
   out_3363876115489172373[308] = 0;
   out_3363876115489172373[309] = 0;
   out_3363876115489172373[310] = 0;
   out_3363876115489172373[311] = 0;
   out_3363876115489172373[312] = 0;
   out_3363876115489172373[313] = 0;
   out_3363876115489172373[314] = 0;
   out_3363876115489172373[315] = 0;
   out_3363876115489172373[316] = 0;
   out_3363876115489172373[317] = 0;
   out_3363876115489172373[318] = 0;
   out_3363876115489172373[319] = 0;
   out_3363876115489172373[320] = 0;
   out_3363876115489172373[321] = 0;
   out_3363876115489172373[322] = 0;
   out_3363876115489172373[323] = 1;
}
void h_4(double *state, double *unused, double *out_1731756927085753388) {
   out_1731756927085753388[0] = state[6] + state[9];
   out_1731756927085753388[1] = state[7] + state[10];
   out_1731756927085753388[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_3555839996226560623) {
   out_3555839996226560623[0] = 0;
   out_3555839996226560623[1] = 0;
   out_3555839996226560623[2] = 0;
   out_3555839996226560623[3] = 0;
   out_3555839996226560623[4] = 0;
   out_3555839996226560623[5] = 0;
   out_3555839996226560623[6] = 1;
   out_3555839996226560623[7] = 0;
   out_3555839996226560623[8] = 0;
   out_3555839996226560623[9] = 1;
   out_3555839996226560623[10] = 0;
   out_3555839996226560623[11] = 0;
   out_3555839996226560623[12] = 0;
   out_3555839996226560623[13] = 0;
   out_3555839996226560623[14] = 0;
   out_3555839996226560623[15] = 0;
   out_3555839996226560623[16] = 0;
   out_3555839996226560623[17] = 0;
   out_3555839996226560623[18] = 0;
   out_3555839996226560623[19] = 0;
   out_3555839996226560623[20] = 0;
   out_3555839996226560623[21] = 0;
   out_3555839996226560623[22] = 0;
   out_3555839996226560623[23] = 0;
   out_3555839996226560623[24] = 0;
   out_3555839996226560623[25] = 1;
   out_3555839996226560623[26] = 0;
   out_3555839996226560623[27] = 0;
   out_3555839996226560623[28] = 1;
   out_3555839996226560623[29] = 0;
   out_3555839996226560623[30] = 0;
   out_3555839996226560623[31] = 0;
   out_3555839996226560623[32] = 0;
   out_3555839996226560623[33] = 0;
   out_3555839996226560623[34] = 0;
   out_3555839996226560623[35] = 0;
   out_3555839996226560623[36] = 0;
   out_3555839996226560623[37] = 0;
   out_3555839996226560623[38] = 0;
   out_3555839996226560623[39] = 0;
   out_3555839996226560623[40] = 0;
   out_3555839996226560623[41] = 0;
   out_3555839996226560623[42] = 0;
   out_3555839996226560623[43] = 0;
   out_3555839996226560623[44] = 1;
   out_3555839996226560623[45] = 0;
   out_3555839996226560623[46] = 0;
   out_3555839996226560623[47] = 1;
   out_3555839996226560623[48] = 0;
   out_3555839996226560623[49] = 0;
   out_3555839996226560623[50] = 0;
   out_3555839996226560623[51] = 0;
   out_3555839996226560623[52] = 0;
   out_3555839996226560623[53] = 0;
}
void h_10(double *state, double *unused, double *out_8243580678694021048) {
   out_8243580678694021048[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_8243580678694021048[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_8243580678694021048[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_2607855619500254485) {
   out_2607855619500254485[0] = 0;
   out_2607855619500254485[1] = 9.8100000000000005*cos(state[1]);
   out_2607855619500254485[2] = 0;
   out_2607855619500254485[3] = 0;
   out_2607855619500254485[4] = -state[8];
   out_2607855619500254485[5] = state[7];
   out_2607855619500254485[6] = 0;
   out_2607855619500254485[7] = state[5];
   out_2607855619500254485[8] = -state[4];
   out_2607855619500254485[9] = 0;
   out_2607855619500254485[10] = 0;
   out_2607855619500254485[11] = 0;
   out_2607855619500254485[12] = 1;
   out_2607855619500254485[13] = 0;
   out_2607855619500254485[14] = 0;
   out_2607855619500254485[15] = 1;
   out_2607855619500254485[16] = 0;
   out_2607855619500254485[17] = 0;
   out_2607855619500254485[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_2607855619500254485[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_2607855619500254485[20] = 0;
   out_2607855619500254485[21] = state[8];
   out_2607855619500254485[22] = 0;
   out_2607855619500254485[23] = -state[6];
   out_2607855619500254485[24] = -state[5];
   out_2607855619500254485[25] = 0;
   out_2607855619500254485[26] = state[3];
   out_2607855619500254485[27] = 0;
   out_2607855619500254485[28] = 0;
   out_2607855619500254485[29] = 0;
   out_2607855619500254485[30] = 0;
   out_2607855619500254485[31] = 1;
   out_2607855619500254485[32] = 0;
   out_2607855619500254485[33] = 0;
   out_2607855619500254485[34] = 1;
   out_2607855619500254485[35] = 0;
   out_2607855619500254485[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_2607855619500254485[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_2607855619500254485[38] = 0;
   out_2607855619500254485[39] = -state[7];
   out_2607855619500254485[40] = state[6];
   out_2607855619500254485[41] = 0;
   out_2607855619500254485[42] = state[4];
   out_2607855619500254485[43] = -state[3];
   out_2607855619500254485[44] = 0;
   out_2607855619500254485[45] = 0;
   out_2607855619500254485[46] = 0;
   out_2607855619500254485[47] = 0;
   out_2607855619500254485[48] = 0;
   out_2607855619500254485[49] = 0;
   out_2607855619500254485[50] = 1;
   out_2607855619500254485[51] = 0;
   out_2607855619500254485[52] = 0;
   out_2607855619500254485[53] = 1;
}
void h_13(double *state, double *unused, double *out_6411632195047562507) {
   out_6411632195047562507[0] = state[3];
   out_6411632195047562507[1] = state[4];
   out_6411632195047562507[2] = state[5];
}
void H_13(double *state, double *unused, double *out_277915467075963401) {
   out_277915467075963401[0] = 0;
   out_277915467075963401[1] = 0;
   out_277915467075963401[2] = 0;
   out_277915467075963401[3] = 1;
   out_277915467075963401[4] = 0;
   out_277915467075963401[5] = 0;
   out_277915467075963401[6] = 0;
   out_277915467075963401[7] = 0;
   out_277915467075963401[8] = 0;
   out_277915467075963401[9] = 0;
   out_277915467075963401[10] = 0;
   out_277915467075963401[11] = 0;
   out_277915467075963401[12] = 0;
   out_277915467075963401[13] = 0;
   out_277915467075963401[14] = 0;
   out_277915467075963401[15] = 0;
   out_277915467075963401[16] = 0;
   out_277915467075963401[17] = 0;
   out_277915467075963401[18] = 0;
   out_277915467075963401[19] = 0;
   out_277915467075963401[20] = 0;
   out_277915467075963401[21] = 0;
   out_277915467075963401[22] = 1;
   out_277915467075963401[23] = 0;
   out_277915467075963401[24] = 0;
   out_277915467075963401[25] = 0;
   out_277915467075963401[26] = 0;
   out_277915467075963401[27] = 0;
   out_277915467075963401[28] = 0;
   out_277915467075963401[29] = 0;
   out_277915467075963401[30] = 0;
   out_277915467075963401[31] = 0;
   out_277915467075963401[32] = 0;
   out_277915467075963401[33] = 0;
   out_277915467075963401[34] = 0;
   out_277915467075963401[35] = 0;
   out_277915467075963401[36] = 0;
   out_277915467075963401[37] = 0;
   out_277915467075963401[38] = 0;
   out_277915467075963401[39] = 0;
   out_277915467075963401[40] = 0;
   out_277915467075963401[41] = 1;
   out_277915467075963401[42] = 0;
   out_277915467075963401[43] = 0;
   out_277915467075963401[44] = 0;
   out_277915467075963401[45] = 0;
   out_277915467075963401[46] = 0;
   out_277915467075963401[47] = 0;
   out_277915467075963401[48] = 0;
   out_277915467075963401[49] = 0;
   out_277915467075963401[50] = 0;
   out_277915467075963401[51] = 0;
   out_277915467075963401[52] = 0;
   out_277915467075963401[53] = 0;
}
void h_14(double *state, double *unused, double *out_1165220223391440388) {
   out_1165220223391440388[0] = state[6];
   out_1165220223391440388[1] = state[7];
   out_1165220223391440388[2] = state[8];
}
void H_14(double *state, double *unused, double *out_473051563931188327) {
   out_473051563931188327[0] = 0;
   out_473051563931188327[1] = 0;
   out_473051563931188327[2] = 0;
   out_473051563931188327[3] = 0;
   out_473051563931188327[4] = 0;
   out_473051563931188327[5] = 0;
   out_473051563931188327[6] = 1;
   out_473051563931188327[7] = 0;
   out_473051563931188327[8] = 0;
   out_473051563931188327[9] = 0;
   out_473051563931188327[10] = 0;
   out_473051563931188327[11] = 0;
   out_473051563931188327[12] = 0;
   out_473051563931188327[13] = 0;
   out_473051563931188327[14] = 0;
   out_473051563931188327[15] = 0;
   out_473051563931188327[16] = 0;
   out_473051563931188327[17] = 0;
   out_473051563931188327[18] = 0;
   out_473051563931188327[19] = 0;
   out_473051563931188327[20] = 0;
   out_473051563931188327[21] = 0;
   out_473051563931188327[22] = 0;
   out_473051563931188327[23] = 0;
   out_473051563931188327[24] = 0;
   out_473051563931188327[25] = 1;
   out_473051563931188327[26] = 0;
   out_473051563931188327[27] = 0;
   out_473051563931188327[28] = 0;
   out_473051563931188327[29] = 0;
   out_473051563931188327[30] = 0;
   out_473051563931188327[31] = 0;
   out_473051563931188327[32] = 0;
   out_473051563931188327[33] = 0;
   out_473051563931188327[34] = 0;
   out_473051563931188327[35] = 0;
   out_473051563931188327[36] = 0;
   out_473051563931188327[37] = 0;
   out_473051563931188327[38] = 0;
   out_473051563931188327[39] = 0;
   out_473051563931188327[40] = 0;
   out_473051563931188327[41] = 0;
   out_473051563931188327[42] = 0;
   out_473051563931188327[43] = 0;
   out_473051563931188327[44] = 1;
   out_473051563931188327[45] = 0;
   out_473051563931188327[46] = 0;
   out_473051563931188327[47] = 0;
   out_473051563931188327[48] = 0;
   out_473051563931188327[49] = 0;
   out_473051563931188327[50] = 0;
   out_473051563931188327[51] = 0;
   out_473051563931188327[52] = 0;
   out_473051563931188327[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_7306137406364930013) {
  err_fun(nom_x, delta_x, out_7306137406364930013);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7731985541572101803) {
  inv_err_fun(nom_x, true_x, out_7731985541572101803);
}
void pose_H_mod_fun(double *state, double *out_2357892514343662519) {
  H_mod_fun(state, out_2357892514343662519);
}
void pose_f_fun(double *state, double dt, double *out_9209317393000621669) {
  f_fun(state,  dt, out_9209317393000621669);
}
void pose_F_fun(double *state, double dt, double *out_3363876115489172373) {
  F_fun(state,  dt, out_3363876115489172373);
}
void pose_h_4(double *state, double *unused, double *out_1731756927085753388) {
  h_4(state, unused, out_1731756927085753388);
}
void pose_H_4(double *state, double *unused, double *out_3555839996226560623) {
  H_4(state, unused, out_3555839996226560623);
}
void pose_h_10(double *state, double *unused, double *out_8243580678694021048) {
  h_10(state, unused, out_8243580678694021048);
}
void pose_H_10(double *state, double *unused, double *out_2607855619500254485) {
  H_10(state, unused, out_2607855619500254485);
}
void pose_h_13(double *state, double *unused, double *out_6411632195047562507) {
  h_13(state, unused, out_6411632195047562507);
}
void pose_H_13(double *state, double *unused, double *out_277915467075963401) {
  H_13(state, unused, out_277915467075963401);
}
void pose_h_14(double *state, double *unused, double *out_1165220223391440388) {
  h_14(state, unused, out_1165220223391440388);
}
void pose_H_14(double *state, double *unused, double *out_473051563931188327) {
  H_14(state, unused, out_473051563931188327);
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
