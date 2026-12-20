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
void err_fun(double *nom_x, double *delta_x, double *out_8671762424529403446) {
   out_8671762424529403446[0] = delta_x[0] + nom_x[0];
   out_8671762424529403446[1] = delta_x[1] + nom_x[1];
   out_8671762424529403446[2] = delta_x[2] + nom_x[2];
   out_8671762424529403446[3] = delta_x[3] + nom_x[3];
   out_8671762424529403446[4] = delta_x[4] + nom_x[4];
   out_8671762424529403446[5] = delta_x[5] + nom_x[5];
   out_8671762424529403446[6] = delta_x[6] + nom_x[6];
   out_8671762424529403446[7] = delta_x[7] + nom_x[7];
   out_8671762424529403446[8] = delta_x[8] + nom_x[8];
   out_8671762424529403446[9] = delta_x[9] + nom_x[9];
   out_8671762424529403446[10] = delta_x[10] + nom_x[10];
   out_8671762424529403446[11] = delta_x[11] + nom_x[11];
   out_8671762424529403446[12] = delta_x[12] + nom_x[12];
   out_8671762424529403446[13] = delta_x[13] + nom_x[13];
   out_8671762424529403446[14] = delta_x[14] + nom_x[14];
   out_8671762424529403446[15] = delta_x[15] + nom_x[15];
   out_8671762424529403446[16] = delta_x[16] + nom_x[16];
   out_8671762424529403446[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_1397291771381643074) {
   out_1397291771381643074[0] = -nom_x[0] + true_x[0];
   out_1397291771381643074[1] = -nom_x[1] + true_x[1];
   out_1397291771381643074[2] = -nom_x[2] + true_x[2];
   out_1397291771381643074[3] = -nom_x[3] + true_x[3];
   out_1397291771381643074[4] = -nom_x[4] + true_x[4];
   out_1397291771381643074[5] = -nom_x[5] + true_x[5];
   out_1397291771381643074[6] = -nom_x[6] + true_x[6];
   out_1397291771381643074[7] = -nom_x[7] + true_x[7];
   out_1397291771381643074[8] = -nom_x[8] + true_x[8];
   out_1397291771381643074[9] = -nom_x[9] + true_x[9];
   out_1397291771381643074[10] = -nom_x[10] + true_x[10];
   out_1397291771381643074[11] = -nom_x[11] + true_x[11];
   out_1397291771381643074[12] = -nom_x[12] + true_x[12];
   out_1397291771381643074[13] = -nom_x[13] + true_x[13];
   out_1397291771381643074[14] = -nom_x[14] + true_x[14];
   out_1397291771381643074[15] = -nom_x[15] + true_x[15];
   out_1397291771381643074[16] = -nom_x[16] + true_x[16];
   out_1397291771381643074[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_4697449342306381098) {
   out_4697449342306381098[0] = 1.0;
   out_4697449342306381098[1] = 0.0;
   out_4697449342306381098[2] = 0.0;
   out_4697449342306381098[3] = 0.0;
   out_4697449342306381098[4] = 0.0;
   out_4697449342306381098[5] = 0.0;
   out_4697449342306381098[6] = 0.0;
   out_4697449342306381098[7] = 0.0;
   out_4697449342306381098[8] = 0.0;
   out_4697449342306381098[9] = 0.0;
   out_4697449342306381098[10] = 0.0;
   out_4697449342306381098[11] = 0.0;
   out_4697449342306381098[12] = 0.0;
   out_4697449342306381098[13] = 0.0;
   out_4697449342306381098[14] = 0.0;
   out_4697449342306381098[15] = 0.0;
   out_4697449342306381098[16] = 0.0;
   out_4697449342306381098[17] = 0.0;
   out_4697449342306381098[18] = 0.0;
   out_4697449342306381098[19] = 1.0;
   out_4697449342306381098[20] = 0.0;
   out_4697449342306381098[21] = 0.0;
   out_4697449342306381098[22] = 0.0;
   out_4697449342306381098[23] = 0.0;
   out_4697449342306381098[24] = 0.0;
   out_4697449342306381098[25] = 0.0;
   out_4697449342306381098[26] = 0.0;
   out_4697449342306381098[27] = 0.0;
   out_4697449342306381098[28] = 0.0;
   out_4697449342306381098[29] = 0.0;
   out_4697449342306381098[30] = 0.0;
   out_4697449342306381098[31] = 0.0;
   out_4697449342306381098[32] = 0.0;
   out_4697449342306381098[33] = 0.0;
   out_4697449342306381098[34] = 0.0;
   out_4697449342306381098[35] = 0.0;
   out_4697449342306381098[36] = 0.0;
   out_4697449342306381098[37] = 0.0;
   out_4697449342306381098[38] = 1.0;
   out_4697449342306381098[39] = 0.0;
   out_4697449342306381098[40] = 0.0;
   out_4697449342306381098[41] = 0.0;
   out_4697449342306381098[42] = 0.0;
   out_4697449342306381098[43] = 0.0;
   out_4697449342306381098[44] = 0.0;
   out_4697449342306381098[45] = 0.0;
   out_4697449342306381098[46] = 0.0;
   out_4697449342306381098[47] = 0.0;
   out_4697449342306381098[48] = 0.0;
   out_4697449342306381098[49] = 0.0;
   out_4697449342306381098[50] = 0.0;
   out_4697449342306381098[51] = 0.0;
   out_4697449342306381098[52] = 0.0;
   out_4697449342306381098[53] = 0.0;
   out_4697449342306381098[54] = 0.0;
   out_4697449342306381098[55] = 0.0;
   out_4697449342306381098[56] = 0.0;
   out_4697449342306381098[57] = 1.0;
   out_4697449342306381098[58] = 0.0;
   out_4697449342306381098[59] = 0.0;
   out_4697449342306381098[60] = 0.0;
   out_4697449342306381098[61] = 0.0;
   out_4697449342306381098[62] = 0.0;
   out_4697449342306381098[63] = 0.0;
   out_4697449342306381098[64] = 0.0;
   out_4697449342306381098[65] = 0.0;
   out_4697449342306381098[66] = 0.0;
   out_4697449342306381098[67] = 0.0;
   out_4697449342306381098[68] = 0.0;
   out_4697449342306381098[69] = 0.0;
   out_4697449342306381098[70] = 0.0;
   out_4697449342306381098[71] = 0.0;
   out_4697449342306381098[72] = 0.0;
   out_4697449342306381098[73] = 0.0;
   out_4697449342306381098[74] = 0.0;
   out_4697449342306381098[75] = 0.0;
   out_4697449342306381098[76] = 1.0;
   out_4697449342306381098[77] = 0.0;
   out_4697449342306381098[78] = 0.0;
   out_4697449342306381098[79] = 0.0;
   out_4697449342306381098[80] = 0.0;
   out_4697449342306381098[81] = 0.0;
   out_4697449342306381098[82] = 0.0;
   out_4697449342306381098[83] = 0.0;
   out_4697449342306381098[84] = 0.0;
   out_4697449342306381098[85] = 0.0;
   out_4697449342306381098[86] = 0.0;
   out_4697449342306381098[87] = 0.0;
   out_4697449342306381098[88] = 0.0;
   out_4697449342306381098[89] = 0.0;
   out_4697449342306381098[90] = 0.0;
   out_4697449342306381098[91] = 0.0;
   out_4697449342306381098[92] = 0.0;
   out_4697449342306381098[93] = 0.0;
   out_4697449342306381098[94] = 0.0;
   out_4697449342306381098[95] = 1.0;
   out_4697449342306381098[96] = 0.0;
   out_4697449342306381098[97] = 0.0;
   out_4697449342306381098[98] = 0.0;
   out_4697449342306381098[99] = 0.0;
   out_4697449342306381098[100] = 0.0;
   out_4697449342306381098[101] = 0.0;
   out_4697449342306381098[102] = 0.0;
   out_4697449342306381098[103] = 0.0;
   out_4697449342306381098[104] = 0.0;
   out_4697449342306381098[105] = 0.0;
   out_4697449342306381098[106] = 0.0;
   out_4697449342306381098[107] = 0.0;
   out_4697449342306381098[108] = 0.0;
   out_4697449342306381098[109] = 0.0;
   out_4697449342306381098[110] = 0.0;
   out_4697449342306381098[111] = 0.0;
   out_4697449342306381098[112] = 0.0;
   out_4697449342306381098[113] = 0.0;
   out_4697449342306381098[114] = 1.0;
   out_4697449342306381098[115] = 0.0;
   out_4697449342306381098[116] = 0.0;
   out_4697449342306381098[117] = 0.0;
   out_4697449342306381098[118] = 0.0;
   out_4697449342306381098[119] = 0.0;
   out_4697449342306381098[120] = 0.0;
   out_4697449342306381098[121] = 0.0;
   out_4697449342306381098[122] = 0.0;
   out_4697449342306381098[123] = 0.0;
   out_4697449342306381098[124] = 0.0;
   out_4697449342306381098[125] = 0.0;
   out_4697449342306381098[126] = 0.0;
   out_4697449342306381098[127] = 0.0;
   out_4697449342306381098[128] = 0.0;
   out_4697449342306381098[129] = 0.0;
   out_4697449342306381098[130] = 0.0;
   out_4697449342306381098[131] = 0.0;
   out_4697449342306381098[132] = 0.0;
   out_4697449342306381098[133] = 1.0;
   out_4697449342306381098[134] = 0.0;
   out_4697449342306381098[135] = 0.0;
   out_4697449342306381098[136] = 0.0;
   out_4697449342306381098[137] = 0.0;
   out_4697449342306381098[138] = 0.0;
   out_4697449342306381098[139] = 0.0;
   out_4697449342306381098[140] = 0.0;
   out_4697449342306381098[141] = 0.0;
   out_4697449342306381098[142] = 0.0;
   out_4697449342306381098[143] = 0.0;
   out_4697449342306381098[144] = 0.0;
   out_4697449342306381098[145] = 0.0;
   out_4697449342306381098[146] = 0.0;
   out_4697449342306381098[147] = 0.0;
   out_4697449342306381098[148] = 0.0;
   out_4697449342306381098[149] = 0.0;
   out_4697449342306381098[150] = 0.0;
   out_4697449342306381098[151] = 0.0;
   out_4697449342306381098[152] = 1.0;
   out_4697449342306381098[153] = 0.0;
   out_4697449342306381098[154] = 0.0;
   out_4697449342306381098[155] = 0.0;
   out_4697449342306381098[156] = 0.0;
   out_4697449342306381098[157] = 0.0;
   out_4697449342306381098[158] = 0.0;
   out_4697449342306381098[159] = 0.0;
   out_4697449342306381098[160] = 0.0;
   out_4697449342306381098[161] = 0.0;
   out_4697449342306381098[162] = 0.0;
   out_4697449342306381098[163] = 0.0;
   out_4697449342306381098[164] = 0.0;
   out_4697449342306381098[165] = 0.0;
   out_4697449342306381098[166] = 0.0;
   out_4697449342306381098[167] = 0.0;
   out_4697449342306381098[168] = 0.0;
   out_4697449342306381098[169] = 0.0;
   out_4697449342306381098[170] = 0.0;
   out_4697449342306381098[171] = 1.0;
   out_4697449342306381098[172] = 0.0;
   out_4697449342306381098[173] = 0.0;
   out_4697449342306381098[174] = 0.0;
   out_4697449342306381098[175] = 0.0;
   out_4697449342306381098[176] = 0.0;
   out_4697449342306381098[177] = 0.0;
   out_4697449342306381098[178] = 0.0;
   out_4697449342306381098[179] = 0.0;
   out_4697449342306381098[180] = 0.0;
   out_4697449342306381098[181] = 0.0;
   out_4697449342306381098[182] = 0.0;
   out_4697449342306381098[183] = 0.0;
   out_4697449342306381098[184] = 0.0;
   out_4697449342306381098[185] = 0.0;
   out_4697449342306381098[186] = 0.0;
   out_4697449342306381098[187] = 0.0;
   out_4697449342306381098[188] = 0.0;
   out_4697449342306381098[189] = 0.0;
   out_4697449342306381098[190] = 1.0;
   out_4697449342306381098[191] = 0.0;
   out_4697449342306381098[192] = 0.0;
   out_4697449342306381098[193] = 0.0;
   out_4697449342306381098[194] = 0.0;
   out_4697449342306381098[195] = 0.0;
   out_4697449342306381098[196] = 0.0;
   out_4697449342306381098[197] = 0.0;
   out_4697449342306381098[198] = 0.0;
   out_4697449342306381098[199] = 0.0;
   out_4697449342306381098[200] = 0.0;
   out_4697449342306381098[201] = 0.0;
   out_4697449342306381098[202] = 0.0;
   out_4697449342306381098[203] = 0.0;
   out_4697449342306381098[204] = 0.0;
   out_4697449342306381098[205] = 0.0;
   out_4697449342306381098[206] = 0.0;
   out_4697449342306381098[207] = 0.0;
   out_4697449342306381098[208] = 0.0;
   out_4697449342306381098[209] = 1.0;
   out_4697449342306381098[210] = 0.0;
   out_4697449342306381098[211] = 0.0;
   out_4697449342306381098[212] = 0.0;
   out_4697449342306381098[213] = 0.0;
   out_4697449342306381098[214] = 0.0;
   out_4697449342306381098[215] = 0.0;
   out_4697449342306381098[216] = 0.0;
   out_4697449342306381098[217] = 0.0;
   out_4697449342306381098[218] = 0.0;
   out_4697449342306381098[219] = 0.0;
   out_4697449342306381098[220] = 0.0;
   out_4697449342306381098[221] = 0.0;
   out_4697449342306381098[222] = 0.0;
   out_4697449342306381098[223] = 0.0;
   out_4697449342306381098[224] = 0.0;
   out_4697449342306381098[225] = 0.0;
   out_4697449342306381098[226] = 0.0;
   out_4697449342306381098[227] = 0.0;
   out_4697449342306381098[228] = 1.0;
   out_4697449342306381098[229] = 0.0;
   out_4697449342306381098[230] = 0.0;
   out_4697449342306381098[231] = 0.0;
   out_4697449342306381098[232] = 0.0;
   out_4697449342306381098[233] = 0.0;
   out_4697449342306381098[234] = 0.0;
   out_4697449342306381098[235] = 0.0;
   out_4697449342306381098[236] = 0.0;
   out_4697449342306381098[237] = 0.0;
   out_4697449342306381098[238] = 0.0;
   out_4697449342306381098[239] = 0.0;
   out_4697449342306381098[240] = 0.0;
   out_4697449342306381098[241] = 0.0;
   out_4697449342306381098[242] = 0.0;
   out_4697449342306381098[243] = 0.0;
   out_4697449342306381098[244] = 0.0;
   out_4697449342306381098[245] = 0.0;
   out_4697449342306381098[246] = 0.0;
   out_4697449342306381098[247] = 1.0;
   out_4697449342306381098[248] = 0.0;
   out_4697449342306381098[249] = 0.0;
   out_4697449342306381098[250] = 0.0;
   out_4697449342306381098[251] = 0.0;
   out_4697449342306381098[252] = 0.0;
   out_4697449342306381098[253] = 0.0;
   out_4697449342306381098[254] = 0.0;
   out_4697449342306381098[255] = 0.0;
   out_4697449342306381098[256] = 0.0;
   out_4697449342306381098[257] = 0.0;
   out_4697449342306381098[258] = 0.0;
   out_4697449342306381098[259] = 0.0;
   out_4697449342306381098[260] = 0.0;
   out_4697449342306381098[261] = 0.0;
   out_4697449342306381098[262] = 0.0;
   out_4697449342306381098[263] = 0.0;
   out_4697449342306381098[264] = 0.0;
   out_4697449342306381098[265] = 0.0;
   out_4697449342306381098[266] = 1.0;
   out_4697449342306381098[267] = 0.0;
   out_4697449342306381098[268] = 0.0;
   out_4697449342306381098[269] = 0.0;
   out_4697449342306381098[270] = 0.0;
   out_4697449342306381098[271] = 0.0;
   out_4697449342306381098[272] = 0.0;
   out_4697449342306381098[273] = 0.0;
   out_4697449342306381098[274] = 0.0;
   out_4697449342306381098[275] = 0.0;
   out_4697449342306381098[276] = 0.0;
   out_4697449342306381098[277] = 0.0;
   out_4697449342306381098[278] = 0.0;
   out_4697449342306381098[279] = 0.0;
   out_4697449342306381098[280] = 0.0;
   out_4697449342306381098[281] = 0.0;
   out_4697449342306381098[282] = 0.0;
   out_4697449342306381098[283] = 0.0;
   out_4697449342306381098[284] = 0.0;
   out_4697449342306381098[285] = 1.0;
   out_4697449342306381098[286] = 0.0;
   out_4697449342306381098[287] = 0.0;
   out_4697449342306381098[288] = 0.0;
   out_4697449342306381098[289] = 0.0;
   out_4697449342306381098[290] = 0.0;
   out_4697449342306381098[291] = 0.0;
   out_4697449342306381098[292] = 0.0;
   out_4697449342306381098[293] = 0.0;
   out_4697449342306381098[294] = 0.0;
   out_4697449342306381098[295] = 0.0;
   out_4697449342306381098[296] = 0.0;
   out_4697449342306381098[297] = 0.0;
   out_4697449342306381098[298] = 0.0;
   out_4697449342306381098[299] = 0.0;
   out_4697449342306381098[300] = 0.0;
   out_4697449342306381098[301] = 0.0;
   out_4697449342306381098[302] = 0.0;
   out_4697449342306381098[303] = 0.0;
   out_4697449342306381098[304] = 1.0;
   out_4697449342306381098[305] = 0.0;
   out_4697449342306381098[306] = 0.0;
   out_4697449342306381098[307] = 0.0;
   out_4697449342306381098[308] = 0.0;
   out_4697449342306381098[309] = 0.0;
   out_4697449342306381098[310] = 0.0;
   out_4697449342306381098[311] = 0.0;
   out_4697449342306381098[312] = 0.0;
   out_4697449342306381098[313] = 0.0;
   out_4697449342306381098[314] = 0.0;
   out_4697449342306381098[315] = 0.0;
   out_4697449342306381098[316] = 0.0;
   out_4697449342306381098[317] = 0.0;
   out_4697449342306381098[318] = 0.0;
   out_4697449342306381098[319] = 0.0;
   out_4697449342306381098[320] = 0.0;
   out_4697449342306381098[321] = 0.0;
   out_4697449342306381098[322] = 0.0;
   out_4697449342306381098[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_5164270133459863248) {
   out_5164270133459863248[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_5164270133459863248[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_5164270133459863248[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_5164270133459863248[3] = dt*state[12] + state[3];
   out_5164270133459863248[4] = dt*state[13] + state[4];
   out_5164270133459863248[5] = dt*state[14] + state[5];
   out_5164270133459863248[6] = state[6];
   out_5164270133459863248[7] = state[7];
   out_5164270133459863248[8] = state[8];
   out_5164270133459863248[9] = state[9];
   out_5164270133459863248[10] = state[10];
   out_5164270133459863248[11] = state[11];
   out_5164270133459863248[12] = state[12];
   out_5164270133459863248[13] = state[13];
   out_5164270133459863248[14] = state[14];
   out_5164270133459863248[15] = state[15];
   out_5164270133459863248[16] = state[16];
   out_5164270133459863248[17] = state[17];
}
void F_fun(double *state, double dt, double *out_7873013763646901939) {
   out_7873013763646901939[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7873013763646901939[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7873013763646901939[2] = 0;
   out_7873013763646901939[3] = 0;
   out_7873013763646901939[4] = 0;
   out_7873013763646901939[5] = 0;
   out_7873013763646901939[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7873013763646901939[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7873013763646901939[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7873013763646901939[9] = 0;
   out_7873013763646901939[10] = 0;
   out_7873013763646901939[11] = 0;
   out_7873013763646901939[12] = 0;
   out_7873013763646901939[13] = 0;
   out_7873013763646901939[14] = 0;
   out_7873013763646901939[15] = 0;
   out_7873013763646901939[16] = 0;
   out_7873013763646901939[17] = 0;
   out_7873013763646901939[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7873013763646901939[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7873013763646901939[20] = 0;
   out_7873013763646901939[21] = 0;
   out_7873013763646901939[22] = 0;
   out_7873013763646901939[23] = 0;
   out_7873013763646901939[24] = 0;
   out_7873013763646901939[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7873013763646901939[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7873013763646901939[27] = 0;
   out_7873013763646901939[28] = 0;
   out_7873013763646901939[29] = 0;
   out_7873013763646901939[30] = 0;
   out_7873013763646901939[31] = 0;
   out_7873013763646901939[32] = 0;
   out_7873013763646901939[33] = 0;
   out_7873013763646901939[34] = 0;
   out_7873013763646901939[35] = 0;
   out_7873013763646901939[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7873013763646901939[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7873013763646901939[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7873013763646901939[39] = 0;
   out_7873013763646901939[40] = 0;
   out_7873013763646901939[41] = 0;
   out_7873013763646901939[42] = 0;
   out_7873013763646901939[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7873013763646901939[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7873013763646901939[45] = 0;
   out_7873013763646901939[46] = 0;
   out_7873013763646901939[47] = 0;
   out_7873013763646901939[48] = 0;
   out_7873013763646901939[49] = 0;
   out_7873013763646901939[50] = 0;
   out_7873013763646901939[51] = 0;
   out_7873013763646901939[52] = 0;
   out_7873013763646901939[53] = 0;
   out_7873013763646901939[54] = 0;
   out_7873013763646901939[55] = 0;
   out_7873013763646901939[56] = 0;
   out_7873013763646901939[57] = 1;
   out_7873013763646901939[58] = 0;
   out_7873013763646901939[59] = 0;
   out_7873013763646901939[60] = 0;
   out_7873013763646901939[61] = 0;
   out_7873013763646901939[62] = 0;
   out_7873013763646901939[63] = 0;
   out_7873013763646901939[64] = 0;
   out_7873013763646901939[65] = 0;
   out_7873013763646901939[66] = dt;
   out_7873013763646901939[67] = 0;
   out_7873013763646901939[68] = 0;
   out_7873013763646901939[69] = 0;
   out_7873013763646901939[70] = 0;
   out_7873013763646901939[71] = 0;
   out_7873013763646901939[72] = 0;
   out_7873013763646901939[73] = 0;
   out_7873013763646901939[74] = 0;
   out_7873013763646901939[75] = 0;
   out_7873013763646901939[76] = 1;
   out_7873013763646901939[77] = 0;
   out_7873013763646901939[78] = 0;
   out_7873013763646901939[79] = 0;
   out_7873013763646901939[80] = 0;
   out_7873013763646901939[81] = 0;
   out_7873013763646901939[82] = 0;
   out_7873013763646901939[83] = 0;
   out_7873013763646901939[84] = 0;
   out_7873013763646901939[85] = dt;
   out_7873013763646901939[86] = 0;
   out_7873013763646901939[87] = 0;
   out_7873013763646901939[88] = 0;
   out_7873013763646901939[89] = 0;
   out_7873013763646901939[90] = 0;
   out_7873013763646901939[91] = 0;
   out_7873013763646901939[92] = 0;
   out_7873013763646901939[93] = 0;
   out_7873013763646901939[94] = 0;
   out_7873013763646901939[95] = 1;
   out_7873013763646901939[96] = 0;
   out_7873013763646901939[97] = 0;
   out_7873013763646901939[98] = 0;
   out_7873013763646901939[99] = 0;
   out_7873013763646901939[100] = 0;
   out_7873013763646901939[101] = 0;
   out_7873013763646901939[102] = 0;
   out_7873013763646901939[103] = 0;
   out_7873013763646901939[104] = dt;
   out_7873013763646901939[105] = 0;
   out_7873013763646901939[106] = 0;
   out_7873013763646901939[107] = 0;
   out_7873013763646901939[108] = 0;
   out_7873013763646901939[109] = 0;
   out_7873013763646901939[110] = 0;
   out_7873013763646901939[111] = 0;
   out_7873013763646901939[112] = 0;
   out_7873013763646901939[113] = 0;
   out_7873013763646901939[114] = 1;
   out_7873013763646901939[115] = 0;
   out_7873013763646901939[116] = 0;
   out_7873013763646901939[117] = 0;
   out_7873013763646901939[118] = 0;
   out_7873013763646901939[119] = 0;
   out_7873013763646901939[120] = 0;
   out_7873013763646901939[121] = 0;
   out_7873013763646901939[122] = 0;
   out_7873013763646901939[123] = 0;
   out_7873013763646901939[124] = 0;
   out_7873013763646901939[125] = 0;
   out_7873013763646901939[126] = 0;
   out_7873013763646901939[127] = 0;
   out_7873013763646901939[128] = 0;
   out_7873013763646901939[129] = 0;
   out_7873013763646901939[130] = 0;
   out_7873013763646901939[131] = 0;
   out_7873013763646901939[132] = 0;
   out_7873013763646901939[133] = 1;
   out_7873013763646901939[134] = 0;
   out_7873013763646901939[135] = 0;
   out_7873013763646901939[136] = 0;
   out_7873013763646901939[137] = 0;
   out_7873013763646901939[138] = 0;
   out_7873013763646901939[139] = 0;
   out_7873013763646901939[140] = 0;
   out_7873013763646901939[141] = 0;
   out_7873013763646901939[142] = 0;
   out_7873013763646901939[143] = 0;
   out_7873013763646901939[144] = 0;
   out_7873013763646901939[145] = 0;
   out_7873013763646901939[146] = 0;
   out_7873013763646901939[147] = 0;
   out_7873013763646901939[148] = 0;
   out_7873013763646901939[149] = 0;
   out_7873013763646901939[150] = 0;
   out_7873013763646901939[151] = 0;
   out_7873013763646901939[152] = 1;
   out_7873013763646901939[153] = 0;
   out_7873013763646901939[154] = 0;
   out_7873013763646901939[155] = 0;
   out_7873013763646901939[156] = 0;
   out_7873013763646901939[157] = 0;
   out_7873013763646901939[158] = 0;
   out_7873013763646901939[159] = 0;
   out_7873013763646901939[160] = 0;
   out_7873013763646901939[161] = 0;
   out_7873013763646901939[162] = 0;
   out_7873013763646901939[163] = 0;
   out_7873013763646901939[164] = 0;
   out_7873013763646901939[165] = 0;
   out_7873013763646901939[166] = 0;
   out_7873013763646901939[167] = 0;
   out_7873013763646901939[168] = 0;
   out_7873013763646901939[169] = 0;
   out_7873013763646901939[170] = 0;
   out_7873013763646901939[171] = 1;
   out_7873013763646901939[172] = 0;
   out_7873013763646901939[173] = 0;
   out_7873013763646901939[174] = 0;
   out_7873013763646901939[175] = 0;
   out_7873013763646901939[176] = 0;
   out_7873013763646901939[177] = 0;
   out_7873013763646901939[178] = 0;
   out_7873013763646901939[179] = 0;
   out_7873013763646901939[180] = 0;
   out_7873013763646901939[181] = 0;
   out_7873013763646901939[182] = 0;
   out_7873013763646901939[183] = 0;
   out_7873013763646901939[184] = 0;
   out_7873013763646901939[185] = 0;
   out_7873013763646901939[186] = 0;
   out_7873013763646901939[187] = 0;
   out_7873013763646901939[188] = 0;
   out_7873013763646901939[189] = 0;
   out_7873013763646901939[190] = 1;
   out_7873013763646901939[191] = 0;
   out_7873013763646901939[192] = 0;
   out_7873013763646901939[193] = 0;
   out_7873013763646901939[194] = 0;
   out_7873013763646901939[195] = 0;
   out_7873013763646901939[196] = 0;
   out_7873013763646901939[197] = 0;
   out_7873013763646901939[198] = 0;
   out_7873013763646901939[199] = 0;
   out_7873013763646901939[200] = 0;
   out_7873013763646901939[201] = 0;
   out_7873013763646901939[202] = 0;
   out_7873013763646901939[203] = 0;
   out_7873013763646901939[204] = 0;
   out_7873013763646901939[205] = 0;
   out_7873013763646901939[206] = 0;
   out_7873013763646901939[207] = 0;
   out_7873013763646901939[208] = 0;
   out_7873013763646901939[209] = 1;
   out_7873013763646901939[210] = 0;
   out_7873013763646901939[211] = 0;
   out_7873013763646901939[212] = 0;
   out_7873013763646901939[213] = 0;
   out_7873013763646901939[214] = 0;
   out_7873013763646901939[215] = 0;
   out_7873013763646901939[216] = 0;
   out_7873013763646901939[217] = 0;
   out_7873013763646901939[218] = 0;
   out_7873013763646901939[219] = 0;
   out_7873013763646901939[220] = 0;
   out_7873013763646901939[221] = 0;
   out_7873013763646901939[222] = 0;
   out_7873013763646901939[223] = 0;
   out_7873013763646901939[224] = 0;
   out_7873013763646901939[225] = 0;
   out_7873013763646901939[226] = 0;
   out_7873013763646901939[227] = 0;
   out_7873013763646901939[228] = 1;
   out_7873013763646901939[229] = 0;
   out_7873013763646901939[230] = 0;
   out_7873013763646901939[231] = 0;
   out_7873013763646901939[232] = 0;
   out_7873013763646901939[233] = 0;
   out_7873013763646901939[234] = 0;
   out_7873013763646901939[235] = 0;
   out_7873013763646901939[236] = 0;
   out_7873013763646901939[237] = 0;
   out_7873013763646901939[238] = 0;
   out_7873013763646901939[239] = 0;
   out_7873013763646901939[240] = 0;
   out_7873013763646901939[241] = 0;
   out_7873013763646901939[242] = 0;
   out_7873013763646901939[243] = 0;
   out_7873013763646901939[244] = 0;
   out_7873013763646901939[245] = 0;
   out_7873013763646901939[246] = 0;
   out_7873013763646901939[247] = 1;
   out_7873013763646901939[248] = 0;
   out_7873013763646901939[249] = 0;
   out_7873013763646901939[250] = 0;
   out_7873013763646901939[251] = 0;
   out_7873013763646901939[252] = 0;
   out_7873013763646901939[253] = 0;
   out_7873013763646901939[254] = 0;
   out_7873013763646901939[255] = 0;
   out_7873013763646901939[256] = 0;
   out_7873013763646901939[257] = 0;
   out_7873013763646901939[258] = 0;
   out_7873013763646901939[259] = 0;
   out_7873013763646901939[260] = 0;
   out_7873013763646901939[261] = 0;
   out_7873013763646901939[262] = 0;
   out_7873013763646901939[263] = 0;
   out_7873013763646901939[264] = 0;
   out_7873013763646901939[265] = 0;
   out_7873013763646901939[266] = 1;
   out_7873013763646901939[267] = 0;
   out_7873013763646901939[268] = 0;
   out_7873013763646901939[269] = 0;
   out_7873013763646901939[270] = 0;
   out_7873013763646901939[271] = 0;
   out_7873013763646901939[272] = 0;
   out_7873013763646901939[273] = 0;
   out_7873013763646901939[274] = 0;
   out_7873013763646901939[275] = 0;
   out_7873013763646901939[276] = 0;
   out_7873013763646901939[277] = 0;
   out_7873013763646901939[278] = 0;
   out_7873013763646901939[279] = 0;
   out_7873013763646901939[280] = 0;
   out_7873013763646901939[281] = 0;
   out_7873013763646901939[282] = 0;
   out_7873013763646901939[283] = 0;
   out_7873013763646901939[284] = 0;
   out_7873013763646901939[285] = 1;
   out_7873013763646901939[286] = 0;
   out_7873013763646901939[287] = 0;
   out_7873013763646901939[288] = 0;
   out_7873013763646901939[289] = 0;
   out_7873013763646901939[290] = 0;
   out_7873013763646901939[291] = 0;
   out_7873013763646901939[292] = 0;
   out_7873013763646901939[293] = 0;
   out_7873013763646901939[294] = 0;
   out_7873013763646901939[295] = 0;
   out_7873013763646901939[296] = 0;
   out_7873013763646901939[297] = 0;
   out_7873013763646901939[298] = 0;
   out_7873013763646901939[299] = 0;
   out_7873013763646901939[300] = 0;
   out_7873013763646901939[301] = 0;
   out_7873013763646901939[302] = 0;
   out_7873013763646901939[303] = 0;
   out_7873013763646901939[304] = 1;
   out_7873013763646901939[305] = 0;
   out_7873013763646901939[306] = 0;
   out_7873013763646901939[307] = 0;
   out_7873013763646901939[308] = 0;
   out_7873013763646901939[309] = 0;
   out_7873013763646901939[310] = 0;
   out_7873013763646901939[311] = 0;
   out_7873013763646901939[312] = 0;
   out_7873013763646901939[313] = 0;
   out_7873013763646901939[314] = 0;
   out_7873013763646901939[315] = 0;
   out_7873013763646901939[316] = 0;
   out_7873013763646901939[317] = 0;
   out_7873013763646901939[318] = 0;
   out_7873013763646901939[319] = 0;
   out_7873013763646901939[320] = 0;
   out_7873013763646901939[321] = 0;
   out_7873013763646901939[322] = 0;
   out_7873013763646901939[323] = 1;
}
void h_4(double *state, double *unused, double *out_134519841797385298) {
   out_134519841797385298[0] = state[6] + state[9];
   out_134519841797385298[1] = state[7] + state[10];
   out_134519841797385298[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_9134667694473854154) {
   out_9134667694473854154[0] = 0;
   out_9134667694473854154[1] = 0;
   out_9134667694473854154[2] = 0;
   out_9134667694473854154[3] = 0;
   out_9134667694473854154[4] = 0;
   out_9134667694473854154[5] = 0;
   out_9134667694473854154[6] = 1;
   out_9134667694473854154[7] = 0;
   out_9134667694473854154[8] = 0;
   out_9134667694473854154[9] = 1;
   out_9134667694473854154[10] = 0;
   out_9134667694473854154[11] = 0;
   out_9134667694473854154[12] = 0;
   out_9134667694473854154[13] = 0;
   out_9134667694473854154[14] = 0;
   out_9134667694473854154[15] = 0;
   out_9134667694473854154[16] = 0;
   out_9134667694473854154[17] = 0;
   out_9134667694473854154[18] = 0;
   out_9134667694473854154[19] = 0;
   out_9134667694473854154[20] = 0;
   out_9134667694473854154[21] = 0;
   out_9134667694473854154[22] = 0;
   out_9134667694473854154[23] = 0;
   out_9134667694473854154[24] = 0;
   out_9134667694473854154[25] = 1;
   out_9134667694473854154[26] = 0;
   out_9134667694473854154[27] = 0;
   out_9134667694473854154[28] = 1;
   out_9134667694473854154[29] = 0;
   out_9134667694473854154[30] = 0;
   out_9134667694473854154[31] = 0;
   out_9134667694473854154[32] = 0;
   out_9134667694473854154[33] = 0;
   out_9134667694473854154[34] = 0;
   out_9134667694473854154[35] = 0;
   out_9134667694473854154[36] = 0;
   out_9134667694473854154[37] = 0;
   out_9134667694473854154[38] = 0;
   out_9134667694473854154[39] = 0;
   out_9134667694473854154[40] = 0;
   out_9134667694473854154[41] = 0;
   out_9134667694473854154[42] = 0;
   out_9134667694473854154[43] = 0;
   out_9134667694473854154[44] = 1;
   out_9134667694473854154[45] = 0;
   out_9134667694473854154[46] = 0;
   out_9134667694473854154[47] = 1;
   out_9134667694473854154[48] = 0;
   out_9134667694473854154[49] = 0;
   out_9134667694473854154[50] = 0;
   out_9134667694473854154[51] = 0;
   out_9134667694473854154[52] = 0;
   out_9134667694473854154[53] = 0;
}
void h_10(double *state, double *unused, double *out_5667229312182531519) {
   out_5667229312182531519[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_5667229312182531519[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_5667229312182531519[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_1991114127340931663) {
   out_1991114127340931663[0] = 0;
   out_1991114127340931663[1] = 9.8100000000000005*cos(state[1]);
   out_1991114127340931663[2] = 0;
   out_1991114127340931663[3] = 0;
   out_1991114127340931663[4] = -state[8];
   out_1991114127340931663[5] = state[7];
   out_1991114127340931663[6] = 0;
   out_1991114127340931663[7] = state[5];
   out_1991114127340931663[8] = -state[4];
   out_1991114127340931663[9] = 0;
   out_1991114127340931663[10] = 0;
   out_1991114127340931663[11] = 0;
   out_1991114127340931663[12] = 1;
   out_1991114127340931663[13] = 0;
   out_1991114127340931663[14] = 0;
   out_1991114127340931663[15] = 1;
   out_1991114127340931663[16] = 0;
   out_1991114127340931663[17] = 0;
   out_1991114127340931663[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_1991114127340931663[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_1991114127340931663[20] = 0;
   out_1991114127340931663[21] = state[8];
   out_1991114127340931663[22] = 0;
   out_1991114127340931663[23] = -state[6];
   out_1991114127340931663[24] = -state[5];
   out_1991114127340931663[25] = 0;
   out_1991114127340931663[26] = state[3];
   out_1991114127340931663[27] = 0;
   out_1991114127340931663[28] = 0;
   out_1991114127340931663[29] = 0;
   out_1991114127340931663[30] = 0;
   out_1991114127340931663[31] = 1;
   out_1991114127340931663[32] = 0;
   out_1991114127340931663[33] = 0;
   out_1991114127340931663[34] = 1;
   out_1991114127340931663[35] = 0;
   out_1991114127340931663[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_1991114127340931663[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_1991114127340931663[38] = 0;
   out_1991114127340931663[39] = -state[7];
   out_1991114127340931663[40] = state[6];
   out_1991114127340931663[41] = 0;
   out_1991114127340931663[42] = state[4];
   out_1991114127340931663[43] = -state[3];
   out_1991114127340931663[44] = 0;
   out_1991114127340931663[45] = 0;
   out_1991114127340931663[46] = 0;
   out_1991114127340931663[47] = 0;
   out_1991114127340931663[48] = 0;
   out_1991114127340931663[49] = 0;
   out_1991114127340931663[50] = 1;
   out_1991114127340931663[51] = 0;
   out_1991114127340931663[52] = 0;
   out_1991114127340931663[53] = 1;
}
void h_13(double *state, double *unused, double *out_4982311811290779640) {
   out_4982311811290779640[0] = state[3];
   out_4982311811290779640[1] = state[4];
   out_4982311811290779640[2] = state[5];
}
void H_13(double *state, double *unused, double *out_1524036486157153225) {
   out_1524036486157153225[0] = 0;
   out_1524036486157153225[1] = 0;
   out_1524036486157153225[2] = 0;
   out_1524036486157153225[3] = 1;
   out_1524036486157153225[4] = 0;
   out_1524036486157153225[5] = 0;
   out_1524036486157153225[6] = 0;
   out_1524036486157153225[7] = 0;
   out_1524036486157153225[8] = 0;
   out_1524036486157153225[9] = 0;
   out_1524036486157153225[10] = 0;
   out_1524036486157153225[11] = 0;
   out_1524036486157153225[12] = 0;
   out_1524036486157153225[13] = 0;
   out_1524036486157153225[14] = 0;
   out_1524036486157153225[15] = 0;
   out_1524036486157153225[16] = 0;
   out_1524036486157153225[17] = 0;
   out_1524036486157153225[18] = 0;
   out_1524036486157153225[19] = 0;
   out_1524036486157153225[20] = 0;
   out_1524036486157153225[21] = 0;
   out_1524036486157153225[22] = 1;
   out_1524036486157153225[23] = 0;
   out_1524036486157153225[24] = 0;
   out_1524036486157153225[25] = 0;
   out_1524036486157153225[26] = 0;
   out_1524036486157153225[27] = 0;
   out_1524036486157153225[28] = 0;
   out_1524036486157153225[29] = 0;
   out_1524036486157153225[30] = 0;
   out_1524036486157153225[31] = 0;
   out_1524036486157153225[32] = 0;
   out_1524036486157153225[33] = 0;
   out_1524036486157153225[34] = 0;
   out_1524036486157153225[35] = 0;
   out_1524036486157153225[36] = 0;
   out_1524036486157153225[37] = 0;
   out_1524036486157153225[38] = 0;
   out_1524036486157153225[39] = 0;
   out_1524036486157153225[40] = 0;
   out_1524036486157153225[41] = 1;
   out_1524036486157153225[42] = 0;
   out_1524036486157153225[43] = 0;
   out_1524036486157153225[44] = 0;
   out_1524036486157153225[45] = 0;
   out_1524036486157153225[46] = 0;
   out_1524036486157153225[47] = 0;
   out_1524036486157153225[48] = 0;
   out_1524036486157153225[49] = 0;
   out_1524036486157153225[50] = 0;
   out_1524036486157153225[51] = 0;
   out_1524036486157153225[52] = 0;
   out_1524036486157153225[53] = 0;
}
void h_14(double *state, double *unused, double *out_2641401796433646993) {
   out_2641401796433646993[0] = state[6];
   out_2641401796433646993[1] = state[7];
   out_2641401796433646993[2] = state[8];
}
void H_14(double *state, double *unused, double *out_5171426838134369625) {
   out_5171426838134369625[0] = 0;
   out_5171426838134369625[1] = 0;
   out_5171426838134369625[2] = 0;
   out_5171426838134369625[3] = 0;
   out_5171426838134369625[4] = 0;
   out_5171426838134369625[5] = 0;
   out_5171426838134369625[6] = 1;
   out_5171426838134369625[7] = 0;
   out_5171426838134369625[8] = 0;
   out_5171426838134369625[9] = 0;
   out_5171426838134369625[10] = 0;
   out_5171426838134369625[11] = 0;
   out_5171426838134369625[12] = 0;
   out_5171426838134369625[13] = 0;
   out_5171426838134369625[14] = 0;
   out_5171426838134369625[15] = 0;
   out_5171426838134369625[16] = 0;
   out_5171426838134369625[17] = 0;
   out_5171426838134369625[18] = 0;
   out_5171426838134369625[19] = 0;
   out_5171426838134369625[20] = 0;
   out_5171426838134369625[21] = 0;
   out_5171426838134369625[22] = 0;
   out_5171426838134369625[23] = 0;
   out_5171426838134369625[24] = 0;
   out_5171426838134369625[25] = 1;
   out_5171426838134369625[26] = 0;
   out_5171426838134369625[27] = 0;
   out_5171426838134369625[28] = 0;
   out_5171426838134369625[29] = 0;
   out_5171426838134369625[30] = 0;
   out_5171426838134369625[31] = 0;
   out_5171426838134369625[32] = 0;
   out_5171426838134369625[33] = 0;
   out_5171426838134369625[34] = 0;
   out_5171426838134369625[35] = 0;
   out_5171426838134369625[36] = 0;
   out_5171426838134369625[37] = 0;
   out_5171426838134369625[38] = 0;
   out_5171426838134369625[39] = 0;
   out_5171426838134369625[40] = 0;
   out_5171426838134369625[41] = 0;
   out_5171426838134369625[42] = 0;
   out_5171426838134369625[43] = 0;
   out_5171426838134369625[44] = 1;
   out_5171426838134369625[45] = 0;
   out_5171426838134369625[46] = 0;
   out_5171426838134369625[47] = 0;
   out_5171426838134369625[48] = 0;
   out_5171426838134369625[49] = 0;
   out_5171426838134369625[50] = 0;
   out_5171426838134369625[51] = 0;
   out_5171426838134369625[52] = 0;
   out_5171426838134369625[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_8671762424529403446) {
  err_fun(nom_x, delta_x, out_8671762424529403446);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1397291771381643074) {
  inv_err_fun(nom_x, true_x, out_1397291771381643074);
}
void pose_H_mod_fun(double *state, double *out_4697449342306381098) {
  H_mod_fun(state, out_4697449342306381098);
}
void pose_f_fun(double *state, double dt, double *out_5164270133459863248) {
  f_fun(state,  dt, out_5164270133459863248);
}
void pose_F_fun(double *state, double dt, double *out_7873013763646901939) {
  F_fun(state,  dt, out_7873013763646901939);
}
void pose_h_4(double *state, double *unused, double *out_134519841797385298) {
  h_4(state, unused, out_134519841797385298);
}
void pose_H_4(double *state, double *unused, double *out_9134667694473854154) {
  H_4(state, unused, out_9134667694473854154);
}
void pose_h_10(double *state, double *unused, double *out_5667229312182531519) {
  h_10(state, unused, out_5667229312182531519);
}
void pose_H_10(double *state, double *unused, double *out_1991114127340931663) {
  H_10(state, unused, out_1991114127340931663);
}
void pose_h_13(double *state, double *unused, double *out_4982311811290779640) {
  h_13(state, unused, out_4982311811290779640);
}
void pose_H_13(double *state, double *unused, double *out_1524036486157153225) {
  H_13(state, unused, out_1524036486157153225);
}
void pose_h_14(double *state, double *unused, double *out_2641401796433646993) {
  h_14(state, unused, out_2641401796433646993);
}
void pose_H_14(double *state, double *unused, double *out_5171426838134369625) {
  H_14(state, unused, out_5171426838134369625);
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
