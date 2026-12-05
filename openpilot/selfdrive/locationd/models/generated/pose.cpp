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
void err_fun(double *nom_x, double *delta_x, double *out_8260025774752176747) {
   out_8260025774752176747[0] = delta_x[0] + nom_x[0];
   out_8260025774752176747[1] = delta_x[1] + nom_x[1];
   out_8260025774752176747[2] = delta_x[2] + nom_x[2];
   out_8260025774752176747[3] = delta_x[3] + nom_x[3];
   out_8260025774752176747[4] = delta_x[4] + nom_x[4];
   out_8260025774752176747[5] = delta_x[5] + nom_x[5];
   out_8260025774752176747[6] = delta_x[6] + nom_x[6];
   out_8260025774752176747[7] = delta_x[7] + nom_x[7];
   out_8260025774752176747[8] = delta_x[8] + nom_x[8];
   out_8260025774752176747[9] = delta_x[9] + nom_x[9];
   out_8260025774752176747[10] = delta_x[10] + nom_x[10];
   out_8260025774752176747[11] = delta_x[11] + nom_x[11];
   out_8260025774752176747[12] = delta_x[12] + nom_x[12];
   out_8260025774752176747[13] = delta_x[13] + nom_x[13];
   out_8260025774752176747[14] = delta_x[14] + nom_x[14];
   out_8260025774752176747[15] = delta_x[15] + nom_x[15];
   out_8260025774752176747[16] = delta_x[16] + nom_x[16];
   out_8260025774752176747[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_382816153589826267) {
   out_382816153589826267[0] = -nom_x[0] + true_x[0];
   out_382816153589826267[1] = -nom_x[1] + true_x[1];
   out_382816153589826267[2] = -nom_x[2] + true_x[2];
   out_382816153589826267[3] = -nom_x[3] + true_x[3];
   out_382816153589826267[4] = -nom_x[4] + true_x[4];
   out_382816153589826267[5] = -nom_x[5] + true_x[5];
   out_382816153589826267[6] = -nom_x[6] + true_x[6];
   out_382816153589826267[7] = -nom_x[7] + true_x[7];
   out_382816153589826267[8] = -nom_x[8] + true_x[8];
   out_382816153589826267[9] = -nom_x[9] + true_x[9];
   out_382816153589826267[10] = -nom_x[10] + true_x[10];
   out_382816153589826267[11] = -nom_x[11] + true_x[11];
   out_382816153589826267[12] = -nom_x[12] + true_x[12];
   out_382816153589826267[13] = -nom_x[13] + true_x[13];
   out_382816153589826267[14] = -nom_x[14] + true_x[14];
   out_382816153589826267[15] = -nom_x[15] + true_x[15];
   out_382816153589826267[16] = -nom_x[16] + true_x[16];
   out_382816153589826267[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_4778790813686379775) {
   out_4778790813686379775[0] = 1.0;
   out_4778790813686379775[1] = 0.0;
   out_4778790813686379775[2] = 0.0;
   out_4778790813686379775[3] = 0.0;
   out_4778790813686379775[4] = 0.0;
   out_4778790813686379775[5] = 0.0;
   out_4778790813686379775[6] = 0.0;
   out_4778790813686379775[7] = 0.0;
   out_4778790813686379775[8] = 0.0;
   out_4778790813686379775[9] = 0.0;
   out_4778790813686379775[10] = 0.0;
   out_4778790813686379775[11] = 0.0;
   out_4778790813686379775[12] = 0.0;
   out_4778790813686379775[13] = 0.0;
   out_4778790813686379775[14] = 0.0;
   out_4778790813686379775[15] = 0.0;
   out_4778790813686379775[16] = 0.0;
   out_4778790813686379775[17] = 0.0;
   out_4778790813686379775[18] = 0.0;
   out_4778790813686379775[19] = 1.0;
   out_4778790813686379775[20] = 0.0;
   out_4778790813686379775[21] = 0.0;
   out_4778790813686379775[22] = 0.0;
   out_4778790813686379775[23] = 0.0;
   out_4778790813686379775[24] = 0.0;
   out_4778790813686379775[25] = 0.0;
   out_4778790813686379775[26] = 0.0;
   out_4778790813686379775[27] = 0.0;
   out_4778790813686379775[28] = 0.0;
   out_4778790813686379775[29] = 0.0;
   out_4778790813686379775[30] = 0.0;
   out_4778790813686379775[31] = 0.0;
   out_4778790813686379775[32] = 0.0;
   out_4778790813686379775[33] = 0.0;
   out_4778790813686379775[34] = 0.0;
   out_4778790813686379775[35] = 0.0;
   out_4778790813686379775[36] = 0.0;
   out_4778790813686379775[37] = 0.0;
   out_4778790813686379775[38] = 1.0;
   out_4778790813686379775[39] = 0.0;
   out_4778790813686379775[40] = 0.0;
   out_4778790813686379775[41] = 0.0;
   out_4778790813686379775[42] = 0.0;
   out_4778790813686379775[43] = 0.0;
   out_4778790813686379775[44] = 0.0;
   out_4778790813686379775[45] = 0.0;
   out_4778790813686379775[46] = 0.0;
   out_4778790813686379775[47] = 0.0;
   out_4778790813686379775[48] = 0.0;
   out_4778790813686379775[49] = 0.0;
   out_4778790813686379775[50] = 0.0;
   out_4778790813686379775[51] = 0.0;
   out_4778790813686379775[52] = 0.0;
   out_4778790813686379775[53] = 0.0;
   out_4778790813686379775[54] = 0.0;
   out_4778790813686379775[55] = 0.0;
   out_4778790813686379775[56] = 0.0;
   out_4778790813686379775[57] = 1.0;
   out_4778790813686379775[58] = 0.0;
   out_4778790813686379775[59] = 0.0;
   out_4778790813686379775[60] = 0.0;
   out_4778790813686379775[61] = 0.0;
   out_4778790813686379775[62] = 0.0;
   out_4778790813686379775[63] = 0.0;
   out_4778790813686379775[64] = 0.0;
   out_4778790813686379775[65] = 0.0;
   out_4778790813686379775[66] = 0.0;
   out_4778790813686379775[67] = 0.0;
   out_4778790813686379775[68] = 0.0;
   out_4778790813686379775[69] = 0.0;
   out_4778790813686379775[70] = 0.0;
   out_4778790813686379775[71] = 0.0;
   out_4778790813686379775[72] = 0.0;
   out_4778790813686379775[73] = 0.0;
   out_4778790813686379775[74] = 0.0;
   out_4778790813686379775[75] = 0.0;
   out_4778790813686379775[76] = 1.0;
   out_4778790813686379775[77] = 0.0;
   out_4778790813686379775[78] = 0.0;
   out_4778790813686379775[79] = 0.0;
   out_4778790813686379775[80] = 0.0;
   out_4778790813686379775[81] = 0.0;
   out_4778790813686379775[82] = 0.0;
   out_4778790813686379775[83] = 0.0;
   out_4778790813686379775[84] = 0.0;
   out_4778790813686379775[85] = 0.0;
   out_4778790813686379775[86] = 0.0;
   out_4778790813686379775[87] = 0.0;
   out_4778790813686379775[88] = 0.0;
   out_4778790813686379775[89] = 0.0;
   out_4778790813686379775[90] = 0.0;
   out_4778790813686379775[91] = 0.0;
   out_4778790813686379775[92] = 0.0;
   out_4778790813686379775[93] = 0.0;
   out_4778790813686379775[94] = 0.0;
   out_4778790813686379775[95] = 1.0;
   out_4778790813686379775[96] = 0.0;
   out_4778790813686379775[97] = 0.0;
   out_4778790813686379775[98] = 0.0;
   out_4778790813686379775[99] = 0.0;
   out_4778790813686379775[100] = 0.0;
   out_4778790813686379775[101] = 0.0;
   out_4778790813686379775[102] = 0.0;
   out_4778790813686379775[103] = 0.0;
   out_4778790813686379775[104] = 0.0;
   out_4778790813686379775[105] = 0.0;
   out_4778790813686379775[106] = 0.0;
   out_4778790813686379775[107] = 0.0;
   out_4778790813686379775[108] = 0.0;
   out_4778790813686379775[109] = 0.0;
   out_4778790813686379775[110] = 0.0;
   out_4778790813686379775[111] = 0.0;
   out_4778790813686379775[112] = 0.0;
   out_4778790813686379775[113] = 0.0;
   out_4778790813686379775[114] = 1.0;
   out_4778790813686379775[115] = 0.0;
   out_4778790813686379775[116] = 0.0;
   out_4778790813686379775[117] = 0.0;
   out_4778790813686379775[118] = 0.0;
   out_4778790813686379775[119] = 0.0;
   out_4778790813686379775[120] = 0.0;
   out_4778790813686379775[121] = 0.0;
   out_4778790813686379775[122] = 0.0;
   out_4778790813686379775[123] = 0.0;
   out_4778790813686379775[124] = 0.0;
   out_4778790813686379775[125] = 0.0;
   out_4778790813686379775[126] = 0.0;
   out_4778790813686379775[127] = 0.0;
   out_4778790813686379775[128] = 0.0;
   out_4778790813686379775[129] = 0.0;
   out_4778790813686379775[130] = 0.0;
   out_4778790813686379775[131] = 0.0;
   out_4778790813686379775[132] = 0.0;
   out_4778790813686379775[133] = 1.0;
   out_4778790813686379775[134] = 0.0;
   out_4778790813686379775[135] = 0.0;
   out_4778790813686379775[136] = 0.0;
   out_4778790813686379775[137] = 0.0;
   out_4778790813686379775[138] = 0.0;
   out_4778790813686379775[139] = 0.0;
   out_4778790813686379775[140] = 0.0;
   out_4778790813686379775[141] = 0.0;
   out_4778790813686379775[142] = 0.0;
   out_4778790813686379775[143] = 0.0;
   out_4778790813686379775[144] = 0.0;
   out_4778790813686379775[145] = 0.0;
   out_4778790813686379775[146] = 0.0;
   out_4778790813686379775[147] = 0.0;
   out_4778790813686379775[148] = 0.0;
   out_4778790813686379775[149] = 0.0;
   out_4778790813686379775[150] = 0.0;
   out_4778790813686379775[151] = 0.0;
   out_4778790813686379775[152] = 1.0;
   out_4778790813686379775[153] = 0.0;
   out_4778790813686379775[154] = 0.0;
   out_4778790813686379775[155] = 0.0;
   out_4778790813686379775[156] = 0.0;
   out_4778790813686379775[157] = 0.0;
   out_4778790813686379775[158] = 0.0;
   out_4778790813686379775[159] = 0.0;
   out_4778790813686379775[160] = 0.0;
   out_4778790813686379775[161] = 0.0;
   out_4778790813686379775[162] = 0.0;
   out_4778790813686379775[163] = 0.0;
   out_4778790813686379775[164] = 0.0;
   out_4778790813686379775[165] = 0.0;
   out_4778790813686379775[166] = 0.0;
   out_4778790813686379775[167] = 0.0;
   out_4778790813686379775[168] = 0.0;
   out_4778790813686379775[169] = 0.0;
   out_4778790813686379775[170] = 0.0;
   out_4778790813686379775[171] = 1.0;
   out_4778790813686379775[172] = 0.0;
   out_4778790813686379775[173] = 0.0;
   out_4778790813686379775[174] = 0.0;
   out_4778790813686379775[175] = 0.0;
   out_4778790813686379775[176] = 0.0;
   out_4778790813686379775[177] = 0.0;
   out_4778790813686379775[178] = 0.0;
   out_4778790813686379775[179] = 0.0;
   out_4778790813686379775[180] = 0.0;
   out_4778790813686379775[181] = 0.0;
   out_4778790813686379775[182] = 0.0;
   out_4778790813686379775[183] = 0.0;
   out_4778790813686379775[184] = 0.0;
   out_4778790813686379775[185] = 0.0;
   out_4778790813686379775[186] = 0.0;
   out_4778790813686379775[187] = 0.0;
   out_4778790813686379775[188] = 0.0;
   out_4778790813686379775[189] = 0.0;
   out_4778790813686379775[190] = 1.0;
   out_4778790813686379775[191] = 0.0;
   out_4778790813686379775[192] = 0.0;
   out_4778790813686379775[193] = 0.0;
   out_4778790813686379775[194] = 0.0;
   out_4778790813686379775[195] = 0.0;
   out_4778790813686379775[196] = 0.0;
   out_4778790813686379775[197] = 0.0;
   out_4778790813686379775[198] = 0.0;
   out_4778790813686379775[199] = 0.0;
   out_4778790813686379775[200] = 0.0;
   out_4778790813686379775[201] = 0.0;
   out_4778790813686379775[202] = 0.0;
   out_4778790813686379775[203] = 0.0;
   out_4778790813686379775[204] = 0.0;
   out_4778790813686379775[205] = 0.0;
   out_4778790813686379775[206] = 0.0;
   out_4778790813686379775[207] = 0.0;
   out_4778790813686379775[208] = 0.0;
   out_4778790813686379775[209] = 1.0;
   out_4778790813686379775[210] = 0.0;
   out_4778790813686379775[211] = 0.0;
   out_4778790813686379775[212] = 0.0;
   out_4778790813686379775[213] = 0.0;
   out_4778790813686379775[214] = 0.0;
   out_4778790813686379775[215] = 0.0;
   out_4778790813686379775[216] = 0.0;
   out_4778790813686379775[217] = 0.0;
   out_4778790813686379775[218] = 0.0;
   out_4778790813686379775[219] = 0.0;
   out_4778790813686379775[220] = 0.0;
   out_4778790813686379775[221] = 0.0;
   out_4778790813686379775[222] = 0.0;
   out_4778790813686379775[223] = 0.0;
   out_4778790813686379775[224] = 0.0;
   out_4778790813686379775[225] = 0.0;
   out_4778790813686379775[226] = 0.0;
   out_4778790813686379775[227] = 0.0;
   out_4778790813686379775[228] = 1.0;
   out_4778790813686379775[229] = 0.0;
   out_4778790813686379775[230] = 0.0;
   out_4778790813686379775[231] = 0.0;
   out_4778790813686379775[232] = 0.0;
   out_4778790813686379775[233] = 0.0;
   out_4778790813686379775[234] = 0.0;
   out_4778790813686379775[235] = 0.0;
   out_4778790813686379775[236] = 0.0;
   out_4778790813686379775[237] = 0.0;
   out_4778790813686379775[238] = 0.0;
   out_4778790813686379775[239] = 0.0;
   out_4778790813686379775[240] = 0.0;
   out_4778790813686379775[241] = 0.0;
   out_4778790813686379775[242] = 0.0;
   out_4778790813686379775[243] = 0.0;
   out_4778790813686379775[244] = 0.0;
   out_4778790813686379775[245] = 0.0;
   out_4778790813686379775[246] = 0.0;
   out_4778790813686379775[247] = 1.0;
   out_4778790813686379775[248] = 0.0;
   out_4778790813686379775[249] = 0.0;
   out_4778790813686379775[250] = 0.0;
   out_4778790813686379775[251] = 0.0;
   out_4778790813686379775[252] = 0.0;
   out_4778790813686379775[253] = 0.0;
   out_4778790813686379775[254] = 0.0;
   out_4778790813686379775[255] = 0.0;
   out_4778790813686379775[256] = 0.0;
   out_4778790813686379775[257] = 0.0;
   out_4778790813686379775[258] = 0.0;
   out_4778790813686379775[259] = 0.0;
   out_4778790813686379775[260] = 0.0;
   out_4778790813686379775[261] = 0.0;
   out_4778790813686379775[262] = 0.0;
   out_4778790813686379775[263] = 0.0;
   out_4778790813686379775[264] = 0.0;
   out_4778790813686379775[265] = 0.0;
   out_4778790813686379775[266] = 1.0;
   out_4778790813686379775[267] = 0.0;
   out_4778790813686379775[268] = 0.0;
   out_4778790813686379775[269] = 0.0;
   out_4778790813686379775[270] = 0.0;
   out_4778790813686379775[271] = 0.0;
   out_4778790813686379775[272] = 0.0;
   out_4778790813686379775[273] = 0.0;
   out_4778790813686379775[274] = 0.0;
   out_4778790813686379775[275] = 0.0;
   out_4778790813686379775[276] = 0.0;
   out_4778790813686379775[277] = 0.0;
   out_4778790813686379775[278] = 0.0;
   out_4778790813686379775[279] = 0.0;
   out_4778790813686379775[280] = 0.0;
   out_4778790813686379775[281] = 0.0;
   out_4778790813686379775[282] = 0.0;
   out_4778790813686379775[283] = 0.0;
   out_4778790813686379775[284] = 0.0;
   out_4778790813686379775[285] = 1.0;
   out_4778790813686379775[286] = 0.0;
   out_4778790813686379775[287] = 0.0;
   out_4778790813686379775[288] = 0.0;
   out_4778790813686379775[289] = 0.0;
   out_4778790813686379775[290] = 0.0;
   out_4778790813686379775[291] = 0.0;
   out_4778790813686379775[292] = 0.0;
   out_4778790813686379775[293] = 0.0;
   out_4778790813686379775[294] = 0.0;
   out_4778790813686379775[295] = 0.0;
   out_4778790813686379775[296] = 0.0;
   out_4778790813686379775[297] = 0.0;
   out_4778790813686379775[298] = 0.0;
   out_4778790813686379775[299] = 0.0;
   out_4778790813686379775[300] = 0.0;
   out_4778790813686379775[301] = 0.0;
   out_4778790813686379775[302] = 0.0;
   out_4778790813686379775[303] = 0.0;
   out_4778790813686379775[304] = 1.0;
   out_4778790813686379775[305] = 0.0;
   out_4778790813686379775[306] = 0.0;
   out_4778790813686379775[307] = 0.0;
   out_4778790813686379775[308] = 0.0;
   out_4778790813686379775[309] = 0.0;
   out_4778790813686379775[310] = 0.0;
   out_4778790813686379775[311] = 0.0;
   out_4778790813686379775[312] = 0.0;
   out_4778790813686379775[313] = 0.0;
   out_4778790813686379775[314] = 0.0;
   out_4778790813686379775[315] = 0.0;
   out_4778790813686379775[316] = 0.0;
   out_4778790813686379775[317] = 0.0;
   out_4778790813686379775[318] = 0.0;
   out_4778790813686379775[319] = 0.0;
   out_4778790813686379775[320] = 0.0;
   out_4778790813686379775[321] = 0.0;
   out_4778790813686379775[322] = 0.0;
   out_4778790813686379775[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_2224927705839095036) {
   out_2224927705839095036[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_2224927705839095036[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_2224927705839095036[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_2224927705839095036[3] = dt*state[12] + state[3];
   out_2224927705839095036[4] = dt*state[13] + state[4];
   out_2224927705839095036[5] = dt*state[14] + state[5];
   out_2224927705839095036[6] = state[6];
   out_2224927705839095036[7] = state[7];
   out_2224927705839095036[8] = state[8];
   out_2224927705839095036[9] = state[9];
   out_2224927705839095036[10] = state[10];
   out_2224927705839095036[11] = state[11];
   out_2224927705839095036[12] = state[12];
   out_2224927705839095036[13] = state[13];
   out_2224927705839095036[14] = state[14];
   out_2224927705839095036[15] = state[15];
   out_2224927705839095036[16] = state[16];
   out_2224927705839095036[17] = state[17];
}
void F_fun(double *state, double dt, double *out_8964357738971059006) {
   out_8964357738971059006[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8964357738971059006[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8964357738971059006[2] = 0;
   out_8964357738971059006[3] = 0;
   out_8964357738971059006[4] = 0;
   out_8964357738971059006[5] = 0;
   out_8964357738971059006[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8964357738971059006[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8964357738971059006[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8964357738971059006[9] = 0;
   out_8964357738971059006[10] = 0;
   out_8964357738971059006[11] = 0;
   out_8964357738971059006[12] = 0;
   out_8964357738971059006[13] = 0;
   out_8964357738971059006[14] = 0;
   out_8964357738971059006[15] = 0;
   out_8964357738971059006[16] = 0;
   out_8964357738971059006[17] = 0;
   out_8964357738971059006[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8964357738971059006[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8964357738971059006[20] = 0;
   out_8964357738971059006[21] = 0;
   out_8964357738971059006[22] = 0;
   out_8964357738971059006[23] = 0;
   out_8964357738971059006[24] = 0;
   out_8964357738971059006[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8964357738971059006[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8964357738971059006[27] = 0;
   out_8964357738971059006[28] = 0;
   out_8964357738971059006[29] = 0;
   out_8964357738971059006[30] = 0;
   out_8964357738971059006[31] = 0;
   out_8964357738971059006[32] = 0;
   out_8964357738971059006[33] = 0;
   out_8964357738971059006[34] = 0;
   out_8964357738971059006[35] = 0;
   out_8964357738971059006[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8964357738971059006[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8964357738971059006[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8964357738971059006[39] = 0;
   out_8964357738971059006[40] = 0;
   out_8964357738971059006[41] = 0;
   out_8964357738971059006[42] = 0;
   out_8964357738971059006[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8964357738971059006[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8964357738971059006[45] = 0;
   out_8964357738971059006[46] = 0;
   out_8964357738971059006[47] = 0;
   out_8964357738971059006[48] = 0;
   out_8964357738971059006[49] = 0;
   out_8964357738971059006[50] = 0;
   out_8964357738971059006[51] = 0;
   out_8964357738971059006[52] = 0;
   out_8964357738971059006[53] = 0;
   out_8964357738971059006[54] = 0;
   out_8964357738971059006[55] = 0;
   out_8964357738971059006[56] = 0;
   out_8964357738971059006[57] = 1;
   out_8964357738971059006[58] = 0;
   out_8964357738971059006[59] = 0;
   out_8964357738971059006[60] = 0;
   out_8964357738971059006[61] = 0;
   out_8964357738971059006[62] = 0;
   out_8964357738971059006[63] = 0;
   out_8964357738971059006[64] = 0;
   out_8964357738971059006[65] = 0;
   out_8964357738971059006[66] = dt;
   out_8964357738971059006[67] = 0;
   out_8964357738971059006[68] = 0;
   out_8964357738971059006[69] = 0;
   out_8964357738971059006[70] = 0;
   out_8964357738971059006[71] = 0;
   out_8964357738971059006[72] = 0;
   out_8964357738971059006[73] = 0;
   out_8964357738971059006[74] = 0;
   out_8964357738971059006[75] = 0;
   out_8964357738971059006[76] = 1;
   out_8964357738971059006[77] = 0;
   out_8964357738971059006[78] = 0;
   out_8964357738971059006[79] = 0;
   out_8964357738971059006[80] = 0;
   out_8964357738971059006[81] = 0;
   out_8964357738971059006[82] = 0;
   out_8964357738971059006[83] = 0;
   out_8964357738971059006[84] = 0;
   out_8964357738971059006[85] = dt;
   out_8964357738971059006[86] = 0;
   out_8964357738971059006[87] = 0;
   out_8964357738971059006[88] = 0;
   out_8964357738971059006[89] = 0;
   out_8964357738971059006[90] = 0;
   out_8964357738971059006[91] = 0;
   out_8964357738971059006[92] = 0;
   out_8964357738971059006[93] = 0;
   out_8964357738971059006[94] = 0;
   out_8964357738971059006[95] = 1;
   out_8964357738971059006[96] = 0;
   out_8964357738971059006[97] = 0;
   out_8964357738971059006[98] = 0;
   out_8964357738971059006[99] = 0;
   out_8964357738971059006[100] = 0;
   out_8964357738971059006[101] = 0;
   out_8964357738971059006[102] = 0;
   out_8964357738971059006[103] = 0;
   out_8964357738971059006[104] = dt;
   out_8964357738971059006[105] = 0;
   out_8964357738971059006[106] = 0;
   out_8964357738971059006[107] = 0;
   out_8964357738971059006[108] = 0;
   out_8964357738971059006[109] = 0;
   out_8964357738971059006[110] = 0;
   out_8964357738971059006[111] = 0;
   out_8964357738971059006[112] = 0;
   out_8964357738971059006[113] = 0;
   out_8964357738971059006[114] = 1;
   out_8964357738971059006[115] = 0;
   out_8964357738971059006[116] = 0;
   out_8964357738971059006[117] = 0;
   out_8964357738971059006[118] = 0;
   out_8964357738971059006[119] = 0;
   out_8964357738971059006[120] = 0;
   out_8964357738971059006[121] = 0;
   out_8964357738971059006[122] = 0;
   out_8964357738971059006[123] = 0;
   out_8964357738971059006[124] = 0;
   out_8964357738971059006[125] = 0;
   out_8964357738971059006[126] = 0;
   out_8964357738971059006[127] = 0;
   out_8964357738971059006[128] = 0;
   out_8964357738971059006[129] = 0;
   out_8964357738971059006[130] = 0;
   out_8964357738971059006[131] = 0;
   out_8964357738971059006[132] = 0;
   out_8964357738971059006[133] = 1;
   out_8964357738971059006[134] = 0;
   out_8964357738971059006[135] = 0;
   out_8964357738971059006[136] = 0;
   out_8964357738971059006[137] = 0;
   out_8964357738971059006[138] = 0;
   out_8964357738971059006[139] = 0;
   out_8964357738971059006[140] = 0;
   out_8964357738971059006[141] = 0;
   out_8964357738971059006[142] = 0;
   out_8964357738971059006[143] = 0;
   out_8964357738971059006[144] = 0;
   out_8964357738971059006[145] = 0;
   out_8964357738971059006[146] = 0;
   out_8964357738971059006[147] = 0;
   out_8964357738971059006[148] = 0;
   out_8964357738971059006[149] = 0;
   out_8964357738971059006[150] = 0;
   out_8964357738971059006[151] = 0;
   out_8964357738971059006[152] = 1;
   out_8964357738971059006[153] = 0;
   out_8964357738971059006[154] = 0;
   out_8964357738971059006[155] = 0;
   out_8964357738971059006[156] = 0;
   out_8964357738971059006[157] = 0;
   out_8964357738971059006[158] = 0;
   out_8964357738971059006[159] = 0;
   out_8964357738971059006[160] = 0;
   out_8964357738971059006[161] = 0;
   out_8964357738971059006[162] = 0;
   out_8964357738971059006[163] = 0;
   out_8964357738971059006[164] = 0;
   out_8964357738971059006[165] = 0;
   out_8964357738971059006[166] = 0;
   out_8964357738971059006[167] = 0;
   out_8964357738971059006[168] = 0;
   out_8964357738971059006[169] = 0;
   out_8964357738971059006[170] = 0;
   out_8964357738971059006[171] = 1;
   out_8964357738971059006[172] = 0;
   out_8964357738971059006[173] = 0;
   out_8964357738971059006[174] = 0;
   out_8964357738971059006[175] = 0;
   out_8964357738971059006[176] = 0;
   out_8964357738971059006[177] = 0;
   out_8964357738971059006[178] = 0;
   out_8964357738971059006[179] = 0;
   out_8964357738971059006[180] = 0;
   out_8964357738971059006[181] = 0;
   out_8964357738971059006[182] = 0;
   out_8964357738971059006[183] = 0;
   out_8964357738971059006[184] = 0;
   out_8964357738971059006[185] = 0;
   out_8964357738971059006[186] = 0;
   out_8964357738971059006[187] = 0;
   out_8964357738971059006[188] = 0;
   out_8964357738971059006[189] = 0;
   out_8964357738971059006[190] = 1;
   out_8964357738971059006[191] = 0;
   out_8964357738971059006[192] = 0;
   out_8964357738971059006[193] = 0;
   out_8964357738971059006[194] = 0;
   out_8964357738971059006[195] = 0;
   out_8964357738971059006[196] = 0;
   out_8964357738971059006[197] = 0;
   out_8964357738971059006[198] = 0;
   out_8964357738971059006[199] = 0;
   out_8964357738971059006[200] = 0;
   out_8964357738971059006[201] = 0;
   out_8964357738971059006[202] = 0;
   out_8964357738971059006[203] = 0;
   out_8964357738971059006[204] = 0;
   out_8964357738971059006[205] = 0;
   out_8964357738971059006[206] = 0;
   out_8964357738971059006[207] = 0;
   out_8964357738971059006[208] = 0;
   out_8964357738971059006[209] = 1;
   out_8964357738971059006[210] = 0;
   out_8964357738971059006[211] = 0;
   out_8964357738971059006[212] = 0;
   out_8964357738971059006[213] = 0;
   out_8964357738971059006[214] = 0;
   out_8964357738971059006[215] = 0;
   out_8964357738971059006[216] = 0;
   out_8964357738971059006[217] = 0;
   out_8964357738971059006[218] = 0;
   out_8964357738971059006[219] = 0;
   out_8964357738971059006[220] = 0;
   out_8964357738971059006[221] = 0;
   out_8964357738971059006[222] = 0;
   out_8964357738971059006[223] = 0;
   out_8964357738971059006[224] = 0;
   out_8964357738971059006[225] = 0;
   out_8964357738971059006[226] = 0;
   out_8964357738971059006[227] = 0;
   out_8964357738971059006[228] = 1;
   out_8964357738971059006[229] = 0;
   out_8964357738971059006[230] = 0;
   out_8964357738971059006[231] = 0;
   out_8964357738971059006[232] = 0;
   out_8964357738971059006[233] = 0;
   out_8964357738971059006[234] = 0;
   out_8964357738971059006[235] = 0;
   out_8964357738971059006[236] = 0;
   out_8964357738971059006[237] = 0;
   out_8964357738971059006[238] = 0;
   out_8964357738971059006[239] = 0;
   out_8964357738971059006[240] = 0;
   out_8964357738971059006[241] = 0;
   out_8964357738971059006[242] = 0;
   out_8964357738971059006[243] = 0;
   out_8964357738971059006[244] = 0;
   out_8964357738971059006[245] = 0;
   out_8964357738971059006[246] = 0;
   out_8964357738971059006[247] = 1;
   out_8964357738971059006[248] = 0;
   out_8964357738971059006[249] = 0;
   out_8964357738971059006[250] = 0;
   out_8964357738971059006[251] = 0;
   out_8964357738971059006[252] = 0;
   out_8964357738971059006[253] = 0;
   out_8964357738971059006[254] = 0;
   out_8964357738971059006[255] = 0;
   out_8964357738971059006[256] = 0;
   out_8964357738971059006[257] = 0;
   out_8964357738971059006[258] = 0;
   out_8964357738971059006[259] = 0;
   out_8964357738971059006[260] = 0;
   out_8964357738971059006[261] = 0;
   out_8964357738971059006[262] = 0;
   out_8964357738971059006[263] = 0;
   out_8964357738971059006[264] = 0;
   out_8964357738971059006[265] = 0;
   out_8964357738971059006[266] = 1;
   out_8964357738971059006[267] = 0;
   out_8964357738971059006[268] = 0;
   out_8964357738971059006[269] = 0;
   out_8964357738971059006[270] = 0;
   out_8964357738971059006[271] = 0;
   out_8964357738971059006[272] = 0;
   out_8964357738971059006[273] = 0;
   out_8964357738971059006[274] = 0;
   out_8964357738971059006[275] = 0;
   out_8964357738971059006[276] = 0;
   out_8964357738971059006[277] = 0;
   out_8964357738971059006[278] = 0;
   out_8964357738971059006[279] = 0;
   out_8964357738971059006[280] = 0;
   out_8964357738971059006[281] = 0;
   out_8964357738971059006[282] = 0;
   out_8964357738971059006[283] = 0;
   out_8964357738971059006[284] = 0;
   out_8964357738971059006[285] = 1;
   out_8964357738971059006[286] = 0;
   out_8964357738971059006[287] = 0;
   out_8964357738971059006[288] = 0;
   out_8964357738971059006[289] = 0;
   out_8964357738971059006[290] = 0;
   out_8964357738971059006[291] = 0;
   out_8964357738971059006[292] = 0;
   out_8964357738971059006[293] = 0;
   out_8964357738971059006[294] = 0;
   out_8964357738971059006[295] = 0;
   out_8964357738971059006[296] = 0;
   out_8964357738971059006[297] = 0;
   out_8964357738971059006[298] = 0;
   out_8964357738971059006[299] = 0;
   out_8964357738971059006[300] = 0;
   out_8964357738971059006[301] = 0;
   out_8964357738971059006[302] = 0;
   out_8964357738971059006[303] = 0;
   out_8964357738971059006[304] = 1;
   out_8964357738971059006[305] = 0;
   out_8964357738971059006[306] = 0;
   out_8964357738971059006[307] = 0;
   out_8964357738971059006[308] = 0;
   out_8964357738971059006[309] = 0;
   out_8964357738971059006[310] = 0;
   out_8964357738971059006[311] = 0;
   out_8964357738971059006[312] = 0;
   out_8964357738971059006[313] = 0;
   out_8964357738971059006[314] = 0;
   out_8964357738971059006[315] = 0;
   out_8964357738971059006[316] = 0;
   out_8964357738971059006[317] = 0;
   out_8964357738971059006[318] = 0;
   out_8964357738971059006[319] = 0;
   out_8964357738971059006[320] = 0;
   out_8964357738971059006[321] = 0;
   out_8964357738971059006[322] = 0;
   out_8964357738971059006[323] = 1;
}
void h_4(double *state, double *unused, double *out_2852227208781279617) {
   out_2852227208781279617[0] = state[6] + state[9];
   out_2852227208781279617[1] = state[7] + state[10];
   out_2852227208781279617[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_1069290993065578946) {
   out_1069290993065578946[0] = 0;
   out_1069290993065578946[1] = 0;
   out_1069290993065578946[2] = 0;
   out_1069290993065578946[3] = 0;
   out_1069290993065578946[4] = 0;
   out_1069290993065578946[5] = 0;
   out_1069290993065578946[6] = 1;
   out_1069290993065578946[7] = 0;
   out_1069290993065578946[8] = 0;
   out_1069290993065578946[9] = 1;
   out_1069290993065578946[10] = 0;
   out_1069290993065578946[11] = 0;
   out_1069290993065578946[12] = 0;
   out_1069290993065578946[13] = 0;
   out_1069290993065578946[14] = 0;
   out_1069290993065578946[15] = 0;
   out_1069290993065578946[16] = 0;
   out_1069290993065578946[17] = 0;
   out_1069290993065578946[18] = 0;
   out_1069290993065578946[19] = 0;
   out_1069290993065578946[20] = 0;
   out_1069290993065578946[21] = 0;
   out_1069290993065578946[22] = 0;
   out_1069290993065578946[23] = 0;
   out_1069290993065578946[24] = 0;
   out_1069290993065578946[25] = 1;
   out_1069290993065578946[26] = 0;
   out_1069290993065578946[27] = 0;
   out_1069290993065578946[28] = 1;
   out_1069290993065578946[29] = 0;
   out_1069290993065578946[30] = 0;
   out_1069290993065578946[31] = 0;
   out_1069290993065578946[32] = 0;
   out_1069290993065578946[33] = 0;
   out_1069290993065578946[34] = 0;
   out_1069290993065578946[35] = 0;
   out_1069290993065578946[36] = 0;
   out_1069290993065578946[37] = 0;
   out_1069290993065578946[38] = 0;
   out_1069290993065578946[39] = 0;
   out_1069290993065578946[40] = 0;
   out_1069290993065578946[41] = 0;
   out_1069290993065578946[42] = 0;
   out_1069290993065578946[43] = 0;
   out_1069290993065578946[44] = 1;
   out_1069290993065578946[45] = 0;
   out_1069290993065578946[46] = 0;
   out_1069290993065578946[47] = 1;
   out_1069290993065578946[48] = 0;
   out_1069290993065578946[49] = 0;
   out_1069290993065578946[50] = 0;
   out_1069290993065578946[51] = 0;
   out_1069290993065578946[52] = 0;
   out_1069290993065578946[53] = 0;
}
void h_10(double *state, double *unused, double *out_595663130616009105) {
   out_595663130616009105[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_595663130616009105[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_595663130616009105[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_7104352435485638637) {
   out_7104352435485638637[0] = 0;
   out_7104352435485638637[1] = 9.8100000000000005*cos(state[1]);
   out_7104352435485638637[2] = 0;
   out_7104352435485638637[3] = 0;
   out_7104352435485638637[4] = -state[8];
   out_7104352435485638637[5] = state[7];
   out_7104352435485638637[6] = 0;
   out_7104352435485638637[7] = state[5];
   out_7104352435485638637[8] = -state[4];
   out_7104352435485638637[9] = 0;
   out_7104352435485638637[10] = 0;
   out_7104352435485638637[11] = 0;
   out_7104352435485638637[12] = 1;
   out_7104352435485638637[13] = 0;
   out_7104352435485638637[14] = 0;
   out_7104352435485638637[15] = 1;
   out_7104352435485638637[16] = 0;
   out_7104352435485638637[17] = 0;
   out_7104352435485638637[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_7104352435485638637[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_7104352435485638637[20] = 0;
   out_7104352435485638637[21] = state[8];
   out_7104352435485638637[22] = 0;
   out_7104352435485638637[23] = -state[6];
   out_7104352435485638637[24] = -state[5];
   out_7104352435485638637[25] = 0;
   out_7104352435485638637[26] = state[3];
   out_7104352435485638637[27] = 0;
   out_7104352435485638637[28] = 0;
   out_7104352435485638637[29] = 0;
   out_7104352435485638637[30] = 0;
   out_7104352435485638637[31] = 1;
   out_7104352435485638637[32] = 0;
   out_7104352435485638637[33] = 0;
   out_7104352435485638637[34] = 1;
   out_7104352435485638637[35] = 0;
   out_7104352435485638637[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_7104352435485638637[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_7104352435485638637[38] = 0;
   out_7104352435485638637[39] = -state[7];
   out_7104352435485638637[40] = state[6];
   out_7104352435485638637[41] = 0;
   out_7104352435485638637[42] = state[4];
   out_7104352435485638637[43] = -state[3];
   out_7104352435485638637[44] = 0;
   out_7104352435485638637[45] = 0;
   out_7104352435485638637[46] = 0;
   out_7104352435485638637[47] = 0;
   out_7104352435485638637[48] = 0;
   out_7104352435485638637[49] = 0;
   out_7104352435485638637[50] = 1;
   out_7104352435485638637[51] = 0;
   out_7104352435485638637[52] = 0;
   out_7104352435485638637[53] = 1;
}
void h_13(double *state, double *unused, double *out_2469970909340000873) {
   out_2469970909340000873[0] = state[3];
   out_2469970909340000873[1] = state[4];
   out_2469970909340000873[2] = state[5];
}
void H_13(double *state, double *unused, double *out_2142982832266753855) {
   out_2142982832266753855[0] = 0;
   out_2142982832266753855[1] = 0;
   out_2142982832266753855[2] = 0;
   out_2142982832266753855[3] = 1;
   out_2142982832266753855[4] = 0;
   out_2142982832266753855[5] = 0;
   out_2142982832266753855[6] = 0;
   out_2142982832266753855[7] = 0;
   out_2142982832266753855[8] = 0;
   out_2142982832266753855[9] = 0;
   out_2142982832266753855[10] = 0;
   out_2142982832266753855[11] = 0;
   out_2142982832266753855[12] = 0;
   out_2142982832266753855[13] = 0;
   out_2142982832266753855[14] = 0;
   out_2142982832266753855[15] = 0;
   out_2142982832266753855[16] = 0;
   out_2142982832266753855[17] = 0;
   out_2142982832266753855[18] = 0;
   out_2142982832266753855[19] = 0;
   out_2142982832266753855[20] = 0;
   out_2142982832266753855[21] = 0;
   out_2142982832266753855[22] = 1;
   out_2142982832266753855[23] = 0;
   out_2142982832266753855[24] = 0;
   out_2142982832266753855[25] = 0;
   out_2142982832266753855[26] = 0;
   out_2142982832266753855[27] = 0;
   out_2142982832266753855[28] = 0;
   out_2142982832266753855[29] = 0;
   out_2142982832266753855[30] = 0;
   out_2142982832266753855[31] = 0;
   out_2142982832266753855[32] = 0;
   out_2142982832266753855[33] = 0;
   out_2142982832266753855[34] = 0;
   out_2142982832266753855[35] = 0;
   out_2142982832266753855[36] = 0;
   out_2142982832266753855[37] = 0;
   out_2142982832266753855[38] = 0;
   out_2142982832266753855[39] = 0;
   out_2142982832266753855[40] = 0;
   out_2142982832266753855[41] = 1;
   out_2142982832266753855[42] = 0;
   out_2142982832266753855[43] = 0;
   out_2142982832266753855[44] = 0;
   out_2142982832266753855[45] = 0;
   out_2142982832266753855[46] = 0;
   out_2142982832266753855[47] = 0;
   out_2142982832266753855[48] = 0;
   out_2142982832266753855[49] = 0;
   out_2142982832266753855[50] = 0;
   out_2142982832266753855[51] = 0;
   out_2142982832266753855[52] = 0;
   out_2142982832266753855[53] = 0;
}
void h_14(double *state, double *unused, double *out_7622549111000701598) {
   out_7622549111000701598[0] = state[6];
   out_7622549111000701598[1] = state[7];
   out_7622549111000701598[2] = state[8];
}
void H_14(double *state, double *unused, double *out_2893949863273905583) {
   out_2893949863273905583[0] = 0;
   out_2893949863273905583[1] = 0;
   out_2893949863273905583[2] = 0;
   out_2893949863273905583[3] = 0;
   out_2893949863273905583[4] = 0;
   out_2893949863273905583[5] = 0;
   out_2893949863273905583[6] = 1;
   out_2893949863273905583[7] = 0;
   out_2893949863273905583[8] = 0;
   out_2893949863273905583[9] = 0;
   out_2893949863273905583[10] = 0;
   out_2893949863273905583[11] = 0;
   out_2893949863273905583[12] = 0;
   out_2893949863273905583[13] = 0;
   out_2893949863273905583[14] = 0;
   out_2893949863273905583[15] = 0;
   out_2893949863273905583[16] = 0;
   out_2893949863273905583[17] = 0;
   out_2893949863273905583[18] = 0;
   out_2893949863273905583[19] = 0;
   out_2893949863273905583[20] = 0;
   out_2893949863273905583[21] = 0;
   out_2893949863273905583[22] = 0;
   out_2893949863273905583[23] = 0;
   out_2893949863273905583[24] = 0;
   out_2893949863273905583[25] = 1;
   out_2893949863273905583[26] = 0;
   out_2893949863273905583[27] = 0;
   out_2893949863273905583[28] = 0;
   out_2893949863273905583[29] = 0;
   out_2893949863273905583[30] = 0;
   out_2893949863273905583[31] = 0;
   out_2893949863273905583[32] = 0;
   out_2893949863273905583[33] = 0;
   out_2893949863273905583[34] = 0;
   out_2893949863273905583[35] = 0;
   out_2893949863273905583[36] = 0;
   out_2893949863273905583[37] = 0;
   out_2893949863273905583[38] = 0;
   out_2893949863273905583[39] = 0;
   out_2893949863273905583[40] = 0;
   out_2893949863273905583[41] = 0;
   out_2893949863273905583[42] = 0;
   out_2893949863273905583[43] = 0;
   out_2893949863273905583[44] = 1;
   out_2893949863273905583[45] = 0;
   out_2893949863273905583[46] = 0;
   out_2893949863273905583[47] = 0;
   out_2893949863273905583[48] = 0;
   out_2893949863273905583[49] = 0;
   out_2893949863273905583[50] = 0;
   out_2893949863273905583[51] = 0;
   out_2893949863273905583[52] = 0;
   out_2893949863273905583[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_8260025774752176747) {
  err_fun(nom_x, delta_x, out_8260025774752176747);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_382816153589826267) {
  inv_err_fun(nom_x, true_x, out_382816153589826267);
}
void pose_H_mod_fun(double *state, double *out_4778790813686379775) {
  H_mod_fun(state, out_4778790813686379775);
}
void pose_f_fun(double *state, double dt, double *out_2224927705839095036) {
  f_fun(state,  dt, out_2224927705839095036);
}
void pose_F_fun(double *state, double dt, double *out_8964357738971059006) {
  F_fun(state,  dt, out_8964357738971059006);
}
void pose_h_4(double *state, double *unused, double *out_2852227208781279617) {
  h_4(state, unused, out_2852227208781279617);
}
void pose_H_4(double *state, double *unused, double *out_1069290993065578946) {
  H_4(state, unused, out_1069290993065578946);
}
void pose_h_10(double *state, double *unused, double *out_595663130616009105) {
  h_10(state, unused, out_595663130616009105);
}
void pose_H_10(double *state, double *unused, double *out_7104352435485638637) {
  H_10(state, unused, out_7104352435485638637);
}
void pose_h_13(double *state, double *unused, double *out_2469970909340000873) {
  h_13(state, unused, out_2469970909340000873);
}
void pose_H_13(double *state, double *unused, double *out_2142982832266753855) {
  H_13(state, unused, out_2142982832266753855);
}
void pose_h_14(double *state, double *unused, double *out_7622549111000701598) {
  h_14(state, unused, out_7622549111000701598);
}
void pose_H_14(double *state, double *unused, double *out_2893949863273905583) {
  H_14(state, unused, out_2893949863273905583);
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
