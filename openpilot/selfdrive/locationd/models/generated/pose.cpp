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
void err_fun(double *nom_x, double *delta_x, double *out_1534392369499749630) {
   out_1534392369499749630[0] = delta_x[0] + nom_x[0];
   out_1534392369499749630[1] = delta_x[1] + nom_x[1];
   out_1534392369499749630[2] = delta_x[2] + nom_x[2];
   out_1534392369499749630[3] = delta_x[3] + nom_x[3];
   out_1534392369499749630[4] = delta_x[4] + nom_x[4];
   out_1534392369499749630[5] = delta_x[5] + nom_x[5];
   out_1534392369499749630[6] = delta_x[6] + nom_x[6];
   out_1534392369499749630[7] = delta_x[7] + nom_x[7];
   out_1534392369499749630[8] = delta_x[8] + nom_x[8];
   out_1534392369499749630[9] = delta_x[9] + nom_x[9];
   out_1534392369499749630[10] = delta_x[10] + nom_x[10];
   out_1534392369499749630[11] = delta_x[11] + nom_x[11];
   out_1534392369499749630[12] = delta_x[12] + nom_x[12];
   out_1534392369499749630[13] = delta_x[13] + nom_x[13];
   out_1534392369499749630[14] = delta_x[14] + nom_x[14];
   out_1534392369499749630[15] = delta_x[15] + nom_x[15];
   out_1534392369499749630[16] = delta_x[16] + nom_x[16];
   out_1534392369499749630[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6319865480001138878) {
   out_6319865480001138878[0] = -nom_x[0] + true_x[0];
   out_6319865480001138878[1] = -nom_x[1] + true_x[1];
   out_6319865480001138878[2] = -nom_x[2] + true_x[2];
   out_6319865480001138878[3] = -nom_x[3] + true_x[3];
   out_6319865480001138878[4] = -nom_x[4] + true_x[4];
   out_6319865480001138878[5] = -nom_x[5] + true_x[5];
   out_6319865480001138878[6] = -nom_x[6] + true_x[6];
   out_6319865480001138878[7] = -nom_x[7] + true_x[7];
   out_6319865480001138878[8] = -nom_x[8] + true_x[8];
   out_6319865480001138878[9] = -nom_x[9] + true_x[9];
   out_6319865480001138878[10] = -nom_x[10] + true_x[10];
   out_6319865480001138878[11] = -nom_x[11] + true_x[11];
   out_6319865480001138878[12] = -nom_x[12] + true_x[12];
   out_6319865480001138878[13] = -nom_x[13] + true_x[13];
   out_6319865480001138878[14] = -nom_x[14] + true_x[14];
   out_6319865480001138878[15] = -nom_x[15] + true_x[15];
   out_6319865480001138878[16] = -nom_x[16] + true_x[16];
   out_6319865480001138878[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_3914691251928350058) {
   out_3914691251928350058[0] = 1.0;
   out_3914691251928350058[1] = 0.0;
   out_3914691251928350058[2] = 0.0;
   out_3914691251928350058[3] = 0.0;
   out_3914691251928350058[4] = 0.0;
   out_3914691251928350058[5] = 0.0;
   out_3914691251928350058[6] = 0.0;
   out_3914691251928350058[7] = 0.0;
   out_3914691251928350058[8] = 0.0;
   out_3914691251928350058[9] = 0.0;
   out_3914691251928350058[10] = 0.0;
   out_3914691251928350058[11] = 0.0;
   out_3914691251928350058[12] = 0.0;
   out_3914691251928350058[13] = 0.0;
   out_3914691251928350058[14] = 0.0;
   out_3914691251928350058[15] = 0.0;
   out_3914691251928350058[16] = 0.0;
   out_3914691251928350058[17] = 0.0;
   out_3914691251928350058[18] = 0.0;
   out_3914691251928350058[19] = 1.0;
   out_3914691251928350058[20] = 0.0;
   out_3914691251928350058[21] = 0.0;
   out_3914691251928350058[22] = 0.0;
   out_3914691251928350058[23] = 0.0;
   out_3914691251928350058[24] = 0.0;
   out_3914691251928350058[25] = 0.0;
   out_3914691251928350058[26] = 0.0;
   out_3914691251928350058[27] = 0.0;
   out_3914691251928350058[28] = 0.0;
   out_3914691251928350058[29] = 0.0;
   out_3914691251928350058[30] = 0.0;
   out_3914691251928350058[31] = 0.0;
   out_3914691251928350058[32] = 0.0;
   out_3914691251928350058[33] = 0.0;
   out_3914691251928350058[34] = 0.0;
   out_3914691251928350058[35] = 0.0;
   out_3914691251928350058[36] = 0.0;
   out_3914691251928350058[37] = 0.0;
   out_3914691251928350058[38] = 1.0;
   out_3914691251928350058[39] = 0.0;
   out_3914691251928350058[40] = 0.0;
   out_3914691251928350058[41] = 0.0;
   out_3914691251928350058[42] = 0.0;
   out_3914691251928350058[43] = 0.0;
   out_3914691251928350058[44] = 0.0;
   out_3914691251928350058[45] = 0.0;
   out_3914691251928350058[46] = 0.0;
   out_3914691251928350058[47] = 0.0;
   out_3914691251928350058[48] = 0.0;
   out_3914691251928350058[49] = 0.0;
   out_3914691251928350058[50] = 0.0;
   out_3914691251928350058[51] = 0.0;
   out_3914691251928350058[52] = 0.0;
   out_3914691251928350058[53] = 0.0;
   out_3914691251928350058[54] = 0.0;
   out_3914691251928350058[55] = 0.0;
   out_3914691251928350058[56] = 0.0;
   out_3914691251928350058[57] = 1.0;
   out_3914691251928350058[58] = 0.0;
   out_3914691251928350058[59] = 0.0;
   out_3914691251928350058[60] = 0.0;
   out_3914691251928350058[61] = 0.0;
   out_3914691251928350058[62] = 0.0;
   out_3914691251928350058[63] = 0.0;
   out_3914691251928350058[64] = 0.0;
   out_3914691251928350058[65] = 0.0;
   out_3914691251928350058[66] = 0.0;
   out_3914691251928350058[67] = 0.0;
   out_3914691251928350058[68] = 0.0;
   out_3914691251928350058[69] = 0.0;
   out_3914691251928350058[70] = 0.0;
   out_3914691251928350058[71] = 0.0;
   out_3914691251928350058[72] = 0.0;
   out_3914691251928350058[73] = 0.0;
   out_3914691251928350058[74] = 0.0;
   out_3914691251928350058[75] = 0.0;
   out_3914691251928350058[76] = 1.0;
   out_3914691251928350058[77] = 0.0;
   out_3914691251928350058[78] = 0.0;
   out_3914691251928350058[79] = 0.0;
   out_3914691251928350058[80] = 0.0;
   out_3914691251928350058[81] = 0.0;
   out_3914691251928350058[82] = 0.0;
   out_3914691251928350058[83] = 0.0;
   out_3914691251928350058[84] = 0.0;
   out_3914691251928350058[85] = 0.0;
   out_3914691251928350058[86] = 0.0;
   out_3914691251928350058[87] = 0.0;
   out_3914691251928350058[88] = 0.0;
   out_3914691251928350058[89] = 0.0;
   out_3914691251928350058[90] = 0.0;
   out_3914691251928350058[91] = 0.0;
   out_3914691251928350058[92] = 0.0;
   out_3914691251928350058[93] = 0.0;
   out_3914691251928350058[94] = 0.0;
   out_3914691251928350058[95] = 1.0;
   out_3914691251928350058[96] = 0.0;
   out_3914691251928350058[97] = 0.0;
   out_3914691251928350058[98] = 0.0;
   out_3914691251928350058[99] = 0.0;
   out_3914691251928350058[100] = 0.0;
   out_3914691251928350058[101] = 0.0;
   out_3914691251928350058[102] = 0.0;
   out_3914691251928350058[103] = 0.0;
   out_3914691251928350058[104] = 0.0;
   out_3914691251928350058[105] = 0.0;
   out_3914691251928350058[106] = 0.0;
   out_3914691251928350058[107] = 0.0;
   out_3914691251928350058[108] = 0.0;
   out_3914691251928350058[109] = 0.0;
   out_3914691251928350058[110] = 0.0;
   out_3914691251928350058[111] = 0.0;
   out_3914691251928350058[112] = 0.0;
   out_3914691251928350058[113] = 0.0;
   out_3914691251928350058[114] = 1.0;
   out_3914691251928350058[115] = 0.0;
   out_3914691251928350058[116] = 0.0;
   out_3914691251928350058[117] = 0.0;
   out_3914691251928350058[118] = 0.0;
   out_3914691251928350058[119] = 0.0;
   out_3914691251928350058[120] = 0.0;
   out_3914691251928350058[121] = 0.0;
   out_3914691251928350058[122] = 0.0;
   out_3914691251928350058[123] = 0.0;
   out_3914691251928350058[124] = 0.0;
   out_3914691251928350058[125] = 0.0;
   out_3914691251928350058[126] = 0.0;
   out_3914691251928350058[127] = 0.0;
   out_3914691251928350058[128] = 0.0;
   out_3914691251928350058[129] = 0.0;
   out_3914691251928350058[130] = 0.0;
   out_3914691251928350058[131] = 0.0;
   out_3914691251928350058[132] = 0.0;
   out_3914691251928350058[133] = 1.0;
   out_3914691251928350058[134] = 0.0;
   out_3914691251928350058[135] = 0.0;
   out_3914691251928350058[136] = 0.0;
   out_3914691251928350058[137] = 0.0;
   out_3914691251928350058[138] = 0.0;
   out_3914691251928350058[139] = 0.0;
   out_3914691251928350058[140] = 0.0;
   out_3914691251928350058[141] = 0.0;
   out_3914691251928350058[142] = 0.0;
   out_3914691251928350058[143] = 0.0;
   out_3914691251928350058[144] = 0.0;
   out_3914691251928350058[145] = 0.0;
   out_3914691251928350058[146] = 0.0;
   out_3914691251928350058[147] = 0.0;
   out_3914691251928350058[148] = 0.0;
   out_3914691251928350058[149] = 0.0;
   out_3914691251928350058[150] = 0.0;
   out_3914691251928350058[151] = 0.0;
   out_3914691251928350058[152] = 1.0;
   out_3914691251928350058[153] = 0.0;
   out_3914691251928350058[154] = 0.0;
   out_3914691251928350058[155] = 0.0;
   out_3914691251928350058[156] = 0.0;
   out_3914691251928350058[157] = 0.0;
   out_3914691251928350058[158] = 0.0;
   out_3914691251928350058[159] = 0.0;
   out_3914691251928350058[160] = 0.0;
   out_3914691251928350058[161] = 0.0;
   out_3914691251928350058[162] = 0.0;
   out_3914691251928350058[163] = 0.0;
   out_3914691251928350058[164] = 0.0;
   out_3914691251928350058[165] = 0.0;
   out_3914691251928350058[166] = 0.0;
   out_3914691251928350058[167] = 0.0;
   out_3914691251928350058[168] = 0.0;
   out_3914691251928350058[169] = 0.0;
   out_3914691251928350058[170] = 0.0;
   out_3914691251928350058[171] = 1.0;
   out_3914691251928350058[172] = 0.0;
   out_3914691251928350058[173] = 0.0;
   out_3914691251928350058[174] = 0.0;
   out_3914691251928350058[175] = 0.0;
   out_3914691251928350058[176] = 0.0;
   out_3914691251928350058[177] = 0.0;
   out_3914691251928350058[178] = 0.0;
   out_3914691251928350058[179] = 0.0;
   out_3914691251928350058[180] = 0.0;
   out_3914691251928350058[181] = 0.0;
   out_3914691251928350058[182] = 0.0;
   out_3914691251928350058[183] = 0.0;
   out_3914691251928350058[184] = 0.0;
   out_3914691251928350058[185] = 0.0;
   out_3914691251928350058[186] = 0.0;
   out_3914691251928350058[187] = 0.0;
   out_3914691251928350058[188] = 0.0;
   out_3914691251928350058[189] = 0.0;
   out_3914691251928350058[190] = 1.0;
   out_3914691251928350058[191] = 0.0;
   out_3914691251928350058[192] = 0.0;
   out_3914691251928350058[193] = 0.0;
   out_3914691251928350058[194] = 0.0;
   out_3914691251928350058[195] = 0.0;
   out_3914691251928350058[196] = 0.0;
   out_3914691251928350058[197] = 0.0;
   out_3914691251928350058[198] = 0.0;
   out_3914691251928350058[199] = 0.0;
   out_3914691251928350058[200] = 0.0;
   out_3914691251928350058[201] = 0.0;
   out_3914691251928350058[202] = 0.0;
   out_3914691251928350058[203] = 0.0;
   out_3914691251928350058[204] = 0.0;
   out_3914691251928350058[205] = 0.0;
   out_3914691251928350058[206] = 0.0;
   out_3914691251928350058[207] = 0.0;
   out_3914691251928350058[208] = 0.0;
   out_3914691251928350058[209] = 1.0;
   out_3914691251928350058[210] = 0.0;
   out_3914691251928350058[211] = 0.0;
   out_3914691251928350058[212] = 0.0;
   out_3914691251928350058[213] = 0.0;
   out_3914691251928350058[214] = 0.0;
   out_3914691251928350058[215] = 0.0;
   out_3914691251928350058[216] = 0.0;
   out_3914691251928350058[217] = 0.0;
   out_3914691251928350058[218] = 0.0;
   out_3914691251928350058[219] = 0.0;
   out_3914691251928350058[220] = 0.0;
   out_3914691251928350058[221] = 0.0;
   out_3914691251928350058[222] = 0.0;
   out_3914691251928350058[223] = 0.0;
   out_3914691251928350058[224] = 0.0;
   out_3914691251928350058[225] = 0.0;
   out_3914691251928350058[226] = 0.0;
   out_3914691251928350058[227] = 0.0;
   out_3914691251928350058[228] = 1.0;
   out_3914691251928350058[229] = 0.0;
   out_3914691251928350058[230] = 0.0;
   out_3914691251928350058[231] = 0.0;
   out_3914691251928350058[232] = 0.0;
   out_3914691251928350058[233] = 0.0;
   out_3914691251928350058[234] = 0.0;
   out_3914691251928350058[235] = 0.0;
   out_3914691251928350058[236] = 0.0;
   out_3914691251928350058[237] = 0.0;
   out_3914691251928350058[238] = 0.0;
   out_3914691251928350058[239] = 0.0;
   out_3914691251928350058[240] = 0.0;
   out_3914691251928350058[241] = 0.0;
   out_3914691251928350058[242] = 0.0;
   out_3914691251928350058[243] = 0.0;
   out_3914691251928350058[244] = 0.0;
   out_3914691251928350058[245] = 0.0;
   out_3914691251928350058[246] = 0.0;
   out_3914691251928350058[247] = 1.0;
   out_3914691251928350058[248] = 0.0;
   out_3914691251928350058[249] = 0.0;
   out_3914691251928350058[250] = 0.0;
   out_3914691251928350058[251] = 0.0;
   out_3914691251928350058[252] = 0.0;
   out_3914691251928350058[253] = 0.0;
   out_3914691251928350058[254] = 0.0;
   out_3914691251928350058[255] = 0.0;
   out_3914691251928350058[256] = 0.0;
   out_3914691251928350058[257] = 0.0;
   out_3914691251928350058[258] = 0.0;
   out_3914691251928350058[259] = 0.0;
   out_3914691251928350058[260] = 0.0;
   out_3914691251928350058[261] = 0.0;
   out_3914691251928350058[262] = 0.0;
   out_3914691251928350058[263] = 0.0;
   out_3914691251928350058[264] = 0.0;
   out_3914691251928350058[265] = 0.0;
   out_3914691251928350058[266] = 1.0;
   out_3914691251928350058[267] = 0.0;
   out_3914691251928350058[268] = 0.0;
   out_3914691251928350058[269] = 0.0;
   out_3914691251928350058[270] = 0.0;
   out_3914691251928350058[271] = 0.0;
   out_3914691251928350058[272] = 0.0;
   out_3914691251928350058[273] = 0.0;
   out_3914691251928350058[274] = 0.0;
   out_3914691251928350058[275] = 0.0;
   out_3914691251928350058[276] = 0.0;
   out_3914691251928350058[277] = 0.0;
   out_3914691251928350058[278] = 0.0;
   out_3914691251928350058[279] = 0.0;
   out_3914691251928350058[280] = 0.0;
   out_3914691251928350058[281] = 0.0;
   out_3914691251928350058[282] = 0.0;
   out_3914691251928350058[283] = 0.0;
   out_3914691251928350058[284] = 0.0;
   out_3914691251928350058[285] = 1.0;
   out_3914691251928350058[286] = 0.0;
   out_3914691251928350058[287] = 0.0;
   out_3914691251928350058[288] = 0.0;
   out_3914691251928350058[289] = 0.0;
   out_3914691251928350058[290] = 0.0;
   out_3914691251928350058[291] = 0.0;
   out_3914691251928350058[292] = 0.0;
   out_3914691251928350058[293] = 0.0;
   out_3914691251928350058[294] = 0.0;
   out_3914691251928350058[295] = 0.0;
   out_3914691251928350058[296] = 0.0;
   out_3914691251928350058[297] = 0.0;
   out_3914691251928350058[298] = 0.0;
   out_3914691251928350058[299] = 0.0;
   out_3914691251928350058[300] = 0.0;
   out_3914691251928350058[301] = 0.0;
   out_3914691251928350058[302] = 0.0;
   out_3914691251928350058[303] = 0.0;
   out_3914691251928350058[304] = 1.0;
   out_3914691251928350058[305] = 0.0;
   out_3914691251928350058[306] = 0.0;
   out_3914691251928350058[307] = 0.0;
   out_3914691251928350058[308] = 0.0;
   out_3914691251928350058[309] = 0.0;
   out_3914691251928350058[310] = 0.0;
   out_3914691251928350058[311] = 0.0;
   out_3914691251928350058[312] = 0.0;
   out_3914691251928350058[313] = 0.0;
   out_3914691251928350058[314] = 0.0;
   out_3914691251928350058[315] = 0.0;
   out_3914691251928350058[316] = 0.0;
   out_3914691251928350058[317] = 0.0;
   out_3914691251928350058[318] = 0.0;
   out_3914691251928350058[319] = 0.0;
   out_3914691251928350058[320] = 0.0;
   out_3914691251928350058[321] = 0.0;
   out_3914691251928350058[322] = 0.0;
   out_3914691251928350058[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_5779885195730678506) {
   out_5779885195730678506[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_5779885195730678506[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_5779885195730678506[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_5779885195730678506[3] = dt*state[12] + state[3];
   out_5779885195730678506[4] = dt*state[13] + state[4];
   out_5779885195730678506[5] = dt*state[14] + state[5];
   out_5779885195730678506[6] = state[6];
   out_5779885195730678506[7] = state[7];
   out_5779885195730678506[8] = state[8];
   out_5779885195730678506[9] = state[9];
   out_5779885195730678506[10] = state[10];
   out_5779885195730678506[11] = state[11];
   out_5779885195730678506[12] = state[12];
   out_5779885195730678506[13] = state[13];
   out_5779885195730678506[14] = state[14];
   out_5779885195730678506[15] = state[15];
   out_5779885195730678506[16] = state[16];
   out_5779885195730678506[17] = state[17];
}
void F_fun(double *state, double dt, double *out_6990928201344126529) {
   out_6990928201344126529[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6990928201344126529[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6990928201344126529[2] = 0;
   out_6990928201344126529[3] = 0;
   out_6990928201344126529[4] = 0;
   out_6990928201344126529[5] = 0;
   out_6990928201344126529[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6990928201344126529[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6990928201344126529[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6990928201344126529[9] = 0;
   out_6990928201344126529[10] = 0;
   out_6990928201344126529[11] = 0;
   out_6990928201344126529[12] = 0;
   out_6990928201344126529[13] = 0;
   out_6990928201344126529[14] = 0;
   out_6990928201344126529[15] = 0;
   out_6990928201344126529[16] = 0;
   out_6990928201344126529[17] = 0;
   out_6990928201344126529[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6990928201344126529[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6990928201344126529[20] = 0;
   out_6990928201344126529[21] = 0;
   out_6990928201344126529[22] = 0;
   out_6990928201344126529[23] = 0;
   out_6990928201344126529[24] = 0;
   out_6990928201344126529[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6990928201344126529[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6990928201344126529[27] = 0;
   out_6990928201344126529[28] = 0;
   out_6990928201344126529[29] = 0;
   out_6990928201344126529[30] = 0;
   out_6990928201344126529[31] = 0;
   out_6990928201344126529[32] = 0;
   out_6990928201344126529[33] = 0;
   out_6990928201344126529[34] = 0;
   out_6990928201344126529[35] = 0;
   out_6990928201344126529[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6990928201344126529[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6990928201344126529[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6990928201344126529[39] = 0;
   out_6990928201344126529[40] = 0;
   out_6990928201344126529[41] = 0;
   out_6990928201344126529[42] = 0;
   out_6990928201344126529[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6990928201344126529[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6990928201344126529[45] = 0;
   out_6990928201344126529[46] = 0;
   out_6990928201344126529[47] = 0;
   out_6990928201344126529[48] = 0;
   out_6990928201344126529[49] = 0;
   out_6990928201344126529[50] = 0;
   out_6990928201344126529[51] = 0;
   out_6990928201344126529[52] = 0;
   out_6990928201344126529[53] = 0;
   out_6990928201344126529[54] = 0;
   out_6990928201344126529[55] = 0;
   out_6990928201344126529[56] = 0;
   out_6990928201344126529[57] = 1;
   out_6990928201344126529[58] = 0;
   out_6990928201344126529[59] = 0;
   out_6990928201344126529[60] = 0;
   out_6990928201344126529[61] = 0;
   out_6990928201344126529[62] = 0;
   out_6990928201344126529[63] = 0;
   out_6990928201344126529[64] = 0;
   out_6990928201344126529[65] = 0;
   out_6990928201344126529[66] = dt;
   out_6990928201344126529[67] = 0;
   out_6990928201344126529[68] = 0;
   out_6990928201344126529[69] = 0;
   out_6990928201344126529[70] = 0;
   out_6990928201344126529[71] = 0;
   out_6990928201344126529[72] = 0;
   out_6990928201344126529[73] = 0;
   out_6990928201344126529[74] = 0;
   out_6990928201344126529[75] = 0;
   out_6990928201344126529[76] = 1;
   out_6990928201344126529[77] = 0;
   out_6990928201344126529[78] = 0;
   out_6990928201344126529[79] = 0;
   out_6990928201344126529[80] = 0;
   out_6990928201344126529[81] = 0;
   out_6990928201344126529[82] = 0;
   out_6990928201344126529[83] = 0;
   out_6990928201344126529[84] = 0;
   out_6990928201344126529[85] = dt;
   out_6990928201344126529[86] = 0;
   out_6990928201344126529[87] = 0;
   out_6990928201344126529[88] = 0;
   out_6990928201344126529[89] = 0;
   out_6990928201344126529[90] = 0;
   out_6990928201344126529[91] = 0;
   out_6990928201344126529[92] = 0;
   out_6990928201344126529[93] = 0;
   out_6990928201344126529[94] = 0;
   out_6990928201344126529[95] = 1;
   out_6990928201344126529[96] = 0;
   out_6990928201344126529[97] = 0;
   out_6990928201344126529[98] = 0;
   out_6990928201344126529[99] = 0;
   out_6990928201344126529[100] = 0;
   out_6990928201344126529[101] = 0;
   out_6990928201344126529[102] = 0;
   out_6990928201344126529[103] = 0;
   out_6990928201344126529[104] = dt;
   out_6990928201344126529[105] = 0;
   out_6990928201344126529[106] = 0;
   out_6990928201344126529[107] = 0;
   out_6990928201344126529[108] = 0;
   out_6990928201344126529[109] = 0;
   out_6990928201344126529[110] = 0;
   out_6990928201344126529[111] = 0;
   out_6990928201344126529[112] = 0;
   out_6990928201344126529[113] = 0;
   out_6990928201344126529[114] = 1;
   out_6990928201344126529[115] = 0;
   out_6990928201344126529[116] = 0;
   out_6990928201344126529[117] = 0;
   out_6990928201344126529[118] = 0;
   out_6990928201344126529[119] = 0;
   out_6990928201344126529[120] = 0;
   out_6990928201344126529[121] = 0;
   out_6990928201344126529[122] = 0;
   out_6990928201344126529[123] = 0;
   out_6990928201344126529[124] = 0;
   out_6990928201344126529[125] = 0;
   out_6990928201344126529[126] = 0;
   out_6990928201344126529[127] = 0;
   out_6990928201344126529[128] = 0;
   out_6990928201344126529[129] = 0;
   out_6990928201344126529[130] = 0;
   out_6990928201344126529[131] = 0;
   out_6990928201344126529[132] = 0;
   out_6990928201344126529[133] = 1;
   out_6990928201344126529[134] = 0;
   out_6990928201344126529[135] = 0;
   out_6990928201344126529[136] = 0;
   out_6990928201344126529[137] = 0;
   out_6990928201344126529[138] = 0;
   out_6990928201344126529[139] = 0;
   out_6990928201344126529[140] = 0;
   out_6990928201344126529[141] = 0;
   out_6990928201344126529[142] = 0;
   out_6990928201344126529[143] = 0;
   out_6990928201344126529[144] = 0;
   out_6990928201344126529[145] = 0;
   out_6990928201344126529[146] = 0;
   out_6990928201344126529[147] = 0;
   out_6990928201344126529[148] = 0;
   out_6990928201344126529[149] = 0;
   out_6990928201344126529[150] = 0;
   out_6990928201344126529[151] = 0;
   out_6990928201344126529[152] = 1;
   out_6990928201344126529[153] = 0;
   out_6990928201344126529[154] = 0;
   out_6990928201344126529[155] = 0;
   out_6990928201344126529[156] = 0;
   out_6990928201344126529[157] = 0;
   out_6990928201344126529[158] = 0;
   out_6990928201344126529[159] = 0;
   out_6990928201344126529[160] = 0;
   out_6990928201344126529[161] = 0;
   out_6990928201344126529[162] = 0;
   out_6990928201344126529[163] = 0;
   out_6990928201344126529[164] = 0;
   out_6990928201344126529[165] = 0;
   out_6990928201344126529[166] = 0;
   out_6990928201344126529[167] = 0;
   out_6990928201344126529[168] = 0;
   out_6990928201344126529[169] = 0;
   out_6990928201344126529[170] = 0;
   out_6990928201344126529[171] = 1;
   out_6990928201344126529[172] = 0;
   out_6990928201344126529[173] = 0;
   out_6990928201344126529[174] = 0;
   out_6990928201344126529[175] = 0;
   out_6990928201344126529[176] = 0;
   out_6990928201344126529[177] = 0;
   out_6990928201344126529[178] = 0;
   out_6990928201344126529[179] = 0;
   out_6990928201344126529[180] = 0;
   out_6990928201344126529[181] = 0;
   out_6990928201344126529[182] = 0;
   out_6990928201344126529[183] = 0;
   out_6990928201344126529[184] = 0;
   out_6990928201344126529[185] = 0;
   out_6990928201344126529[186] = 0;
   out_6990928201344126529[187] = 0;
   out_6990928201344126529[188] = 0;
   out_6990928201344126529[189] = 0;
   out_6990928201344126529[190] = 1;
   out_6990928201344126529[191] = 0;
   out_6990928201344126529[192] = 0;
   out_6990928201344126529[193] = 0;
   out_6990928201344126529[194] = 0;
   out_6990928201344126529[195] = 0;
   out_6990928201344126529[196] = 0;
   out_6990928201344126529[197] = 0;
   out_6990928201344126529[198] = 0;
   out_6990928201344126529[199] = 0;
   out_6990928201344126529[200] = 0;
   out_6990928201344126529[201] = 0;
   out_6990928201344126529[202] = 0;
   out_6990928201344126529[203] = 0;
   out_6990928201344126529[204] = 0;
   out_6990928201344126529[205] = 0;
   out_6990928201344126529[206] = 0;
   out_6990928201344126529[207] = 0;
   out_6990928201344126529[208] = 0;
   out_6990928201344126529[209] = 1;
   out_6990928201344126529[210] = 0;
   out_6990928201344126529[211] = 0;
   out_6990928201344126529[212] = 0;
   out_6990928201344126529[213] = 0;
   out_6990928201344126529[214] = 0;
   out_6990928201344126529[215] = 0;
   out_6990928201344126529[216] = 0;
   out_6990928201344126529[217] = 0;
   out_6990928201344126529[218] = 0;
   out_6990928201344126529[219] = 0;
   out_6990928201344126529[220] = 0;
   out_6990928201344126529[221] = 0;
   out_6990928201344126529[222] = 0;
   out_6990928201344126529[223] = 0;
   out_6990928201344126529[224] = 0;
   out_6990928201344126529[225] = 0;
   out_6990928201344126529[226] = 0;
   out_6990928201344126529[227] = 0;
   out_6990928201344126529[228] = 1;
   out_6990928201344126529[229] = 0;
   out_6990928201344126529[230] = 0;
   out_6990928201344126529[231] = 0;
   out_6990928201344126529[232] = 0;
   out_6990928201344126529[233] = 0;
   out_6990928201344126529[234] = 0;
   out_6990928201344126529[235] = 0;
   out_6990928201344126529[236] = 0;
   out_6990928201344126529[237] = 0;
   out_6990928201344126529[238] = 0;
   out_6990928201344126529[239] = 0;
   out_6990928201344126529[240] = 0;
   out_6990928201344126529[241] = 0;
   out_6990928201344126529[242] = 0;
   out_6990928201344126529[243] = 0;
   out_6990928201344126529[244] = 0;
   out_6990928201344126529[245] = 0;
   out_6990928201344126529[246] = 0;
   out_6990928201344126529[247] = 1;
   out_6990928201344126529[248] = 0;
   out_6990928201344126529[249] = 0;
   out_6990928201344126529[250] = 0;
   out_6990928201344126529[251] = 0;
   out_6990928201344126529[252] = 0;
   out_6990928201344126529[253] = 0;
   out_6990928201344126529[254] = 0;
   out_6990928201344126529[255] = 0;
   out_6990928201344126529[256] = 0;
   out_6990928201344126529[257] = 0;
   out_6990928201344126529[258] = 0;
   out_6990928201344126529[259] = 0;
   out_6990928201344126529[260] = 0;
   out_6990928201344126529[261] = 0;
   out_6990928201344126529[262] = 0;
   out_6990928201344126529[263] = 0;
   out_6990928201344126529[264] = 0;
   out_6990928201344126529[265] = 0;
   out_6990928201344126529[266] = 1;
   out_6990928201344126529[267] = 0;
   out_6990928201344126529[268] = 0;
   out_6990928201344126529[269] = 0;
   out_6990928201344126529[270] = 0;
   out_6990928201344126529[271] = 0;
   out_6990928201344126529[272] = 0;
   out_6990928201344126529[273] = 0;
   out_6990928201344126529[274] = 0;
   out_6990928201344126529[275] = 0;
   out_6990928201344126529[276] = 0;
   out_6990928201344126529[277] = 0;
   out_6990928201344126529[278] = 0;
   out_6990928201344126529[279] = 0;
   out_6990928201344126529[280] = 0;
   out_6990928201344126529[281] = 0;
   out_6990928201344126529[282] = 0;
   out_6990928201344126529[283] = 0;
   out_6990928201344126529[284] = 0;
   out_6990928201344126529[285] = 1;
   out_6990928201344126529[286] = 0;
   out_6990928201344126529[287] = 0;
   out_6990928201344126529[288] = 0;
   out_6990928201344126529[289] = 0;
   out_6990928201344126529[290] = 0;
   out_6990928201344126529[291] = 0;
   out_6990928201344126529[292] = 0;
   out_6990928201344126529[293] = 0;
   out_6990928201344126529[294] = 0;
   out_6990928201344126529[295] = 0;
   out_6990928201344126529[296] = 0;
   out_6990928201344126529[297] = 0;
   out_6990928201344126529[298] = 0;
   out_6990928201344126529[299] = 0;
   out_6990928201344126529[300] = 0;
   out_6990928201344126529[301] = 0;
   out_6990928201344126529[302] = 0;
   out_6990928201344126529[303] = 0;
   out_6990928201344126529[304] = 1;
   out_6990928201344126529[305] = 0;
   out_6990928201344126529[306] = 0;
   out_6990928201344126529[307] = 0;
   out_6990928201344126529[308] = 0;
   out_6990928201344126529[309] = 0;
   out_6990928201344126529[310] = 0;
   out_6990928201344126529[311] = 0;
   out_6990928201344126529[312] = 0;
   out_6990928201344126529[313] = 0;
   out_6990928201344126529[314] = 0;
   out_6990928201344126529[315] = 0;
   out_6990928201344126529[316] = 0;
   out_6990928201344126529[317] = 0;
   out_6990928201344126529[318] = 0;
   out_6990928201344126529[319] = 0;
   out_6990928201344126529[320] = 0;
   out_6990928201344126529[321] = 0;
   out_6990928201344126529[322] = 0;
   out_6990928201344126529[323] = 1;
}
void h_4(double *state, double *unused, double *out_9034336687541093152) {
   out_9034336687541093152[0] = state[6] + state[9];
   out_9034336687541093152[1] = state[7] + state[10];
   out_9034336687541093152[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_4668852253983062665) {
   out_4668852253983062665[0] = 0;
   out_4668852253983062665[1] = 0;
   out_4668852253983062665[2] = 0;
   out_4668852253983062665[3] = 0;
   out_4668852253983062665[4] = 0;
   out_4668852253983062665[5] = 0;
   out_4668852253983062665[6] = 1;
   out_4668852253983062665[7] = 0;
   out_4668852253983062665[8] = 0;
   out_4668852253983062665[9] = 1;
   out_4668852253983062665[10] = 0;
   out_4668852253983062665[11] = 0;
   out_4668852253983062665[12] = 0;
   out_4668852253983062665[13] = 0;
   out_4668852253983062665[14] = 0;
   out_4668852253983062665[15] = 0;
   out_4668852253983062665[16] = 0;
   out_4668852253983062665[17] = 0;
   out_4668852253983062665[18] = 0;
   out_4668852253983062665[19] = 0;
   out_4668852253983062665[20] = 0;
   out_4668852253983062665[21] = 0;
   out_4668852253983062665[22] = 0;
   out_4668852253983062665[23] = 0;
   out_4668852253983062665[24] = 0;
   out_4668852253983062665[25] = 1;
   out_4668852253983062665[26] = 0;
   out_4668852253983062665[27] = 0;
   out_4668852253983062665[28] = 1;
   out_4668852253983062665[29] = 0;
   out_4668852253983062665[30] = 0;
   out_4668852253983062665[31] = 0;
   out_4668852253983062665[32] = 0;
   out_4668852253983062665[33] = 0;
   out_4668852253983062665[34] = 0;
   out_4668852253983062665[35] = 0;
   out_4668852253983062665[36] = 0;
   out_4668852253983062665[37] = 0;
   out_4668852253983062665[38] = 0;
   out_4668852253983062665[39] = 0;
   out_4668852253983062665[40] = 0;
   out_4668852253983062665[41] = 0;
   out_4668852253983062665[42] = 0;
   out_4668852253983062665[43] = 0;
   out_4668852253983062665[44] = 1;
   out_4668852253983062665[45] = 0;
   out_4668852253983062665[46] = 0;
   out_4668852253983062665[47] = 1;
   out_4668852253983062665[48] = 0;
   out_4668852253983062665[49] = 0;
   out_4668852253983062665[50] = 0;
   out_4668852253983062665[51] = 0;
   out_4668852253983062665[52] = 0;
   out_4668852253983062665[53] = 0;
}
void h_10(double *state, double *unused, double *out_8282637857160674816) {
   out_8282637857160674816[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_8282637857160674816[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_8282637857160674816[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_1936797985805380995) {
   out_1936797985805380995[0] = 0;
   out_1936797985805380995[1] = 9.8100000000000005*cos(state[1]);
   out_1936797985805380995[2] = 0;
   out_1936797985805380995[3] = 0;
   out_1936797985805380995[4] = -state[8];
   out_1936797985805380995[5] = state[7];
   out_1936797985805380995[6] = 0;
   out_1936797985805380995[7] = state[5];
   out_1936797985805380995[8] = -state[4];
   out_1936797985805380995[9] = 0;
   out_1936797985805380995[10] = 0;
   out_1936797985805380995[11] = 0;
   out_1936797985805380995[12] = 1;
   out_1936797985805380995[13] = 0;
   out_1936797985805380995[14] = 0;
   out_1936797985805380995[15] = 1;
   out_1936797985805380995[16] = 0;
   out_1936797985805380995[17] = 0;
   out_1936797985805380995[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_1936797985805380995[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_1936797985805380995[20] = 0;
   out_1936797985805380995[21] = state[8];
   out_1936797985805380995[22] = 0;
   out_1936797985805380995[23] = -state[6];
   out_1936797985805380995[24] = -state[5];
   out_1936797985805380995[25] = 0;
   out_1936797985805380995[26] = state[3];
   out_1936797985805380995[27] = 0;
   out_1936797985805380995[28] = 0;
   out_1936797985805380995[29] = 0;
   out_1936797985805380995[30] = 0;
   out_1936797985805380995[31] = 1;
   out_1936797985805380995[32] = 0;
   out_1936797985805380995[33] = 0;
   out_1936797985805380995[34] = 1;
   out_1936797985805380995[35] = 0;
   out_1936797985805380995[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_1936797985805380995[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_1936797985805380995[38] = 0;
   out_1936797985805380995[39] = -state[7];
   out_1936797985805380995[40] = state[6];
   out_1936797985805380995[41] = 0;
   out_1936797985805380995[42] = state[4];
   out_1936797985805380995[43] = -state[3];
   out_1936797985805380995[44] = 0;
   out_1936797985805380995[45] = 0;
   out_1936797985805380995[46] = 0;
   out_1936797985805380995[47] = 0;
   out_1936797985805380995[48] = 0;
   out_1936797985805380995[49] = 0;
   out_1936797985805380995[50] = 1;
   out_1936797985805380995[51] = 0;
   out_1936797985805380995[52] = 0;
   out_1936797985805380995[53] = 1;
}
void h_13(double *state, double *unused, double *out_2997792093031496190) {
   out_2997792093031496190[0] = state[3];
   out_2997792093031496190[1] = state[4];
   out_2997792093031496190[2] = state[5];
}
void H_13(double *state, double *unused, double *out_6167260611409788022) {
   out_6167260611409788022[0] = 0;
   out_6167260611409788022[1] = 0;
   out_6167260611409788022[2] = 0;
   out_6167260611409788022[3] = 1;
   out_6167260611409788022[4] = 0;
   out_6167260611409788022[5] = 0;
   out_6167260611409788022[6] = 0;
   out_6167260611409788022[7] = 0;
   out_6167260611409788022[8] = 0;
   out_6167260611409788022[9] = 0;
   out_6167260611409788022[10] = 0;
   out_6167260611409788022[11] = 0;
   out_6167260611409788022[12] = 0;
   out_6167260611409788022[13] = 0;
   out_6167260611409788022[14] = 0;
   out_6167260611409788022[15] = 0;
   out_6167260611409788022[16] = 0;
   out_6167260611409788022[17] = 0;
   out_6167260611409788022[18] = 0;
   out_6167260611409788022[19] = 0;
   out_6167260611409788022[20] = 0;
   out_6167260611409788022[21] = 0;
   out_6167260611409788022[22] = 1;
   out_6167260611409788022[23] = 0;
   out_6167260611409788022[24] = 0;
   out_6167260611409788022[25] = 0;
   out_6167260611409788022[26] = 0;
   out_6167260611409788022[27] = 0;
   out_6167260611409788022[28] = 0;
   out_6167260611409788022[29] = 0;
   out_6167260611409788022[30] = 0;
   out_6167260611409788022[31] = 0;
   out_6167260611409788022[32] = 0;
   out_6167260611409788022[33] = 0;
   out_6167260611409788022[34] = 0;
   out_6167260611409788022[35] = 0;
   out_6167260611409788022[36] = 0;
   out_6167260611409788022[37] = 0;
   out_6167260611409788022[38] = 0;
   out_6167260611409788022[39] = 0;
   out_6167260611409788022[40] = 0;
   out_6167260611409788022[41] = 1;
   out_6167260611409788022[42] = 0;
   out_6167260611409788022[43] = 0;
   out_6167260611409788022[44] = 0;
   out_6167260611409788022[45] = 0;
   out_6167260611409788022[46] = 0;
   out_6167260611409788022[47] = 0;
   out_6167260611409788022[48] = 0;
   out_6167260611409788022[49] = 0;
   out_6167260611409788022[50] = 0;
   out_6167260611409788022[51] = 0;
   out_6167260611409788022[52] = 0;
   out_6167260611409788022[53] = 0;
}
void h_14(double *state, double *unused, double *out_3222920633581703975) {
   out_3222920633581703975[0] = state[6];
   out_3222920633581703975[1] = state[7];
   out_3222920633581703975[2] = state[8];
}
void H_14(double *state, double *unused, double *out_1586063821687690369) {
   out_1586063821687690369[0] = 0;
   out_1586063821687690369[1] = 0;
   out_1586063821687690369[2] = 0;
   out_1586063821687690369[3] = 0;
   out_1586063821687690369[4] = 0;
   out_1586063821687690369[5] = 0;
   out_1586063821687690369[6] = 1;
   out_1586063821687690369[7] = 0;
   out_1586063821687690369[8] = 0;
   out_1586063821687690369[9] = 0;
   out_1586063821687690369[10] = 0;
   out_1586063821687690369[11] = 0;
   out_1586063821687690369[12] = 0;
   out_1586063821687690369[13] = 0;
   out_1586063821687690369[14] = 0;
   out_1586063821687690369[15] = 0;
   out_1586063821687690369[16] = 0;
   out_1586063821687690369[17] = 0;
   out_1586063821687690369[18] = 0;
   out_1586063821687690369[19] = 0;
   out_1586063821687690369[20] = 0;
   out_1586063821687690369[21] = 0;
   out_1586063821687690369[22] = 0;
   out_1586063821687690369[23] = 0;
   out_1586063821687690369[24] = 0;
   out_1586063821687690369[25] = 1;
   out_1586063821687690369[26] = 0;
   out_1586063821687690369[27] = 0;
   out_1586063821687690369[28] = 0;
   out_1586063821687690369[29] = 0;
   out_1586063821687690369[30] = 0;
   out_1586063821687690369[31] = 0;
   out_1586063821687690369[32] = 0;
   out_1586063821687690369[33] = 0;
   out_1586063821687690369[34] = 0;
   out_1586063821687690369[35] = 0;
   out_1586063821687690369[36] = 0;
   out_1586063821687690369[37] = 0;
   out_1586063821687690369[38] = 0;
   out_1586063821687690369[39] = 0;
   out_1586063821687690369[40] = 0;
   out_1586063821687690369[41] = 0;
   out_1586063821687690369[42] = 0;
   out_1586063821687690369[43] = 0;
   out_1586063821687690369[44] = 1;
   out_1586063821687690369[45] = 0;
   out_1586063821687690369[46] = 0;
   out_1586063821687690369[47] = 0;
   out_1586063821687690369[48] = 0;
   out_1586063821687690369[49] = 0;
   out_1586063821687690369[50] = 0;
   out_1586063821687690369[51] = 0;
   out_1586063821687690369[52] = 0;
   out_1586063821687690369[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_1534392369499749630) {
  err_fun(nom_x, delta_x, out_1534392369499749630);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6319865480001138878) {
  inv_err_fun(nom_x, true_x, out_6319865480001138878);
}
void pose_H_mod_fun(double *state, double *out_3914691251928350058) {
  H_mod_fun(state, out_3914691251928350058);
}
void pose_f_fun(double *state, double dt, double *out_5779885195730678506) {
  f_fun(state,  dt, out_5779885195730678506);
}
void pose_F_fun(double *state, double dt, double *out_6990928201344126529) {
  F_fun(state,  dt, out_6990928201344126529);
}
void pose_h_4(double *state, double *unused, double *out_9034336687541093152) {
  h_4(state, unused, out_9034336687541093152);
}
void pose_H_4(double *state, double *unused, double *out_4668852253983062665) {
  H_4(state, unused, out_4668852253983062665);
}
void pose_h_10(double *state, double *unused, double *out_8282637857160674816) {
  h_10(state, unused, out_8282637857160674816);
}
void pose_H_10(double *state, double *unused, double *out_1936797985805380995) {
  H_10(state, unused, out_1936797985805380995);
}
void pose_h_13(double *state, double *unused, double *out_2997792093031496190) {
  h_13(state, unused, out_2997792093031496190);
}
void pose_H_13(double *state, double *unused, double *out_6167260611409788022) {
  H_13(state, unused, out_6167260611409788022);
}
void pose_h_14(double *state, double *unused, double *out_3222920633581703975) {
  h_14(state, unused, out_3222920633581703975);
}
void pose_H_14(double *state, double *unused, double *out_1586063821687690369) {
  H_14(state, unused, out_1586063821687690369);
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
