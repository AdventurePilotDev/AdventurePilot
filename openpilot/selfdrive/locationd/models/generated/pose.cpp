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
void err_fun(double *nom_x, double *delta_x, double *out_7040239770793230850) {
   out_7040239770793230850[0] = delta_x[0] + nom_x[0];
   out_7040239770793230850[1] = delta_x[1] + nom_x[1];
   out_7040239770793230850[2] = delta_x[2] + nom_x[2];
   out_7040239770793230850[3] = delta_x[3] + nom_x[3];
   out_7040239770793230850[4] = delta_x[4] + nom_x[4];
   out_7040239770793230850[5] = delta_x[5] + nom_x[5];
   out_7040239770793230850[6] = delta_x[6] + nom_x[6];
   out_7040239770793230850[7] = delta_x[7] + nom_x[7];
   out_7040239770793230850[8] = delta_x[8] + nom_x[8];
   out_7040239770793230850[9] = delta_x[9] + nom_x[9];
   out_7040239770793230850[10] = delta_x[10] + nom_x[10];
   out_7040239770793230850[11] = delta_x[11] + nom_x[11];
   out_7040239770793230850[12] = delta_x[12] + nom_x[12];
   out_7040239770793230850[13] = delta_x[13] + nom_x[13];
   out_7040239770793230850[14] = delta_x[14] + nom_x[14];
   out_7040239770793230850[15] = delta_x[15] + nom_x[15];
   out_7040239770793230850[16] = delta_x[16] + nom_x[16];
   out_7040239770793230850[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4517589385372299511) {
   out_4517589385372299511[0] = -nom_x[0] + true_x[0];
   out_4517589385372299511[1] = -nom_x[1] + true_x[1];
   out_4517589385372299511[2] = -nom_x[2] + true_x[2];
   out_4517589385372299511[3] = -nom_x[3] + true_x[3];
   out_4517589385372299511[4] = -nom_x[4] + true_x[4];
   out_4517589385372299511[5] = -nom_x[5] + true_x[5];
   out_4517589385372299511[6] = -nom_x[6] + true_x[6];
   out_4517589385372299511[7] = -nom_x[7] + true_x[7];
   out_4517589385372299511[8] = -nom_x[8] + true_x[8];
   out_4517589385372299511[9] = -nom_x[9] + true_x[9];
   out_4517589385372299511[10] = -nom_x[10] + true_x[10];
   out_4517589385372299511[11] = -nom_x[11] + true_x[11];
   out_4517589385372299511[12] = -nom_x[12] + true_x[12];
   out_4517589385372299511[13] = -nom_x[13] + true_x[13];
   out_4517589385372299511[14] = -nom_x[14] + true_x[14];
   out_4517589385372299511[15] = -nom_x[15] + true_x[15];
   out_4517589385372299511[16] = -nom_x[16] + true_x[16];
   out_4517589385372299511[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_224273768959047799) {
   out_224273768959047799[0] = 1.0;
   out_224273768959047799[1] = 0.0;
   out_224273768959047799[2] = 0.0;
   out_224273768959047799[3] = 0.0;
   out_224273768959047799[4] = 0.0;
   out_224273768959047799[5] = 0.0;
   out_224273768959047799[6] = 0.0;
   out_224273768959047799[7] = 0.0;
   out_224273768959047799[8] = 0.0;
   out_224273768959047799[9] = 0.0;
   out_224273768959047799[10] = 0.0;
   out_224273768959047799[11] = 0.0;
   out_224273768959047799[12] = 0.0;
   out_224273768959047799[13] = 0.0;
   out_224273768959047799[14] = 0.0;
   out_224273768959047799[15] = 0.0;
   out_224273768959047799[16] = 0.0;
   out_224273768959047799[17] = 0.0;
   out_224273768959047799[18] = 0.0;
   out_224273768959047799[19] = 1.0;
   out_224273768959047799[20] = 0.0;
   out_224273768959047799[21] = 0.0;
   out_224273768959047799[22] = 0.0;
   out_224273768959047799[23] = 0.0;
   out_224273768959047799[24] = 0.0;
   out_224273768959047799[25] = 0.0;
   out_224273768959047799[26] = 0.0;
   out_224273768959047799[27] = 0.0;
   out_224273768959047799[28] = 0.0;
   out_224273768959047799[29] = 0.0;
   out_224273768959047799[30] = 0.0;
   out_224273768959047799[31] = 0.0;
   out_224273768959047799[32] = 0.0;
   out_224273768959047799[33] = 0.0;
   out_224273768959047799[34] = 0.0;
   out_224273768959047799[35] = 0.0;
   out_224273768959047799[36] = 0.0;
   out_224273768959047799[37] = 0.0;
   out_224273768959047799[38] = 1.0;
   out_224273768959047799[39] = 0.0;
   out_224273768959047799[40] = 0.0;
   out_224273768959047799[41] = 0.0;
   out_224273768959047799[42] = 0.0;
   out_224273768959047799[43] = 0.0;
   out_224273768959047799[44] = 0.0;
   out_224273768959047799[45] = 0.0;
   out_224273768959047799[46] = 0.0;
   out_224273768959047799[47] = 0.0;
   out_224273768959047799[48] = 0.0;
   out_224273768959047799[49] = 0.0;
   out_224273768959047799[50] = 0.0;
   out_224273768959047799[51] = 0.0;
   out_224273768959047799[52] = 0.0;
   out_224273768959047799[53] = 0.0;
   out_224273768959047799[54] = 0.0;
   out_224273768959047799[55] = 0.0;
   out_224273768959047799[56] = 0.0;
   out_224273768959047799[57] = 1.0;
   out_224273768959047799[58] = 0.0;
   out_224273768959047799[59] = 0.0;
   out_224273768959047799[60] = 0.0;
   out_224273768959047799[61] = 0.0;
   out_224273768959047799[62] = 0.0;
   out_224273768959047799[63] = 0.0;
   out_224273768959047799[64] = 0.0;
   out_224273768959047799[65] = 0.0;
   out_224273768959047799[66] = 0.0;
   out_224273768959047799[67] = 0.0;
   out_224273768959047799[68] = 0.0;
   out_224273768959047799[69] = 0.0;
   out_224273768959047799[70] = 0.0;
   out_224273768959047799[71] = 0.0;
   out_224273768959047799[72] = 0.0;
   out_224273768959047799[73] = 0.0;
   out_224273768959047799[74] = 0.0;
   out_224273768959047799[75] = 0.0;
   out_224273768959047799[76] = 1.0;
   out_224273768959047799[77] = 0.0;
   out_224273768959047799[78] = 0.0;
   out_224273768959047799[79] = 0.0;
   out_224273768959047799[80] = 0.0;
   out_224273768959047799[81] = 0.0;
   out_224273768959047799[82] = 0.0;
   out_224273768959047799[83] = 0.0;
   out_224273768959047799[84] = 0.0;
   out_224273768959047799[85] = 0.0;
   out_224273768959047799[86] = 0.0;
   out_224273768959047799[87] = 0.0;
   out_224273768959047799[88] = 0.0;
   out_224273768959047799[89] = 0.0;
   out_224273768959047799[90] = 0.0;
   out_224273768959047799[91] = 0.0;
   out_224273768959047799[92] = 0.0;
   out_224273768959047799[93] = 0.0;
   out_224273768959047799[94] = 0.0;
   out_224273768959047799[95] = 1.0;
   out_224273768959047799[96] = 0.0;
   out_224273768959047799[97] = 0.0;
   out_224273768959047799[98] = 0.0;
   out_224273768959047799[99] = 0.0;
   out_224273768959047799[100] = 0.0;
   out_224273768959047799[101] = 0.0;
   out_224273768959047799[102] = 0.0;
   out_224273768959047799[103] = 0.0;
   out_224273768959047799[104] = 0.0;
   out_224273768959047799[105] = 0.0;
   out_224273768959047799[106] = 0.0;
   out_224273768959047799[107] = 0.0;
   out_224273768959047799[108] = 0.0;
   out_224273768959047799[109] = 0.0;
   out_224273768959047799[110] = 0.0;
   out_224273768959047799[111] = 0.0;
   out_224273768959047799[112] = 0.0;
   out_224273768959047799[113] = 0.0;
   out_224273768959047799[114] = 1.0;
   out_224273768959047799[115] = 0.0;
   out_224273768959047799[116] = 0.0;
   out_224273768959047799[117] = 0.0;
   out_224273768959047799[118] = 0.0;
   out_224273768959047799[119] = 0.0;
   out_224273768959047799[120] = 0.0;
   out_224273768959047799[121] = 0.0;
   out_224273768959047799[122] = 0.0;
   out_224273768959047799[123] = 0.0;
   out_224273768959047799[124] = 0.0;
   out_224273768959047799[125] = 0.0;
   out_224273768959047799[126] = 0.0;
   out_224273768959047799[127] = 0.0;
   out_224273768959047799[128] = 0.0;
   out_224273768959047799[129] = 0.0;
   out_224273768959047799[130] = 0.0;
   out_224273768959047799[131] = 0.0;
   out_224273768959047799[132] = 0.0;
   out_224273768959047799[133] = 1.0;
   out_224273768959047799[134] = 0.0;
   out_224273768959047799[135] = 0.0;
   out_224273768959047799[136] = 0.0;
   out_224273768959047799[137] = 0.0;
   out_224273768959047799[138] = 0.0;
   out_224273768959047799[139] = 0.0;
   out_224273768959047799[140] = 0.0;
   out_224273768959047799[141] = 0.0;
   out_224273768959047799[142] = 0.0;
   out_224273768959047799[143] = 0.0;
   out_224273768959047799[144] = 0.0;
   out_224273768959047799[145] = 0.0;
   out_224273768959047799[146] = 0.0;
   out_224273768959047799[147] = 0.0;
   out_224273768959047799[148] = 0.0;
   out_224273768959047799[149] = 0.0;
   out_224273768959047799[150] = 0.0;
   out_224273768959047799[151] = 0.0;
   out_224273768959047799[152] = 1.0;
   out_224273768959047799[153] = 0.0;
   out_224273768959047799[154] = 0.0;
   out_224273768959047799[155] = 0.0;
   out_224273768959047799[156] = 0.0;
   out_224273768959047799[157] = 0.0;
   out_224273768959047799[158] = 0.0;
   out_224273768959047799[159] = 0.0;
   out_224273768959047799[160] = 0.0;
   out_224273768959047799[161] = 0.0;
   out_224273768959047799[162] = 0.0;
   out_224273768959047799[163] = 0.0;
   out_224273768959047799[164] = 0.0;
   out_224273768959047799[165] = 0.0;
   out_224273768959047799[166] = 0.0;
   out_224273768959047799[167] = 0.0;
   out_224273768959047799[168] = 0.0;
   out_224273768959047799[169] = 0.0;
   out_224273768959047799[170] = 0.0;
   out_224273768959047799[171] = 1.0;
   out_224273768959047799[172] = 0.0;
   out_224273768959047799[173] = 0.0;
   out_224273768959047799[174] = 0.0;
   out_224273768959047799[175] = 0.0;
   out_224273768959047799[176] = 0.0;
   out_224273768959047799[177] = 0.0;
   out_224273768959047799[178] = 0.0;
   out_224273768959047799[179] = 0.0;
   out_224273768959047799[180] = 0.0;
   out_224273768959047799[181] = 0.0;
   out_224273768959047799[182] = 0.0;
   out_224273768959047799[183] = 0.0;
   out_224273768959047799[184] = 0.0;
   out_224273768959047799[185] = 0.0;
   out_224273768959047799[186] = 0.0;
   out_224273768959047799[187] = 0.0;
   out_224273768959047799[188] = 0.0;
   out_224273768959047799[189] = 0.0;
   out_224273768959047799[190] = 1.0;
   out_224273768959047799[191] = 0.0;
   out_224273768959047799[192] = 0.0;
   out_224273768959047799[193] = 0.0;
   out_224273768959047799[194] = 0.0;
   out_224273768959047799[195] = 0.0;
   out_224273768959047799[196] = 0.0;
   out_224273768959047799[197] = 0.0;
   out_224273768959047799[198] = 0.0;
   out_224273768959047799[199] = 0.0;
   out_224273768959047799[200] = 0.0;
   out_224273768959047799[201] = 0.0;
   out_224273768959047799[202] = 0.0;
   out_224273768959047799[203] = 0.0;
   out_224273768959047799[204] = 0.0;
   out_224273768959047799[205] = 0.0;
   out_224273768959047799[206] = 0.0;
   out_224273768959047799[207] = 0.0;
   out_224273768959047799[208] = 0.0;
   out_224273768959047799[209] = 1.0;
   out_224273768959047799[210] = 0.0;
   out_224273768959047799[211] = 0.0;
   out_224273768959047799[212] = 0.0;
   out_224273768959047799[213] = 0.0;
   out_224273768959047799[214] = 0.0;
   out_224273768959047799[215] = 0.0;
   out_224273768959047799[216] = 0.0;
   out_224273768959047799[217] = 0.0;
   out_224273768959047799[218] = 0.0;
   out_224273768959047799[219] = 0.0;
   out_224273768959047799[220] = 0.0;
   out_224273768959047799[221] = 0.0;
   out_224273768959047799[222] = 0.0;
   out_224273768959047799[223] = 0.0;
   out_224273768959047799[224] = 0.0;
   out_224273768959047799[225] = 0.0;
   out_224273768959047799[226] = 0.0;
   out_224273768959047799[227] = 0.0;
   out_224273768959047799[228] = 1.0;
   out_224273768959047799[229] = 0.0;
   out_224273768959047799[230] = 0.0;
   out_224273768959047799[231] = 0.0;
   out_224273768959047799[232] = 0.0;
   out_224273768959047799[233] = 0.0;
   out_224273768959047799[234] = 0.0;
   out_224273768959047799[235] = 0.0;
   out_224273768959047799[236] = 0.0;
   out_224273768959047799[237] = 0.0;
   out_224273768959047799[238] = 0.0;
   out_224273768959047799[239] = 0.0;
   out_224273768959047799[240] = 0.0;
   out_224273768959047799[241] = 0.0;
   out_224273768959047799[242] = 0.0;
   out_224273768959047799[243] = 0.0;
   out_224273768959047799[244] = 0.0;
   out_224273768959047799[245] = 0.0;
   out_224273768959047799[246] = 0.0;
   out_224273768959047799[247] = 1.0;
   out_224273768959047799[248] = 0.0;
   out_224273768959047799[249] = 0.0;
   out_224273768959047799[250] = 0.0;
   out_224273768959047799[251] = 0.0;
   out_224273768959047799[252] = 0.0;
   out_224273768959047799[253] = 0.0;
   out_224273768959047799[254] = 0.0;
   out_224273768959047799[255] = 0.0;
   out_224273768959047799[256] = 0.0;
   out_224273768959047799[257] = 0.0;
   out_224273768959047799[258] = 0.0;
   out_224273768959047799[259] = 0.0;
   out_224273768959047799[260] = 0.0;
   out_224273768959047799[261] = 0.0;
   out_224273768959047799[262] = 0.0;
   out_224273768959047799[263] = 0.0;
   out_224273768959047799[264] = 0.0;
   out_224273768959047799[265] = 0.0;
   out_224273768959047799[266] = 1.0;
   out_224273768959047799[267] = 0.0;
   out_224273768959047799[268] = 0.0;
   out_224273768959047799[269] = 0.0;
   out_224273768959047799[270] = 0.0;
   out_224273768959047799[271] = 0.0;
   out_224273768959047799[272] = 0.0;
   out_224273768959047799[273] = 0.0;
   out_224273768959047799[274] = 0.0;
   out_224273768959047799[275] = 0.0;
   out_224273768959047799[276] = 0.0;
   out_224273768959047799[277] = 0.0;
   out_224273768959047799[278] = 0.0;
   out_224273768959047799[279] = 0.0;
   out_224273768959047799[280] = 0.0;
   out_224273768959047799[281] = 0.0;
   out_224273768959047799[282] = 0.0;
   out_224273768959047799[283] = 0.0;
   out_224273768959047799[284] = 0.0;
   out_224273768959047799[285] = 1.0;
   out_224273768959047799[286] = 0.0;
   out_224273768959047799[287] = 0.0;
   out_224273768959047799[288] = 0.0;
   out_224273768959047799[289] = 0.0;
   out_224273768959047799[290] = 0.0;
   out_224273768959047799[291] = 0.0;
   out_224273768959047799[292] = 0.0;
   out_224273768959047799[293] = 0.0;
   out_224273768959047799[294] = 0.0;
   out_224273768959047799[295] = 0.0;
   out_224273768959047799[296] = 0.0;
   out_224273768959047799[297] = 0.0;
   out_224273768959047799[298] = 0.0;
   out_224273768959047799[299] = 0.0;
   out_224273768959047799[300] = 0.0;
   out_224273768959047799[301] = 0.0;
   out_224273768959047799[302] = 0.0;
   out_224273768959047799[303] = 0.0;
   out_224273768959047799[304] = 1.0;
   out_224273768959047799[305] = 0.0;
   out_224273768959047799[306] = 0.0;
   out_224273768959047799[307] = 0.0;
   out_224273768959047799[308] = 0.0;
   out_224273768959047799[309] = 0.0;
   out_224273768959047799[310] = 0.0;
   out_224273768959047799[311] = 0.0;
   out_224273768959047799[312] = 0.0;
   out_224273768959047799[313] = 0.0;
   out_224273768959047799[314] = 0.0;
   out_224273768959047799[315] = 0.0;
   out_224273768959047799[316] = 0.0;
   out_224273768959047799[317] = 0.0;
   out_224273768959047799[318] = 0.0;
   out_224273768959047799[319] = 0.0;
   out_224273768959047799[320] = 0.0;
   out_224273768959047799[321] = 0.0;
   out_224273768959047799[322] = 0.0;
   out_224273768959047799[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_5429564435336811216) {
   out_5429564435336811216[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_5429564435336811216[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_5429564435336811216[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_5429564435336811216[3] = dt*state[12] + state[3];
   out_5429564435336811216[4] = dt*state[13] + state[4];
   out_5429564435336811216[5] = dt*state[14] + state[5];
   out_5429564435336811216[6] = state[6];
   out_5429564435336811216[7] = state[7];
   out_5429564435336811216[8] = state[8];
   out_5429564435336811216[9] = state[9];
   out_5429564435336811216[10] = state[10];
   out_5429564435336811216[11] = state[11];
   out_5429564435336811216[12] = state[12];
   out_5429564435336811216[13] = state[13];
   out_5429564435336811216[14] = state[14];
   out_5429564435336811216[15] = state[15];
   out_5429564435336811216[16] = state[16];
   out_5429564435336811216[17] = state[17];
}
void F_fun(double *state, double dt, double *out_4344835214060195700) {
   out_4344835214060195700[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4344835214060195700[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4344835214060195700[2] = 0;
   out_4344835214060195700[3] = 0;
   out_4344835214060195700[4] = 0;
   out_4344835214060195700[5] = 0;
   out_4344835214060195700[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4344835214060195700[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4344835214060195700[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4344835214060195700[9] = 0;
   out_4344835214060195700[10] = 0;
   out_4344835214060195700[11] = 0;
   out_4344835214060195700[12] = 0;
   out_4344835214060195700[13] = 0;
   out_4344835214060195700[14] = 0;
   out_4344835214060195700[15] = 0;
   out_4344835214060195700[16] = 0;
   out_4344835214060195700[17] = 0;
   out_4344835214060195700[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4344835214060195700[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4344835214060195700[20] = 0;
   out_4344835214060195700[21] = 0;
   out_4344835214060195700[22] = 0;
   out_4344835214060195700[23] = 0;
   out_4344835214060195700[24] = 0;
   out_4344835214060195700[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4344835214060195700[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4344835214060195700[27] = 0;
   out_4344835214060195700[28] = 0;
   out_4344835214060195700[29] = 0;
   out_4344835214060195700[30] = 0;
   out_4344835214060195700[31] = 0;
   out_4344835214060195700[32] = 0;
   out_4344835214060195700[33] = 0;
   out_4344835214060195700[34] = 0;
   out_4344835214060195700[35] = 0;
   out_4344835214060195700[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4344835214060195700[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4344835214060195700[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4344835214060195700[39] = 0;
   out_4344835214060195700[40] = 0;
   out_4344835214060195700[41] = 0;
   out_4344835214060195700[42] = 0;
   out_4344835214060195700[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4344835214060195700[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4344835214060195700[45] = 0;
   out_4344835214060195700[46] = 0;
   out_4344835214060195700[47] = 0;
   out_4344835214060195700[48] = 0;
   out_4344835214060195700[49] = 0;
   out_4344835214060195700[50] = 0;
   out_4344835214060195700[51] = 0;
   out_4344835214060195700[52] = 0;
   out_4344835214060195700[53] = 0;
   out_4344835214060195700[54] = 0;
   out_4344835214060195700[55] = 0;
   out_4344835214060195700[56] = 0;
   out_4344835214060195700[57] = 1;
   out_4344835214060195700[58] = 0;
   out_4344835214060195700[59] = 0;
   out_4344835214060195700[60] = 0;
   out_4344835214060195700[61] = 0;
   out_4344835214060195700[62] = 0;
   out_4344835214060195700[63] = 0;
   out_4344835214060195700[64] = 0;
   out_4344835214060195700[65] = 0;
   out_4344835214060195700[66] = dt;
   out_4344835214060195700[67] = 0;
   out_4344835214060195700[68] = 0;
   out_4344835214060195700[69] = 0;
   out_4344835214060195700[70] = 0;
   out_4344835214060195700[71] = 0;
   out_4344835214060195700[72] = 0;
   out_4344835214060195700[73] = 0;
   out_4344835214060195700[74] = 0;
   out_4344835214060195700[75] = 0;
   out_4344835214060195700[76] = 1;
   out_4344835214060195700[77] = 0;
   out_4344835214060195700[78] = 0;
   out_4344835214060195700[79] = 0;
   out_4344835214060195700[80] = 0;
   out_4344835214060195700[81] = 0;
   out_4344835214060195700[82] = 0;
   out_4344835214060195700[83] = 0;
   out_4344835214060195700[84] = 0;
   out_4344835214060195700[85] = dt;
   out_4344835214060195700[86] = 0;
   out_4344835214060195700[87] = 0;
   out_4344835214060195700[88] = 0;
   out_4344835214060195700[89] = 0;
   out_4344835214060195700[90] = 0;
   out_4344835214060195700[91] = 0;
   out_4344835214060195700[92] = 0;
   out_4344835214060195700[93] = 0;
   out_4344835214060195700[94] = 0;
   out_4344835214060195700[95] = 1;
   out_4344835214060195700[96] = 0;
   out_4344835214060195700[97] = 0;
   out_4344835214060195700[98] = 0;
   out_4344835214060195700[99] = 0;
   out_4344835214060195700[100] = 0;
   out_4344835214060195700[101] = 0;
   out_4344835214060195700[102] = 0;
   out_4344835214060195700[103] = 0;
   out_4344835214060195700[104] = dt;
   out_4344835214060195700[105] = 0;
   out_4344835214060195700[106] = 0;
   out_4344835214060195700[107] = 0;
   out_4344835214060195700[108] = 0;
   out_4344835214060195700[109] = 0;
   out_4344835214060195700[110] = 0;
   out_4344835214060195700[111] = 0;
   out_4344835214060195700[112] = 0;
   out_4344835214060195700[113] = 0;
   out_4344835214060195700[114] = 1;
   out_4344835214060195700[115] = 0;
   out_4344835214060195700[116] = 0;
   out_4344835214060195700[117] = 0;
   out_4344835214060195700[118] = 0;
   out_4344835214060195700[119] = 0;
   out_4344835214060195700[120] = 0;
   out_4344835214060195700[121] = 0;
   out_4344835214060195700[122] = 0;
   out_4344835214060195700[123] = 0;
   out_4344835214060195700[124] = 0;
   out_4344835214060195700[125] = 0;
   out_4344835214060195700[126] = 0;
   out_4344835214060195700[127] = 0;
   out_4344835214060195700[128] = 0;
   out_4344835214060195700[129] = 0;
   out_4344835214060195700[130] = 0;
   out_4344835214060195700[131] = 0;
   out_4344835214060195700[132] = 0;
   out_4344835214060195700[133] = 1;
   out_4344835214060195700[134] = 0;
   out_4344835214060195700[135] = 0;
   out_4344835214060195700[136] = 0;
   out_4344835214060195700[137] = 0;
   out_4344835214060195700[138] = 0;
   out_4344835214060195700[139] = 0;
   out_4344835214060195700[140] = 0;
   out_4344835214060195700[141] = 0;
   out_4344835214060195700[142] = 0;
   out_4344835214060195700[143] = 0;
   out_4344835214060195700[144] = 0;
   out_4344835214060195700[145] = 0;
   out_4344835214060195700[146] = 0;
   out_4344835214060195700[147] = 0;
   out_4344835214060195700[148] = 0;
   out_4344835214060195700[149] = 0;
   out_4344835214060195700[150] = 0;
   out_4344835214060195700[151] = 0;
   out_4344835214060195700[152] = 1;
   out_4344835214060195700[153] = 0;
   out_4344835214060195700[154] = 0;
   out_4344835214060195700[155] = 0;
   out_4344835214060195700[156] = 0;
   out_4344835214060195700[157] = 0;
   out_4344835214060195700[158] = 0;
   out_4344835214060195700[159] = 0;
   out_4344835214060195700[160] = 0;
   out_4344835214060195700[161] = 0;
   out_4344835214060195700[162] = 0;
   out_4344835214060195700[163] = 0;
   out_4344835214060195700[164] = 0;
   out_4344835214060195700[165] = 0;
   out_4344835214060195700[166] = 0;
   out_4344835214060195700[167] = 0;
   out_4344835214060195700[168] = 0;
   out_4344835214060195700[169] = 0;
   out_4344835214060195700[170] = 0;
   out_4344835214060195700[171] = 1;
   out_4344835214060195700[172] = 0;
   out_4344835214060195700[173] = 0;
   out_4344835214060195700[174] = 0;
   out_4344835214060195700[175] = 0;
   out_4344835214060195700[176] = 0;
   out_4344835214060195700[177] = 0;
   out_4344835214060195700[178] = 0;
   out_4344835214060195700[179] = 0;
   out_4344835214060195700[180] = 0;
   out_4344835214060195700[181] = 0;
   out_4344835214060195700[182] = 0;
   out_4344835214060195700[183] = 0;
   out_4344835214060195700[184] = 0;
   out_4344835214060195700[185] = 0;
   out_4344835214060195700[186] = 0;
   out_4344835214060195700[187] = 0;
   out_4344835214060195700[188] = 0;
   out_4344835214060195700[189] = 0;
   out_4344835214060195700[190] = 1;
   out_4344835214060195700[191] = 0;
   out_4344835214060195700[192] = 0;
   out_4344835214060195700[193] = 0;
   out_4344835214060195700[194] = 0;
   out_4344835214060195700[195] = 0;
   out_4344835214060195700[196] = 0;
   out_4344835214060195700[197] = 0;
   out_4344835214060195700[198] = 0;
   out_4344835214060195700[199] = 0;
   out_4344835214060195700[200] = 0;
   out_4344835214060195700[201] = 0;
   out_4344835214060195700[202] = 0;
   out_4344835214060195700[203] = 0;
   out_4344835214060195700[204] = 0;
   out_4344835214060195700[205] = 0;
   out_4344835214060195700[206] = 0;
   out_4344835214060195700[207] = 0;
   out_4344835214060195700[208] = 0;
   out_4344835214060195700[209] = 1;
   out_4344835214060195700[210] = 0;
   out_4344835214060195700[211] = 0;
   out_4344835214060195700[212] = 0;
   out_4344835214060195700[213] = 0;
   out_4344835214060195700[214] = 0;
   out_4344835214060195700[215] = 0;
   out_4344835214060195700[216] = 0;
   out_4344835214060195700[217] = 0;
   out_4344835214060195700[218] = 0;
   out_4344835214060195700[219] = 0;
   out_4344835214060195700[220] = 0;
   out_4344835214060195700[221] = 0;
   out_4344835214060195700[222] = 0;
   out_4344835214060195700[223] = 0;
   out_4344835214060195700[224] = 0;
   out_4344835214060195700[225] = 0;
   out_4344835214060195700[226] = 0;
   out_4344835214060195700[227] = 0;
   out_4344835214060195700[228] = 1;
   out_4344835214060195700[229] = 0;
   out_4344835214060195700[230] = 0;
   out_4344835214060195700[231] = 0;
   out_4344835214060195700[232] = 0;
   out_4344835214060195700[233] = 0;
   out_4344835214060195700[234] = 0;
   out_4344835214060195700[235] = 0;
   out_4344835214060195700[236] = 0;
   out_4344835214060195700[237] = 0;
   out_4344835214060195700[238] = 0;
   out_4344835214060195700[239] = 0;
   out_4344835214060195700[240] = 0;
   out_4344835214060195700[241] = 0;
   out_4344835214060195700[242] = 0;
   out_4344835214060195700[243] = 0;
   out_4344835214060195700[244] = 0;
   out_4344835214060195700[245] = 0;
   out_4344835214060195700[246] = 0;
   out_4344835214060195700[247] = 1;
   out_4344835214060195700[248] = 0;
   out_4344835214060195700[249] = 0;
   out_4344835214060195700[250] = 0;
   out_4344835214060195700[251] = 0;
   out_4344835214060195700[252] = 0;
   out_4344835214060195700[253] = 0;
   out_4344835214060195700[254] = 0;
   out_4344835214060195700[255] = 0;
   out_4344835214060195700[256] = 0;
   out_4344835214060195700[257] = 0;
   out_4344835214060195700[258] = 0;
   out_4344835214060195700[259] = 0;
   out_4344835214060195700[260] = 0;
   out_4344835214060195700[261] = 0;
   out_4344835214060195700[262] = 0;
   out_4344835214060195700[263] = 0;
   out_4344835214060195700[264] = 0;
   out_4344835214060195700[265] = 0;
   out_4344835214060195700[266] = 1;
   out_4344835214060195700[267] = 0;
   out_4344835214060195700[268] = 0;
   out_4344835214060195700[269] = 0;
   out_4344835214060195700[270] = 0;
   out_4344835214060195700[271] = 0;
   out_4344835214060195700[272] = 0;
   out_4344835214060195700[273] = 0;
   out_4344835214060195700[274] = 0;
   out_4344835214060195700[275] = 0;
   out_4344835214060195700[276] = 0;
   out_4344835214060195700[277] = 0;
   out_4344835214060195700[278] = 0;
   out_4344835214060195700[279] = 0;
   out_4344835214060195700[280] = 0;
   out_4344835214060195700[281] = 0;
   out_4344835214060195700[282] = 0;
   out_4344835214060195700[283] = 0;
   out_4344835214060195700[284] = 0;
   out_4344835214060195700[285] = 1;
   out_4344835214060195700[286] = 0;
   out_4344835214060195700[287] = 0;
   out_4344835214060195700[288] = 0;
   out_4344835214060195700[289] = 0;
   out_4344835214060195700[290] = 0;
   out_4344835214060195700[291] = 0;
   out_4344835214060195700[292] = 0;
   out_4344835214060195700[293] = 0;
   out_4344835214060195700[294] = 0;
   out_4344835214060195700[295] = 0;
   out_4344835214060195700[296] = 0;
   out_4344835214060195700[297] = 0;
   out_4344835214060195700[298] = 0;
   out_4344835214060195700[299] = 0;
   out_4344835214060195700[300] = 0;
   out_4344835214060195700[301] = 0;
   out_4344835214060195700[302] = 0;
   out_4344835214060195700[303] = 0;
   out_4344835214060195700[304] = 1;
   out_4344835214060195700[305] = 0;
   out_4344835214060195700[306] = 0;
   out_4344835214060195700[307] = 0;
   out_4344835214060195700[308] = 0;
   out_4344835214060195700[309] = 0;
   out_4344835214060195700[310] = 0;
   out_4344835214060195700[311] = 0;
   out_4344835214060195700[312] = 0;
   out_4344835214060195700[313] = 0;
   out_4344835214060195700[314] = 0;
   out_4344835214060195700[315] = 0;
   out_4344835214060195700[316] = 0;
   out_4344835214060195700[317] = 0;
   out_4344835214060195700[318] = 0;
   out_4344835214060195700[319] = 0;
   out_4344835214060195700[320] = 0;
   out_4344835214060195700[321] = 0;
   out_4344835214060195700[322] = 0;
   out_4344835214060195700[323] = 1;
}
void h_4(double *state, double *unused, double *out_5056204636234754430) {
   out_5056204636234754430[0] = state[6] + state[9];
   out_5056204636234754430[1] = state[7] + state[10];
   out_5056204636234754430[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_3547533440884859773) {
   out_3547533440884859773[0] = 0;
   out_3547533440884859773[1] = 0;
   out_3547533440884859773[2] = 0;
   out_3547533440884859773[3] = 0;
   out_3547533440884859773[4] = 0;
   out_3547533440884859773[5] = 0;
   out_3547533440884859773[6] = 1;
   out_3547533440884859773[7] = 0;
   out_3547533440884859773[8] = 0;
   out_3547533440884859773[9] = 1;
   out_3547533440884859773[10] = 0;
   out_3547533440884859773[11] = 0;
   out_3547533440884859773[12] = 0;
   out_3547533440884859773[13] = 0;
   out_3547533440884859773[14] = 0;
   out_3547533440884859773[15] = 0;
   out_3547533440884859773[16] = 0;
   out_3547533440884859773[17] = 0;
   out_3547533440884859773[18] = 0;
   out_3547533440884859773[19] = 0;
   out_3547533440884859773[20] = 0;
   out_3547533440884859773[21] = 0;
   out_3547533440884859773[22] = 0;
   out_3547533440884859773[23] = 0;
   out_3547533440884859773[24] = 0;
   out_3547533440884859773[25] = 1;
   out_3547533440884859773[26] = 0;
   out_3547533440884859773[27] = 0;
   out_3547533440884859773[28] = 1;
   out_3547533440884859773[29] = 0;
   out_3547533440884859773[30] = 0;
   out_3547533440884859773[31] = 0;
   out_3547533440884859773[32] = 0;
   out_3547533440884859773[33] = 0;
   out_3547533440884859773[34] = 0;
   out_3547533440884859773[35] = 0;
   out_3547533440884859773[36] = 0;
   out_3547533440884859773[37] = 0;
   out_3547533440884859773[38] = 0;
   out_3547533440884859773[39] = 0;
   out_3547533440884859773[40] = 0;
   out_3547533440884859773[41] = 0;
   out_3547533440884859773[42] = 0;
   out_3547533440884859773[43] = 0;
   out_3547533440884859773[44] = 1;
   out_3547533440884859773[45] = 0;
   out_3547533440884859773[46] = 0;
   out_3547533440884859773[47] = 1;
   out_3547533440884859773[48] = 0;
   out_3547533440884859773[49] = 0;
   out_3547533440884859773[50] = 0;
   out_3547533440884859773[51] = 0;
   out_3547533440884859773[52] = 0;
   out_3547533440884859773[53] = 0;
}
void h_10(double *state, double *unused, double *out_6132536803540800019) {
   out_6132536803540800019[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_6132536803540800019[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_6132536803540800019[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_6465794306774190071) {
   out_6465794306774190071[0] = 0;
   out_6465794306774190071[1] = 9.8100000000000005*cos(state[1]);
   out_6465794306774190071[2] = 0;
   out_6465794306774190071[3] = 0;
   out_6465794306774190071[4] = -state[8];
   out_6465794306774190071[5] = state[7];
   out_6465794306774190071[6] = 0;
   out_6465794306774190071[7] = state[5];
   out_6465794306774190071[8] = -state[4];
   out_6465794306774190071[9] = 0;
   out_6465794306774190071[10] = 0;
   out_6465794306774190071[11] = 0;
   out_6465794306774190071[12] = 1;
   out_6465794306774190071[13] = 0;
   out_6465794306774190071[14] = 0;
   out_6465794306774190071[15] = 1;
   out_6465794306774190071[16] = 0;
   out_6465794306774190071[17] = 0;
   out_6465794306774190071[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_6465794306774190071[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_6465794306774190071[20] = 0;
   out_6465794306774190071[21] = state[8];
   out_6465794306774190071[22] = 0;
   out_6465794306774190071[23] = -state[6];
   out_6465794306774190071[24] = -state[5];
   out_6465794306774190071[25] = 0;
   out_6465794306774190071[26] = state[3];
   out_6465794306774190071[27] = 0;
   out_6465794306774190071[28] = 0;
   out_6465794306774190071[29] = 0;
   out_6465794306774190071[30] = 0;
   out_6465794306774190071[31] = 1;
   out_6465794306774190071[32] = 0;
   out_6465794306774190071[33] = 0;
   out_6465794306774190071[34] = 1;
   out_6465794306774190071[35] = 0;
   out_6465794306774190071[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_6465794306774190071[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_6465794306774190071[38] = 0;
   out_6465794306774190071[39] = -state[7];
   out_6465794306774190071[40] = state[6];
   out_6465794306774190071[41] = 0;
   out_6465794306774190071[42] = state[4];
   out_6465794306774190071[43] = -state[3];
   out_6465794306774190071[44] = 0;
   out_6465794306774190071[45] = 0;
   out_6465794306774190071[46] = 0;
   out_6465794306774190071[47] = 0;
   out_6465794306774190071[48] = 0;
   out_6465794306774190071[49] = 0;
   out_6465794306774190071[50] = 1;
   out_6465794306774190071[51] = 0;
   out_6465794306774190071[52] = 0;
   out_6465794306774190071[53] = 1;
}
void h_13(double *state, double *unused, double *out_1232010447160843895) {
   out_1232010447160843895[0] = state[3];
   out_1232010447160843895[1] = state[4];
   out_1232010447160843895[2] = state[5];
}
void H_13(double *state, double *unused, double *out_4112135360566703877) {
   out_4112135360566703877[0] = 0;
   out_4112135360566703877[1] = 0;
   out_4112135360566703877[2] = 0;
   out_4112135360566703877[3] = 1;
   out_4112135360566703877[4] = 0;
   out_4112135360566703877[5] = 0;
   out_4112135360566703877[6] = 0;
   out_4112135360566703877[7] = 0;
   out_4112135360566703877[8] = 0;
   out_4112135360566703877[9] = 0;
   out_4112135360566703877[10] = 0;
   out_4112135360566703877[11] = 0;
   out_4112135360566703877[12] = 0;
   out_4112135360566703877[13] = 0;
   out_4112135360566703877[14] = 0;
   out_4112135360566703877[15] = 0;
   out_4112135360566703877[16] = 0;
   out_4112135360566703877[17] = 0;
   out_4112135360566703877[18] = 0;
   out_4112135360566703877[19] = 0;
   out_4112135360566703877[20] = 0;
   out_4112135360566703877[21] = 0;
   out_4112135360566703877[22] = 1;
   out_4112135360566703877[23] = 0;
   out_4112135360566703877[24] = 0;
   out_4112135360566703877[25] = 0;
   out_4112135360566703877[26] = 0;
   out_4112135360566703877[27] = 0;
   out_4112135360566703877[28] = 0;
   out_4112135360566703877[29] = 0;
   out_4112135360566703877[30] = 0;
   out_4112135360566703877[31] = 0;
   out_4112135360566703877[32] = 0;
   out_4112135360566703877[33] = 0;
   out_4112135360566703877[34] = 0;
   out_4112135360566703877[35] = 0;
   out_4112135360566703877[36] = 0;
   out_4112135360566703877[37] = 0;
   out_4112135360566703877[38] = 0;
   out_4112135360566703877[39] = 0;
   out_4112135360566703877[40] = 0;
   out_4112135360566703877[41] = 1;
   out_4112135360566703877[42] = 0;
   out_4112135360566703877[43] = 0;
   out_4112135360566703877[44] = 0;
   out_4112135360566703877[45] = 0;
   out_4112135360566703877[46] = 0;
   out_4112135360566703877[47] = 0;
   out_4112135360566703877[48] = 0;
   out_4112135360566703877[49] = 0;
   out_4112135360566703877[50] = 0;
   out_4112135360566703877[51] = 0;
   out_4112135360566703877[52] = 0;
   out_4112135360566703877[53] = 0;
}
void h_14(double *state, double *unused, double *out_5640713208662431379) {
   out_5640713208662431379[0] = state[6];
   out_5640713208662431379[1] = state[7];
   out_5640713208662431379[2] = state[8];
}
void H_14(double *state, double *unused, double *out_464745008589487477) {
   out_464745008589487477[0] = 0;
   out_464745008589487477[1] = 0;
   out_464745008589487477[2] = 0;
   out_464745008589487477[3] = 0;
   out_464745008589487477[4] = 0;
   out_464745008589487477[5] = 0;
   out_464745008589487477[6] = 1;
   out_464745008589487477[7] = 0;
   out_464745008589487477[8] = 0;
   out_464745008589487477[9] = 0;
   out_464745008589487477[10] = 0;
   out_464745008589487477[11] = 0;
   out_464745008589487477[12] = 0;
   out_464745008589487477[13] = 0;
   out_464745008589487477[14] = 0;
   out_464745008589487477[15] = 0;
   out_464745008589487477[16] = 0;
   out_464745008589487477[17] = 0;
   out_464745008589487477[18] = 0;
   out_464745008589487477[19] = 0;
   out_464745008589487477[20] = 0;
   out_464745008589487477[21] = 0;
   out_464745008589487477[22] = 0;
   out_464745008589487477[23] = 0;
   out_464745008589487477[24] = 0;
   out_464745008589487477[25] = 1;
   out_464745008589487477[26] = 0;
   out_464745008589487477[27] = 0;
   out_464745008589487477[28] = 0;
   out_464745008589487477[29] = 0;
   out_464745008589487477[30] = 0;
   out_464745008589487477[31] = 0;
   out_464745008589487477[32] = 0;
   out_464745008589487477[33] = 0;
   out_464745008589487477[34] = 0;
   out_464745008589487477[35] = 0;
   out_464745008589487477[36] = 0;
   out_464745008589487477[37] = 0;
   out_464745008589487477[38] = 0;
   out_464745008589487477[39] = 0;
   out_464745008589487477[40] = 0;
   out_464745008589487477[41] = 0;
   out_464745008589487477[42] = 0;
   out_464745008589487477[43] = 0;
   out_464745008589487477[44] = 1;
   out_464745008589487477[45] = 0;
   out_464745008589487477[46] = 0;
   out_464745008589487477[47] = 0;
   out_464745008589487477[48] = 0;
   out_464745008589487477[49] = 0;
   out_464745008589487477[50] = 0;
   out_464745008589487477[51] = 0;
   out_464745008589487477[52] = 0;
   out_464745008589487477[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_7040239770793230850) {
  err_fun(nom_x, delta_x, out_7040239770793230850);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4517589385372299511) {
  inv_err_fun(nom_x, true_x, out_4517589385372299511);
}
void pose_H_mod_fun(double *state, double *out_224273768959047799) {
  H_mod_fun(state, out_224273768959047799);
}
void pose_f_fun(double *state, double dt, double *out_5429564435336811216) {
  f_fun(state,  dt, out_5429564435336811216);
}
void pose_F_fun(double *state, double dt, double *out_4344835214060195700) {
  F_fun(state,  dt, out_4344835214060195700);
}
void pose_h_4(double *state, double *unused, double *out_5056204636234754430) {
  h_4(state, unused, out_5056204636234754430);
}
void pose_H_4(double *state, double *unused, double *out_3547533440884859773) {
  H_4(state, unused, out_3547533440884859773);
}
void pose_h_10(double *state, double *unused, double *out_6132536803540800019) {
  h_10(state, unused, out_6132536803540800019);
}
void pose_H_10(double *state, double *unused, double *out_6465794306774190071) {
  H_10(state, unused, out_6465794306774190071);
}
void pose_h_13(double *state, double *unused, double *out_1232010447160843895) {
  h_13(state, unused, out_1232010447160843895);
}
void pose_H_13(double *state, double *unused, double *out_4112135360566703877) {
  H_13(state, unused, out_4112135360566703877);
}
void pose_h_14(double *state, double *unused, double *out_5640713208662431379) {
  h_14(state, unused, out_5640713208662431379);
}
void pose_H_14(double *state, double *unused, double *out_464745008589487477) {
  H_14(state, unused, out_464745008589487477);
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
