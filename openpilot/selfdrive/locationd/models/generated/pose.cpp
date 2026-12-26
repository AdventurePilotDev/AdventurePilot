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
void err_fun(double *nom_x, double *delta_x, double *out_6501064202225882545) {
   out_6501064202225882545[0] = delta_x[0] + nom_x[0];
   out_6501064202225882545[1] = delta_x[1] + nom_x[1];
   out_6501064202225882545[2] = delta_x[2] + nom_x[2];
   out_6501064202225882545[3] = delta_x[3] + nom_x[3];
   out_6501064202225882545[4] = delta_x[4] + nom_x[4];
   out_6501064202225882545[5] = delta_x[5] + nom_x[5];
   out_6501064202225882545[6] = delta_x[6] + nom_x[6];
   out_6501064202225882545[7] = delta_x[7] + nom_x[7];
   out_6501064202225882545[8] = delta_x[8] + nom_x[8];
   out_6501064202225882545[9] = delta_x[9] + nom_x[9];
   out_6501064202225882545[10] = delta_x[10] + nom_x[10];
   out_6501064202225882545[11] = delta_x[11] + nom_x[11];
   out_6501064202225882545[12] = delta_x[12] + nom_x[12];
   out_6501064202225882545[13] = delta_x[13] + nom_x[13];
   out_6501064202225882545[14] = delta_x[14] + nom_x[14];
   out_6501064202225882545[15] = delta_x[15] + nom_x[15];
   out_6501064202225882545[16] = delta_x[16] + nom_x[16];
   out_6501064202225882545[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7743349045956638728) {
   out_7743349045956638728[0] = -nom_x[0] + true_x[0];
   out_7743349045956638728[1] = -nom_x[1] + true_x[1];
   out_7743349045956638728[2] = -nom_x[2] + true_x[2];
   out_7743349045956638728[3] = -nom_x[3] + true_x[3];
   out_7743349045956638728[4] = -nom_x[4] + true_x[4];
   out_7743349045956638728[5] = -nom_x[5] + true_x[5];
   out_7743349045956638728[6] = -nom_x[6] + true_x[6];
   out_7743349045956638728[7] = -nom_x[7] + true_x[7];
   out_7743349045956638728[8] = -nom_x[8] + true_x[8];
   out_7743349045956638728[9] = -nom_x[9] + true_x[9];
   out_7743349045956638728[10] = -nom_x[10] + true_x[10];
   out_7743349045956638728[11] = -nom_x[11] + true_x[11];
   out_7743349045956638728[12] = -nom_x[12] + true_x[12];
   out_7743349045956638728[13] = -nom_x[13] + true_x[13];
   out_7743349045956638728[14] = -nom_x[14] + true_x[14];
   out_7743349045956638728[15] = -nom_x[15] + true_x[15];
   out_7743349045956638728[16] = -nom_x[16] + true_x[16];
   out_7743349045956638728[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_8797390082079685110) {
   out_8797390082079685110[0] = 1.0;
   out_8797390082079685110[1] = 0.0;
   out_8797390082079685110[2] = 0.0;
   out_8797390082079685110[3] = 0.0;
   out_8797390082079685110[4] = 0.0;
   out_8797390082079685110[5] = 0.0;
   out_8797390082079685110[6] = 0.0;
   out_8797390082079685110[7] = 0.0;
   out_8797390082079685110[8] = 0.0;
   out_8797390082079685110[9] = 0.0;
   out_8797390082079685110[10] = 0.0;
   out_8797390082079685110[11] = 0.0;
   out_8797390082079685110[12] = 0.0;
   out_8797390082079685110[13] = 0.0;
   out_8797390082079685110[14] = 0.0;
   out_8797390082079685110[15] = 0.0;
   out_8797390082079685110[16] = 0.0;
   out_8797390082079685110[17] = 0.0;
   out_8797390082079685110[18] = 0.0;
   out_8797390082079685110[19] = 1.0;
   out_8797390082079685110[20] = 0.0;
   out_8797390082079685110[21] = 0.0;
   out_8797390082079685110[22] = 0.0;
   out_8797390082079685110[23] = 0.0;
   out_8797390082079685110[24] = 0.0;
   out_8797390082079685110[25] = 0.0;
   out_8797390082079685110[26] = 0.0;
   out_8797390082079685110[27] = 0.0;
   out_8797390082079685110[28] = 0.0;
   out_8797390082079685110[29] = 0.0;
   out_8797390082079685110[30] = 0.0;
   out_8797390082079685110[31] = 0.0;
   out_8797390082079685110[32] = 0.0;
   out_8797390082079685110[33] = 0.0;
   out_8797390082079685110[34] = 0.0;
   out_8797390082079685110[35] = 0.0;
   out_8797390082079685110[36] = 0.0;
   out_8797390082079685110[37] = 0.0;
   out_8797390082079685110[38] = 1.0;
   out_8797390082079685110[39] = 0.0;
   out_8797390082079685110[40] = 0.0;
   out_8797390082079685110[41] = 0.0;
   out_8797390082079685110[42] = 0.0;
   out_8797390082079685110[43] = 0.0;
   out_8797390082079685110[44] = 0.0;
   out_8797390082079685110[45] = 0.0;
   out_8797390082079685110[46] = 0.0;
   out_8797390082079685110[47] = 0.0;
   out_8797390082079685110[48] = 0.0;
   out_8797390082079685110[49] = 0.0;
   out_8797390082079685110[50] = 0.0;
   out_8797390082079685110[51] = 0.0;
   out_8797390082079685110[52] = 0.0;
   out_8797390082079685110[53] = 0.0;
   out_8797390082079685110[54] = 0.0;
   out_8797390082079685110[55] = 0.0;
   out_8797390082079685110[56] = 0.0;
   out_8797390082079685110[57] = 1.0;
   out_8797390082079685110[58] = 0.0;
   out_8797390082079685110[59] = 0.0;
   out_8797390082079685110[60] = 0.0;
   out_8797390082079685110[61] = 0.0;
   out_8797390082079685110[62] = 0.0;
   out_8797390082079685110[63] = 0.0;
   out_8797390082079685110[64] = 0.0;
   out_8797390082079685110[65] = 0.0;
   out_8797390082079685110[66] = 0.0;
   out_8797390082079685110[67] = 0.0;
   out_8797390082079685110[68] = 0.0;
   out_8797390082079685110[69] = 0.0;
   out_8797390082079685110[70] = 0.0;
   out_8797390082079685110[71] = 0.0;
   out_8797390082079685110[72] = 0.0;
   out_8797390082079685110[73] = 0.0;
   out_8797390082079685110[74] = 0.0;
   out_8797390082079685110[75] = 0.0;
   out_8797390082079685110[76] = 1.0;
   out_8797390082079685110[77] = 0.0;
   out_8797390082079685110[78] = 0.0;
   out_8797390082079685110[79] = 0.0;
   out_8797390082079685110[80] = 0.0;
   out_8797390082079685110[81] = 0.0;
   out_8797390082079685110[82] = 0.0;
   out_8797390082079685110[83] = 0.0;
   out_8797390082079685110[84] = 0.0;
   out_8797390082079685110[85] = 0.0;
   out_8797390082079685110[86] = 0.0;
   out_8797390082079685110[87] = 0.0;
   out_8797390082079685110[88] = 0.0;
   out_8797390082079685110[89] = 0.0;
   out_8797390082079685110[90] = 0.0;
   out_8797390082079685110[91] = 0.0;
   out_8797390082079685110[92] = 0.0;
   out_8797390082079685110[93] = 0.0;
   out_8797390082079685110[94] = 0.0;
   out_8797390082079685110[95] = 1.0;
   out_8797390082079685110[96] = 0.0;
   out_8797390082079685110[97] = 0.0;
   out_8797390082079685110[98] = 0.0;
   out_8797390082079685110[99] = 0.0;
   out_8797390082079685110[100] = 0.0;
   out_8797390082079685110[101] = 0.0;
   out_8797390082079685110[102] = 0.0;
   out_8797390082079685110[103] = 0.0;
   out_8797390082079685110[104] = 0.0;
   out_8797390082079685110[105] = 0.0;
   out_8797390082079685110[106] = 0.0;
   out_8797390082079685110[107] = 0.0;
   out_8797390082079685110[108] = 0.0;
   out_8797390082079685110[109] = 0.0;
   out_8797390082079685110[110] = 0.0;
   out_8797390082079685110[111] = 0.0;
   out_8797390082079685110[112] = 0.0;
   out_8797390082079685110[113] = 0.0;
   out_8797390082079685110[114] = 1.0;
   out_8797390082079685110[115] = 0.0;
   out_8797390082079685110[116] = 0.0;
   out_8797390082079685110[117] = 0.0;
   out_8797390082079685110[118] = 0.0;
   out_8797390082079685110[119] = 0.0;
   out_8797390082079685110[120] = 0.0;
   out_8797390082079685110[121] = 0.0;
   out_8797390082079685110[122] = 0.0;
   out_8797390082079685110[123] = 0.0;
   out_8797390082079685110[124] = 0.0;
   out_8797390082079685110[125] = 0.0;
   out_8797390082079685110[126] = 0.0;
   out_8797390082079685110[127] = 0.0;
   out_8797390082079685110[128] = 0.0;
   out_8797390082079685110[129] = 0.0;
   out_8797390082079685110[130] = 0.0;
   out_8797390082079685110[131] = 0.0;
   out_8797390082079685110[132] = 0.0;
   out_8797390082079685110[133] = 1.0;
   out_8797390082079685110[134] = 0.0;
   out_8797390082079685110[135] = 0.0;
   out_8797390082079685110[136] = 0.0;
   out_8797390082079685110[137] = 0.0;
   out_8797390082079685110[138] = 0.0;
   out_8797390082079685110[139] = 0.0;
   out_8797390082079685110[140] = 0.0;
   out_8797390082079685110[141] = 0.0;
   out_8797390082079685110[142] = 0.0;
   out_8797390082079685110[143] = 0.0;
   out_8797390082079685110[144] = 0.0;
   out_8797390082079685110[145] = 0.0;
   out_8797390082079685110[146] = 0.0;
   out_8797390082079685110[147] = 0.0;
   out_8797390082079685110[148] = 0.0;
   out_8797390082079685110[149] = 0.0;
   out_8797390082079685110[150] = 0.0;
   out_8797390082079685110[151] = 0.0;
   out_8797390082079685110[152] = 1.0;
   out_8797390082079685110[153] = 0.0;
   out_8797390082079685110[154] = 0.0;
   out_8797390082079685110[155] = 0.0;
   out_8797390082079685110[156] = 0.0;
   out_8797390082079685110[157] = 0.0;
   out_8797390082079685110[158] = 0.0;
   out_8797390082079685110[159] = 0.0;
   out_8797390082079685110[160] = 0.0;
   out_8797390082079685110[161] = 0.0;
   out_8797390082079685110[162] = 0.0;
   out_8797390082079685110[163] = 0.0;
   out_8797390082079685110[164] = 0.0;
   out_8797390082079685110[165] = 0.0;
   out_8797390082079685110[166] = 0.0;
   out_8797390082079685110[167] = 0.0;
   out_8797390082079685110[168] = 0.0;
   out_8797390082079685110[169] = 0.0;
   out_8797390082079685110[170] = 0.0;
   out_8797390082079685110[171] = 1.0;
   out_8797390082079685110[172] = 0.0;
   out_8797390082079685110[173] = 0.0;
   out_8797390082079685110[174] = 0.0;
   out_8797390082079685110[175] = 0.0;
   out_8797390082079685110[176] = 0.0;
   out_8797390082079685110[177] = 0.0;
   out_8797390082079685110[178] = 0.0;
   out_8797390082079685110[179] = 0.0;
   out_8797390082079685110[180] = 0.0;
   out_8797390082079685110[181] = 0.0;
   out_8797390082079685110[182] = 0.0;
   out_8797390082079685110[183] = 0.0;
   out_8797390082079685110[184] = 0.0;
   out_8797390082079685110[185] = 0.0;
   out_8797390082079685110[186] = 0.0;
   out_8797390082079685110[187] = 0.0;
   out_8797390082079685110[188] = 0.0;
   out_8797390082079685110[189] = 0.0;
   out_8797390082079685110[190] = 1.0;
   out_8797390082079685110[191] = 0.0;
   out_8797390082079685110[192] = 0.0;
   out_8797390082079685110[193] = 0.0;
   out_8797390082079685110[194] = 0.0;
   out_8797390082079685110[195] = 0.0;
   out_8797390082079685110[196] = 0.0;
   out_8797390082079685110[197] = 0.0;
   out_8797390082079685110[198] = 0.0;
   out_8797390082079685110[199] = 0.0;
   out_8797390082079685110[200] = 0.0;
   out_8797390082079685110[201] = 0.0;
   out_8797390082079685110[202] = 0.0;
   out_8797390082079685110[203] = 0.0;
   out_8797390082079685110[204] = 0.0;
   out_8797390082079685110[205] = 0.0;
   out_8797390082079685110[206] = 0.0;
   out_8797390082079685110[207] = 0.0;
   out_8797390082079685110[208] = 0.0;
   out_8797390082079685110[209] = 1.0;
   out_8797390082079685110[210] = 0.0;
   out_8797390082079685110[211] = 0.0;
   out_8797390082079685110[212] = 0.0;
   out_8797390082079685110[213] = 0.0;
   out_8797390082079685110[214] = 0.0;
   out_8797390082079685110[215] = 0.0;
   out_8797390082079685110[216] = 0.0;
   out_8797390082079685110[217] = 0.0;
   out_8797390082079685110[218] = 0.0;
   out_8797390082079685110[219] = 0.0;
   out_8797390082079685110[220] = 0.0;
   out_8797390082079685110[221] = 0.0;
   out_8797390082079685110[222] = 0.0;
   out_8797390082079685110[223] = 0.0;
   out_8797390082079685110[224] = 0.0;
   out_8797390082079685110[225] = 0.0;
   out_8797390082079685110[226] = 0.0;
   out_8797390082079685110[227] = 0.0;
   out_8797390082079685110[228] = 1.0;
   out_8797390082079685110[229] = 0.0;
   out_8797390082079685110[230] = 0.0;
   out_8797390082079685110[231] = 0.0;
   out_8797390082079685110[232] = 0.0;
   out_8797390082079685110[233] = 0.0;
   out_8797390082079685110[234] = 0.0;
   out_8797390082079685110[235] = 0.0;
   out_8797390082079685110[236] = 0.0;
   out_8797390082079685110[237] = 0.0;
   out_8797390082079685110[238] = 0.0;
   out_8797390082079685110[239] = 0.0;
   out_8797390082079685110[240] = 0.0;
   out_8797390082079685110[241] = 0.0;
   out_8797390082079685110[242] = 0.0;
   out_8797390082079685110[243] = 0.0;
   out_8797390082079685110[244] = 0.0;
   out_8797390082079685110[245] = 0.0;
   out_8797390082079685110[246] = 0.0;
   out_8797390082079685110[247] = 1.0;
   out_8797390082079685110[248] = 0.0;
   out_8797390082079685110[249] = 0.0;
   out_8797390082079685110[250] = 0.0;
   out_8797390082079685110[251] = 0.0;
   out_8797390082079685110[252] = 0.0;
   out_8797390082079685110[253] = 0.0;
   out_8797390082079685110[254] = 0.0;
   out_8797390082079685110[255] = 0.0;
   out_8797390082079685110[256] = 0.0;
   out_8797390082079685110[257] = 0.0;
   out_8797390082079685110[258] = 0.0;
   out_8797390082079685110[259] = 0.0;
   out_8797390082079685110[260] = 0.0;
   out_8797390082079685110[261] = 0.0;
   out_8797390082079685110[262] = 0.0;
   out_8797390082079685110[263] = 0.0;
   out_8797390082079685110[264] = 0.0;
   out_8797390082079685110[265] = 0.0;
   out_8797390082079685110[266] = 1.0;
   out_8797390082079685110[267] = 0.0;
   out_8797390082079685110[268] = 0.0;
   out_8797390082079685110[269] = 0.0;
   out_8797390082079685110[270] = 0.0;
   out_8797390082079685110[271] = 0.0;
   out_8797390082079685110[272] = 0.0;
   out_8797390082079685110[273] = 0.0;
   out_8797390082079685110[274] = 0.0;
   out_8797390082079685110[275] = 0.0;
   out_8797390082079685110[276] = 0.0;
   out_8797390082079685110[277] = 0.0;
   out_8797390082079685110[278] = 0.0;
   out_8797390082079685110[279] = 0.0;
   out_8797390082079685110[280] = 0.0;
   out_8797390082079685110[281] = 0.0;
   out_8797390082079685110[282] = 0.0;
   out_8797390082079685110[283] = 0.0;
   out_8797390082079685110[284] = 0.0;
   out_8797390082079685110[285] = 1.0;
   out_8797390082079685110[286] = 0.0;
   out_8797390082079685110[287] = 0.0;
   out_8797390082079685110[288] = 0.0;
   out_8797390082079685110[289] = 0.0;
   out_8797390082079685110[290] = 0.0;
   out_8797390082079685110[291] = 0.0;
   out_8797390082079685110[292] = 0.0;
   out_8797390082079685110[293] = 0.0;
   out_8797390082079685110[294] = 0.0;
   out_8797390082079685110[295] = 0.0;
   out_8797390082079685110[296] = 0.0;
   out_8797390082079685110[297] = 0.0;
   out_8797390082079685110[298] = 0.0;
   out_8797390082079685110[299] = 0.0;
   out_8797390082079685110[300] = 0.0;
   out_8797390082079685110[301] = 0.0;
   out_8797390082079685110[302] = 0.0;
   out_8797390082079685110[303] = 0.0;
   out_8797390082079685110[304] = 1.0;
   out_8797390082079685110[305] = 0.0;
   out_8797390082079685110[306] = 0.0;
   out_8797390082079685110[307] = 0.0;
   out_8797390082079685110[308] = 0.0;
   out_8797390082079685110[309] = 0.0;
   out_8797390082079685110[310] = 0.0;
   out_8797390082079685110[311] = 0.0;
   out_8797390082079685110[312] = 0.0;
   out_8797390082079685110[313] = 0.0;
   out_8797390082079685110[314] = 0.0;
   out_8797390082079685110[315] = 0.0;
   out_8797390082079685110[316] = 0.0;
   out_8797390082079685110[317] = 0.0;
   out_8797390082079685110[318] = 0.0;
   out_8797390082079685110[319] = 0.0;
   out_8797390082079685110[320] = 0.0;
   out_8797390082079685110[321] = 0.0;
   out_8797390082079685110[322] = 0.0;
   out_8797390082079685110[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_4979351126940454305) {
   out_4979351126940454305[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_4979351126940454305[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_4979351126940454305[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_4979351126940454305[3] = dt*state[12] + state[3];
   out_4979351126940454305[4] = dt*state[13] + state[4];
   out_4979351126940454305[5] = dt*state[14] + state[5];
   out_4979351126940454305[6] = state[6];
   out_4979351126940454305[7] = state[7];
   out_4979351126940454305[8] = state[8];
   out_4979351126940454305[9] = state[9];
   out_4979351126940454305[10] = state[10];
   out_4979351126940454305[11] = state[11];
   out_4979351126940454305[12] = state[12];
   out_4979351126940454305[13] = state[13];
   out_4979351126940454305[14] = state[14];
   out_4979351126940454305[15] = state[15];
   out_4979351126940454305[16] = state[16];
   out_4979351126940454305[17] = state[17];
}
void F_fun(double *state, double dt, double *out_1957193671753326845) {
   out_1957193671753326845[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1957193671753326845[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1957193671753326845[2] = 0;
   out_1957193671753326845[3] = 0;
   out_1957193671753326845[4] = 0;
   out_1957193671753326845[5] = 0;
   out_1957193671753326845[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1957193671753326845[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1957193671753326845[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1957193671753326845[9] = 0;
   out_1957193671753326845[10] = 0;
   out_1957193671753326845[11] = 0;
   out_1957193671753326845[12] = 0;
   out_1957193671753326845[13] = 0;
   out_1957193671753326845[14] = 0;
   out_1957193671753326845[15] = 0;
   out_1957193671753326845[16] = 0;
   out_1957193671753326845[17] = 0;
   out_1957193671753326845[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1957193671753326845[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1957193671753326845[20] = 0;
   out_1957193671753326845[21] = 0;
   out_1957193671753326845[22] = 0;
   out_1957193671753326845[23] = 0;
   out_1957193671753326845[24] = 0;
   out_1957193671753326845[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1957193671753326845[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1957193671753326845[27] = 0;
   out_1957193671753326845[28] = 0;
   out_1957193671753326845[29] = 0;
   out_1957193671753326845[30] = 0;
   out_1957193671753326845[31] = 0;
   out_1957193671753326845[32] = 0;
   out_1957193671753326845[33] = 0;
   out_1957193671753326845[34] = 0;
   out_1957193671753326845[35] = 0;
   out_1957193671753326845[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1957193671753326845[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1957193671753326845[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1957193671753326845[39] = 0;
   out_1957193671753326845[40] = 0;
   out_1957193671753326845[41] = 0;
   out_1957193671753326845[42] = 0;
   out_1957193671753326845[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1957193671753326845[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1957193671753326845[45] = 0;
   out_1957193671753326845[46] = 0;
   out_1957193671753326845[47] = 0;
   out_1957193671753326845[48] = 0;
   out_1957193671753326845[49] = 0;
   out_1957193671753326845[50] = 0;
   out_1957193671753326845[51] = 0;
   out_1957193671753326845[52] = 0;
   out_1957193671753326845[53] = 0;
   out_1957193671753326845[54] = 0;
   out_1957193671753326845[55] = 0;
   out_1957193671753326845[56] = 0;
   out_1957193671753326845[57] = 1;
   out_1957193671753326845[58] = 0;
   out_1957193671753326845[59] = 0;
   out_1957193671753326845[60] = 0;
   out_1957193671753326845[61] = 0;
   out_1957193671753326845[62] = 0;
   out_1957193671753326845[63] = 0;
   out_1957193671753326845[64] = 0;
   out_1957193671753326845[65] = 0;
   out_1957193671753326845[66] = dt;
   out_1957193671753326845[67] = 0;
   out_1957193671753326845[68] = 0;
   out_1957193671753326845[69] = 0;
   out_1957193671753326845[70] = 0;
   out_1957193671753326845[71] = 0;
   out_1957193671753326845[72] = 0;
   out_1957193671753326845[73] = 0;
   out_1957193671753326845[74] = 0;
   out_1957193671753326845[75] = 0;
   out_1957193671753326845[76] = 1;
   out_1957193671753326845[77] = 0;
   out_1957193671753326845[78] = 0;
   out_1957193671753326845[79] = 0;
   out_1957193671753326845[80] = 0;
   out_1957193671753326845[81] = 0;
   out_1957193671753326845[82] = 0;
   out_1957193671753326845[83] = 0;
   out_1957193671753326845[84] = 0;
   out_1957193671753326845[85] = dt;
   out_1957193671753326845[86] = 0;
   out_1957193671753326845[87] = 0;
   out_1957193671753326845[88] = 0;
   out_1957193671753326845[89] = 0;
   out_1957193671753326845[90] = 0;
   out_1957193671753326845[91] = 0;
   out_1957193671753326845[92] = 0;
   out_1957193671753326845[93] = 0;
   out_1957193671753326845[94] = 0;
   out_1957193671753326845[95] = 1;
   out_1957193671753326845[96] = 0;
   out_1957193671753326845[97] = 0;
   out_1957193671753326845[98] = 0;
   out_1957193671753326845[99] = 0;
   out_1957193671753326845[100] = 0;
   out_1957193671753326845[101] = 0;
   out_1957193671753326845[102] = 0;
   out_1957193671753326845[103] = 0;
   out_1957193671753326845[104] = dt;
   out_1957193671753326845[105] = 0;
   out_1957193671753326845[106] = 0;
   out_1957193671753326845[107] = 0;
   out_1957193671753326845[108] = 0;
   out_1957193671753326845[109] = 0;
   out_1957193671753326845[110] = 0;
   out_1957193671753326845[111] = 0;
   out_1957193671753326845[112] = 0;
   out_1957193671753326845[113] = 0;
   out_1957193671753326845[114] = 1;
   out_1957193671753326845[115] = 0;
   out_1957193671753326845[116] = 0;
   out_1957193671753326845[117] = 0;
   out_1957193671753326845[118] = 0;
   out_1957193671753326845[119] = 0;
   out_1957193671753326845[120] = 0;
   out_1957193671753326845[121] = 0;
   out_1957193671753326845[122] = 0;
   out_1957193671753326845[123] = 0;
   out_1957193671753326845[124] = 0;
   out_1957193671753326845[125] = 0;
   out_1957193671753326845[126] = 0;
   out_1957193671753326845[127] = 0;
   out_1957193671753326845[128] = 0;
   out_1957193671753326845[129] = 0;
   out_1957193671753326845[130] = 0;
   out_1957193671753326845[131] = 0;
   out_1957193671753326845[132] = 0;
   out_1957193671753326845[133] = 1;
   out_1957193671753326845[134] = 0;
   out_1957193671753326845[135] = 0;
   out_1957193671753326845[136] = 0;
   out_1957193671753326845[137] = 0;
   out_1957193671753326845[138] = 0;
   out_1957193671753326845[139] = 0;
   out_1957193671753326845[140] = 0;
   out_1957193671753326845[141] = 0;
   out_1957193671753326845[142] = 0;
   out_1957193671753326845[143] = 0;
   out_1957193671753326845[144] = 0;
   out_1957193671753326845[145] = 0;
   out_1957193671753326845[146] = 0;
   out_1957193671753326845[147] = 0;
   out_1957193671753326845[148] = 0;
   out_1957193671753326845[149] = 0;
   out_1957193671753326845[150] = 0;
   out_1957193671753326845[151] = 0;
   out_1957193671753326845[152] = 1;
   out_1957193671753326845[153] = 0;
   out_1957193671753326845[154] = 0;
   out_1957193671753326845[155] = 0;
   out_1957193671753326845[156] = 0;
   out_1957193671753326845[157] = 0;
   out_1957193671753326845[158] = 0;
   out_1957193671753326845[159] = 0;
   out_1957193671753326845[160] = 0;
   out_1957193671753326845[161] = 0;
   out_1957193671753326845[162] = 0;
   out_1957193671753326845[163] = 0;
   out_1957193671753326845[164] = 0;
   out_1957193671753326845[165] = 0;
   out_1957193671753326845[166] = 0;
   out_1957193671753326845[167] = 0;
   out_1957193671753326845[168] = 0;
   out_1957193671753326845[169] = 0;
   out_1957193671753326845[170] = 0;
   out_1957193671753326845[171] = 1;
   out_1957193671753326845[172] = 0;
   out_1957193671753326845[173] = 0;
   out_1957193671753326845[174] = 0;
   out_1957193671753326845[175] = 0;
   out_1957193671753326845[176] = 0;
   out_1957193671753326845[177] = 0;
   out_1957193671753326845[178] = 0;
   out_1957193671753326845[179] = 0;
   out_1957193671753326845[180] = 0;
   out_1957193671753326845[181] = 0;
   out_1957193671753326845[182] = 0;
   out_1957193671753326845[183] = 0;
   out_1957193671753326845[184] = 0;
   out_1957193671753326845[185] = 0;
   out_1957193671753326845[186] = 0;
   out_1957193671753326845[187] = 0;
   out_1957193671753326845[188] = 0;
   out_1957193671753326845[189] = 0;
   out_1957193671753326845[190] = 1;
   out_1957193671753326845[191] = 0;
   out_1957193671753326845[192] = 0;
   out_1957193671753326845[193] = 0;
   out_1957193671753326845[194] = 0;
   out_1957193671753326845[195] = 0;
   out_1957193671753326845[196] = 0;
   out_1957193671753326845[197] = 0;
   out_1957193671753326845[198] = 0;
   out_1957193671753326845[199] = 0;
   out_1957193671753326845[200] = 0;
   out_1957193671753326845[201] = 0;
   out_1957193671753326845[202] = 0;
   out_1957193671753326845[203] = 0;
   out_1957193671753326845[204] = 0;
   out_1957193671753326845[205] = 0;
   out_1957193671753326845[206] = 0;
   out_1957193671753326845[207] = 0;
   out_1957193671753326845[208] = 0;
   out_1957193671753326845[209] = 1;
   out_1957193671753326845[210] = 0;
   out_1957193671753326845[211] = 0;
   out_1957193671753326845[212] = 0;
   out_1957193671753326845[213] = 0;
   out_1957193671753326845[214] = 0;
   out_1957193671753326845[215] = 0;
   out_1957193671753326845[216] = 0;
   out_1957193671753326845[217] = 0;
   out_1957193671753326845[218] = 0;
   out_1957193671753326845[219] = 0;
   out_1957193671753326845[220] = 0;
   out_1957193671753326845[221] = 0;
   out_1957193671753326845[222] = 0;
   out_1957193671753326845[223] = 0;
   out_1957193671753326845[224] = 0;
   out_1957193671753326845[225] = 0;
   out_1957193671753326845[226] = 0;
   out_1957193671753326845[227] = 0;
   out_1957193671753326845[228] = 1;
   out_1957193671753326845[229] = 0;
   out_1957193671753326845[230] = 0;
   out_1957193671753326845[231] = 0;
   out_1957193671753326845[232] = 0;
   out_1957193671753326845[233] = 0;
   out_1957193671753326845[234] = 0;
   out_1957193671753326845[235] = 0;
   out_1957193671753326845[236] = 0;
   out_1957193671753326845[237] = 0;
   out_1957193671753326845[238] = 0;
   out_1957193671753326845[239] = 0;
   out_1957193671753326845[240] = 0;
   out_1957193671753326845[241] = 0;
   out_1957193671753326845[242] = 0;
   out_1957193671753326845[243] = 0;
   out_1957193671753326845[244] = 0;
   out_1957193671753326845[245] = 0;
   out_1957193671753326845[246] = 0;
   out_1957193671753326845[247] = 1;
   out_1957193671753326845[248] = 0;
   out_1957193671753326845[249] = 0;
   out_1957193671753326845[250] = 0;
   out_1957193671753326845[251] = 0;
   out_1957193671753326845[252] = 0;
   out_1957193671753326845[253] = 0;
   out_1957193671753326845[254] = 0;
   out_1957193671753326845[255] = 0;
   out_1957193671753326845[256] = 0;
   out_1957193671753326845[257] = 0;
   out_1957193671753326845[258] = 0;
   out_1957193671753326845[259] = 0;
   out_1957193671753326845[260] = 0;
   out_1957193671753326845[261] = 0;
   out_1957193671753326845[262] = 0;
   out_1957193671753326845[263] = 0;
   out_1957193671753326845[264] = 0;
   out_1957193671753326845[265] = 0;
   out_1957193671753326845[266] = 1;
   out_1957193671753326845[267] = 0;
   out_1957193671753326845[268] = 0;
   out_1957193671753326845[269] = 0;
   out_1957193671753326845[270] = 0;
   out_1957193671753326845[271] = 0;
   out_1957193671753326845[272] = 0;
   out_1957193671753326845[273] = 0;
   out_1957193671753326845[274] = 0;
   out_1957193671753326845[275] = 0;
   out_1957193671753326845[276] = 0;
   out_1957193671753326845[277] = 0;
   out_1957193671753326845[278] = 0;
   out_1957193671753326845[279] = 0;
   out_1957193671753326845[280] = 0;
   out_1957193671753326845[281] = 0;
   out_1957193671753326845[282] = 0;
   out_1957193671753326845[283] = 0;
   out_1957193671753326845[284] = 0;
   out_1957193671753326845[285] = 1;
   out_1957193671753326845[286] = 0;
   out_1957193671753326845[287] = 0;
   out_1957193671753326845[288] = 0;
   out_1957193671753326845[289] = 0;
   out_1957193671753326845[290] = 0;
   out_1957193671753326845[291] = 0;
   out_1957193671753326845[292] = 0;
   out_1957193671753326845[293] = 0;
   out_1957193671753326845[294] = 0;
   out_1957193671753326845[295] = 0;
   out_1957193671753326845[296] = 0;
   out_1957193671753326845[297] = 0;
   out_1957193671753326845[298] = 0;
   out_1957193671753326845[299] = 0;
   out_1957193671753326845[300] = 0;
   out_1957193671753326845[301] = 0;
   out_1957193671753326845[302] = 0;
   out_1957193671753326845[303] = 0;
   out_1957193671753326845[304] = 1;
   out_1957193671753326845[305] = 0;
   out_1957193671753326845[306] = 0;
   out_1957193671753326845[307] = 0;
   out_1957193671753326845[308] = 0;
   out_1957193671753326845[309] = 0;
   out_1957193671753326845[310] = 0;
   out_1957193671753326845[311] = 0;
   out_1957193671753326845[312] = 0;
   out_1957193671753326845[313] = 0;
   out_1957193671753326845[314] = 0;
   out_1957193671753326845[315] = 0;
   out_1957193671753326845[316] = 0;
   out_1957193671753326845[317] = 0;
   out_1957193671753326845[318] = 0;
   out_1957193671753326845[319] = 0;
   out_1957193671753326845[320] = 0;
   out_1957193671753326845[321] = 0;
   out_1957193671753326845[322] = 0;
   out_1957193671753326845[323] = 1;
}
void h_4(double *state, double *unused, double *out_1420479415166914340) {
   out_1420479415166914340[0] = state[6] + state[9];
   out_1420479415166914340[1] = state[7] + state[10];
   out_1420479415166914340[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_1449049107656641739) {
   out_1449049107656641739[0] = 0;
   out_1449049107656641739[1] = 0;
   out_1449049107656641739[2] = 0;
   out_1449049107656641739[3] = 0;
   out_1449049107656641739[4] = 0;
   out_1449049107656641739[5] = 0;
   out_1449049107656641739[6] = 1;
   out_1449049107656641739[7] = 0;
   out_1449049107656641739[8] = 0;
   out_1449049107656641739[9] = 1;
   out_1449049107656641739[10] = 0;
   out_1449049107656641739[11] = 0;
   out_1449049107656641739[12] = 0;
   out_1449049107656641739[13] = 0;
   out_1449049107656641739[14] = 0;
   out_1449049107656641739[15] = 0;
   out_1449049107656641739[16] = 0;
   out_1449049107656641739[17] = 0;
   out_1449049107656641739[18] = 0;
   out_1449049107656641739[19] = 0;
   out_1449049107656641739[20] = 0;
   out_1449049107656641739[21] = 0;
   out_1449049107656641739[22] = 0;
   out_1449049107656641739[23] = 0;
   out_1449049107656641739[24] = 0;
   out_1449049107656641739[25] = 1;
   out_1449049107656641739[26] = 0;
   out_1449049107656641739[27] = 0;
   out_1449049107656641739[28] = 1;
   out_1449049107656641739[29] = 0;
   out_1449049107656641739[30] = 0;
   out_1449049107656641739[31] = 0;
   out_1449049107656641739[32] = 0;
   out_1449049107656641739[33] = 0;
   out_1449049107656641739[34] = 0;
   out_1449049107656641739[35] = 0;
   out_1449049107656641739[36] = 0;
   out_1449049107656641739[37] = 0;
   out_1449049107656641739[38] = 0;
   out_1449049107656641739[39] = 0;
   out_1449049107656641739[40] = 0;
   out_1449049107656641739[41] = 0;
   out_1449049107656641739[42] = 0;
   out_1449049107656641739[43] = 0;
   out_1449049107656641739[44] = 1;
   out_1449049107656641739[45] = 0;
   out_1449049107656641739[46] = 0;
   out_1449049107656641739[47] = 1;
   out_1449049107656641739[48] = 0;
   out_1449049107656641739[49] = 0;
   out_1449049107656641739[50] = 0;
   out_1449049107656641739[51] = 0;
   out_1449049107656641739[52] = 0;
   out_1449049107656641739[53] = 0;
}
void h_10(double *state, double *unused, double *out_2539753229881426083) {
   out_2539753229881426083[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_2539753229881426083[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_2539753229881426083[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_3650480004557799361) {
   out_3650480004557799361[0] = 0;
   out_3650480004557799361[1] = 9.8100000000000005*cos(state[1]);
   out_3650480004557799361[2] = 0;
   out_3650480004557799361[3] = 0;
   out_3650480004557799361[4] = -state[8];
   out_3650480004557799361[5] = state[7];
   out_3650480004557799361[6] = 0;
   out_3650480004557799361[7] = state[5];
   out_3650480004557799361[8] = -state[4];
   out_3650480004557799361[9] = 0;
   out_3650480004557799361[10] = 0;
   out_3650480004557799361[11] = 0;
   out_3650480004557799361[12] = 1;
   out_3650480004557799361[13] = 0;
   out_3650480004557799361[14] = 0;
   out_3650480004557799361[15] = 1;
   out_3650480004557799361[16] = 0;
   out_3650480004557799361[17] = 0;
   out_3650480004557799361[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_3650480004557799361[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_3650480004557799361[20] = 0;
   out_3650480004557799361[21] = state[8];
   out_3650480004557799361[22] = 0;
   out_3650480004557799361[23] = -state[6];
   out_3650480004557799361[24] = -state[5];
   out_3650480004557799361[25] = 0;
   out_3650480004557799361[26] = state[3];
   out_3650480004557799361[27] = 0;
   out_3650480004557799361[28] = 0;
   out_3650480004557799361[29] = 0;
   out_3650480004557799361[30] = 0;
   out_3650480004557799361[31] = 1;
   out_3650480004557799361[32] = 0;
   out_3650480004557799361[33] = 0;
   out_3650480004557799361[34] = 1;
   out_3650480004557799361[35] = 0;
   out_3650480004557799361[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_3650480004557799361[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_3650480004557799361[38] = 0;
   out_3650480004557799361[39] = -state[7];
   out_3650480004557799361[40] = state[6];
   out_3650480004557799361[41] = 0;
   out_3650480004557799361[42] = state[4];
   out_3650480004557799361[43] = -state[3];
   out_3650480004557799361[44] = 0;
   out_3650480004557799361[45] = 0;
   out_3650480004557799361[46] = 0;
   out_3650480004557799361[47] = 0;
   out_3650480004557799361[48] = 0;
   out_3650480004557799361[49] = 0;
   out_3650480004557799361[50] = 1;
   out_3650480004557799361[51] = 0;
   out_3650480004557799361[52] = 0;
   out_3650480004557799361[53] = 1;
}
void h_13(double *state, double *unused, double *out_7119579414598203172) {
   out_7119579414598203172[0] = state[3];
   out_7119579414598203172[1] = state[4];
   out_7119579414598203172[2] = state[5];
}
void H_13(double *state, double *unused, double *out_6161582100660059190) {
   out_6161582100660059190[0] = 0;
   out_6161582100660059190[1] = 0;
   out_6161582100660059190[2] = 0;
   out_6161582100660059190[3] = 1;
   out_6161582100660059190[4] = 0;
   out_6161582100660059190[5] = 0;
   out_6161582100660059190[6] = 0;
   out_6161582100660059190[7] = 0;
   out_6161582100660059190[8] = 0;
   out_6161582100660059190[9] = 0;
   out_6161582100660059190[10] = 0;
   out_6161582100660059190[11] = 0;
   out_6161582100660059190[12] = 0;
   out_6161582100660059190[13] = 0;
   out_6161582100660059190[14] = 0;
   out_6161582100660059190[15] = 0;
   out_6161582100660059190[16] = 0;
   out_6161582100660059190[17] = 0;
   out_6161582100660059190[18] = 0;
   out_6161582100660059190[19] = 0;
   out_6161582100660059190[20] = 0;
   out_6161582100660059190[21] = 0;
   out_6161582100660059190[22] = 1;
   out_6161582100660059190[23] = 0;
   out_6161582100660059190[24] = 0;
   out_6161582100660059190[25] = 0;
   out_6161582100660059190[26] = 0;
   out_6161582100660059190[27] = 0;
   out_6161582100660059190[28] = 0;
   out_6161582100660059190[29] = 0;
   out_6161582100660059190[30] = 0;
   out_6161582100660059190[31] = 0;
   out_6161582100660059190[32] = 0;
   out_6161582100660059190[33] = 0;
   out_6161582100660059190[34] = 0;
   out_6161582100660059190[35] = 0;
   out_6161582100660059190[36] = 0;
   out_6161582100660059190[37] = 0;
   out_6161582100660059190[38] = 0;
   out_6161582100660059190[39] = 0;
   out_6161582100660059190[40] = 0;
   out_6161582100660059190[41] = 1;
   out_6161582100660059190[42] = 0;
   out_6161582100660059190[43] = 0;
   out_6161582100660059190[44] = 0;
   out_6161582100660059190[45] = 0;
   out_6161582100660059190[46] = 0;
   out_6161582100660059190[47] = 0;
   out_6161582100660059190[48] = 0;
   out_6161582100660059190[49] = 0;
   out_6161582100660059190[50] = 0;
   out_6161582100660059190[51] = 0;
   out_6161582100660059190[52] = 0;
   out_6161582100660059190[53] = 0;
}
void h_14(double *state, double *unused, double *out_4414985037874008833) {
   out_4414985037874008833[0] = state[6];
   out_4414985037874008833[1] = state[7];
   out_4414985037874008833[2] = state[8];
}
void H_14(double *state, double *unused, double *out_2514191748682842790) {
   out_2514191748682842790[0] = 0;
   out_2514191748682842790[1] = 0;
   out_2514191748682842790[2] = 0;
   out_2514191748682842790[3] = 0;
   out_2514191748682842790[4] = 0;
   out_2514191748682842790[5] = 0;
   out_2514191748682842790[6] = 1;
   out_2514191748682842790[7] = 0;
   out_2514191748682842790[8] = 0;
   out_2514191748682842790[9] = 0;
   out_2514191748682842790[10] = 0;
   out_2514191748682842790[11] = 0;
   out_2514191748682842790[12] = 0;
   out_2514191748682842790[13] = 0;
   out_2514191748682842790[14] = 0;
   out_2514191748682842790[15] = 0;
   out_2514191748682842790[16] = 0;
   out_2514191748682842790[17] = 0;
   out_2514191748682842790[18] = 0;
   out_2514191748682842790[19] = 0;
   out_2514191748682842790[20] = 0;
   out_2514191748682842790[21] = 0;
   out_2514191748682842790[22] = 0;
   out_2514191748682842790[23] = 0;
   out_2514191748682842790[24] = 0;
   out_2514191748682842790[25] = 1;
   out_2514191748682842790[26] = 0;
   out_2514191748682842790[27] = 0;
   out_2514191748682842790[28] = 0;
   out_2514191748682842790[29] = 0;
   out_2514191748682842790[30] = 0;
   out_2514191748682842790[31] = 0;
   out_2514191748682842790[32] = 0;
   out_2514191748682842790[33] = 0;
   out_2514191748682842790[34] = 0;
   out_2514191748682842790[35] = 0;
   out_2514191748682842790[36] = 0;
   out_2514191748682842790[37] = 0;
   out_2514191748682842790[38] = 0;
   out_2514191748682842790[39] = 0;
   out_2514191748682842790[40] = 0;
   out_2514191748682842790[41] = 0;
   out_2514191748682842790[42] = 0;
   out_2514191748682842790[43] = 0;
   out_2514191748682842790[44] = 1;
   out_2514191748682842790[45] = 0;
   out_2514191748682842790[46] = 0;
   out_2514191748682842790[47] = 0;
   out_2514191748682842790[48] = 0;
   out_2514191748682842790[49] = 0;
   out_2514191748682842790[50] = 0;
   out_2514191748682842790[51] = 0;
   out_2514191748682842790[52] = 0;
   out_2514191748682842790[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_6501064202225882545) {
  err_fun(nom_x, delta_x, out_6501064202225882545);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7743349045956638728) {
  inv_err_fun(nom_x, true_x, out_7743349045956638728);
}
void pose_H_mod_fun(double *state, double *out_8797390082079685110) {
  H_mod_fun(state, out_8797390082079685110);
}
void pose_f_fun(double *state, double dt, double *out_4979351126940454305) {
  f_fun(state,  dt, out_4979351126940454305);
}
void pose_F_fun(double *state, double dt, double *out_1957193671753326845) {
  F_fun(state,  dt, out_1957193671753326845);
}
void pose_h_4(double *state, double *unused, double *out_1420479415166914340) {
  h_4(state, unused, out_1420479415166914340);
}
void pose_H_4(double *state, double *unused, double *out_1449049107656641739) {
  H_4(state, unused, out_1449049107656641739);
}
void pose_h_10(double *state, double *unused, double *out_2539753229881426083) {
  h_10(state, unused, out_2539753229881426083);
}
void pose_H_10(double *state, double *unused, double *out_3650480004557799361) {
  H_10(state, unused, out_3650480004557799361);
}
void pose_h_13(double *state, double *unused, double *out_7119579414598203172) {
  h_13(state, unused, out_7119579414598203172);
}
void pose_H_13(double *state, double *unused, double *out_6161582100660059190) {
  H_13(state, unused, out_6161582100660059190);
}
void pose_h_14(double *state, double *unused, double *out_4414985037874008833) {
  h_14(state, unused, out_4414985037874008833);
}
void pose_H_14(double *state, double *unused, double *out_2514191748682842790) {
  H_14(state, unused, out_2514191748682842790);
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
