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
void err_fun(double *nom_x, double *delta_x, double *out_8743027159399082829) {
   out_8743027159399082829[0] = delta_x[0] + nom_x[0];
   out_8743027159399082829[1] = delta_x[1] + nom_x[1];
   out_8743027159399082829[2] = delta_x[2] + nom_x[2];
   out_8743027159399082829[3] = delta_x[3] + nom_x[3];
   out_8743027159399082829[4] = delta_x[4] + nom_x[4];
   out_8743027159399082829[5] = delta_x[5] + nom_x[5];
   out_8743027159399082829[6] = delta_x[6] + nom_x[6];
   out_8743027159399082829[7] = delta_x[7] + nom_x[7];
   out_8743027159399082829[8] = delta_x[8] + nom_x[8];
   out_8743027159399082829[9] = delta_x[9] + nom_x[9];
   out_8743027159399082829[10] = delta_x[10] + nom_x[10];
   out_8743027159399082829[11] = delta_x[11] + nom_x[11];
   out_8743027159399082829[12] = delta_x[12] + nom_x[12];
   out_8743027159399082829[13] = delta_x[13] + nom_x[13];
   out_8743027159399082829[14] = delta_x[14] + nom_x[14];
   out_8743027159399082829[15] = delta_x[15] + nom_x[15];
   out_8743027159399082829[16] = delta_x[16] + nom_x[16];
   out_8743027159399082829[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_9195712374344789466) {
   out_9195712374344789466[0] = -nom_x[0] + true_x[0];
   out_9195712374344789466[1] = -nom_x[1] + true_x[1];
   out_9195712374344789466[2] = -nom_x[2] + true_x[2];
   out_9195712374344789466[3] = -nom_x[3] + true_x[3];
   out_9195712374344789466[4] = -nom_x[4] + true_x[4];
   out_9195712374344789466[5] = -nom_x[5] + true_x[5];
   out_9195712374344789466[6] = -nom_x[6] + true_x[6];
   out_9195712374344789466[7] = -nom_x[7] + true_x[7];
   out_9195712374344789466[8] = -nom_x[8] + true_x[8];
   out_9195712374344789466[9] = -nom_x[9] + true_x[9];
   out_9195712374344789466[10] = -nom_x[10] + true_x[10];
   out_9195712374344789466[11] = -nom_x[11] + true_x[11];
   out_9195712374344789466[12] = -nom_x[12] + true_x[12];
   out_9195712374344789466[13] = -nom_x[13] + true_x[13];
   out_9195712374344789466[14] = -nom_x[14] + true_x[14];
   out_9195712374344789466[15] = -nom_x[15] + true_x[15];
   out_9195712374344789466[16] = -nom_x[16] + true_x[16];
   out_9195712374344789466[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_4356899462224032128) {
   out_4356899462224032128[0] = 1.0;
   out_4356899462224032128[1] = 0.0;
   out_4356899462224032128[2] = 0.0;
   out_4356899462224032128[3] = 0.0;
   out_4356899462224032128[4] = 0.0;
   out_4356899462224032128[5] = 0.0;
   out_4356899462224032128[6] = 0.0;
   out_4356899462224032128[7] = 0.0;
   out_4356899462224032128[8] = 0.0;
   out_4356899462224032128[9] = 0.0;
   out_4356899462224032128[10] = 0.0;
   out_4356899462224032128[11] = 0.0;
   out_4356899462224032128[12] = 0.0;
   out_4356899462224032128[13] = 0.0;
   out_4356899462224032128[14] = 0.0;
   out_4356899462224032128[15] = 0.0;
   out_4356899462224032128[16] = 0.0;
   out_4356899462224032128[17] = 0.0;
   out_4356899462224032128[18] = 0.0;
   out_4356899462224032128[19] = 1.0;
   out_4356899462224032128[20] = 0.0;
   out_4356899462224032128[21] = 0.0;
   out_4356899462224032128[22] = 0.0;
   out_4356899462224032128[23] = 0.0;
   out_4356899462224032128[24] = 0.0;
   out_4356899462224032128[25] = 0.0;
   out_4356899462224032128[26] = 0.0;
   out_4356899462224032128[27] = 0.0;
   out_4356899462224032128[28] = 0.0;
   out_4356899462224032128[29] = 0.0;
   out_4356899462224032128[30] = 0.0;
   out_4356899462224032128[31] = 0.0;
   out_4356899462224032128[32] = 0.0;
   out_4356899462224032128[33] = 0.0;
   out_4356899462224032128[34] = 0.0;
   out_4356899462224032128[35] = 0.0;
   out_4356899462224032128[36] = 0.0;
   out_4356899462224032128[37] = 0.0;
   out_4356899462224032128[38] = 1.0;
   out_4356899462224032128[39] = 0.0;
   out_4356899462224032128[40] = 0.0;
   out_4356899462224032128[41] = 0.0;
   out_4356899462224032128[42] = 0.0;
   out_4356899462224032128[43] = 0.0;
   out_4356899462224032128[44] = 0.0;
   out_4356899462224032128[45] = 0.0;
   out_4356899462224032128[46] = 0.0;
   out_4356899462224032128[47] = 0.0;
   out_4356899462224032128[48] = 0.0;
   out_4356899462224032128[49] = 0.0;
   out_4356899462224032128[50] = 0.0;
   out_4356899462224032128[51] = 0.0;
   out_4356899462224032128[52] = 0.0;
   out_4356899462224032128[53] = 0.0;
   out_4356899462224032128[54] = 0.0;
   out_4356899462224032128[55] = 0.0;
   out_4356899462224032128[56] = 0.0;
   out_4356899462224032128[57] = 1.0;
   out_4356899462224032128[58] = 0.0;
   out_4356899462224032128[59] = 0.0;
   out_4356899462224032128[60] = 0.0;
   out_4356899462224032128[61] = 0.0;
   out_4356899462224032128[62] = 0.0;
   out_4356899462224032128[63] = 0.0;
   out_4356899462224032128[64] = 0.0;
   out_4356899462224032128[65] = 0.0;
   out_4356899462224032128[66] = 0.0;
   out_4356899462224032128[67] = 0.0;
   out_4356899462224032128[68] = 0.0;
   out_4356899462224032128[69] = 0.0;
   out_4356899462224032128[70] = 0.0;
   out_4356899462224032128[71] = 0.0;
   out_4356899462224032128[72] = 0.0;
   out_4356899462224032128[73] = 0.0;
   out_4356899462224032128[74] = 0.0;
   out_4356899462224032128[75] = 0.0;
   out_4356899462224032128[76] = 1.0;
   out_4356899462224032128[77] = 0.0;
   out_4356899462224032128[78] = 0.0;
   out_4356899462224032128[79] = 0.0;
   out_4356899462224032128[80] = 0.0;
   out_4356899462224032128[81] = 0.0;
   out_4356899462224032128[82] = 0.0;
   out_4356899462224032128[83] = 0.0;
   out_4356899462224032128[84] = 0.0;
   out_4356899462224032128[85] = 0.0;
   out_4356899462224032128[86] = 0.0;
   out_4356899462224032128[87] = 0.0;
   out_4356899462224032128[88] = 0.0;
   out_4356899462224032128[89] = 0.0;
   out_4356899462224032128[90] = 0.0;
   out_4356899462224032128[91] = 0.0;
   out_4356899462224032128[92] = 0.0;
   out_4356899462224032128[93] = 0.0;
   out_4356899462224032128[94] = 0.0;
   out_4356899462224032128[95] = 1.0;
   out_4356899462224032128[96] = 0.0;
   out_4356899462224032128[97] = 0.0;
   out_4356899462224032128[98] = 0.0;
   out_4356899462224032128[99] = 0.0;
   out_4356899462224032128[100] = 0.0;
   out_4356899462224032128[101] = 0.0;
   out_4356899462224032128[102] = 0.0;
   out_4356899462224032128[103] = 0.0;
   out_4356899462224032128[104] = 0.0;
   out_4356899462224032128[105] = 0.0;
   out_4356899462224032128[106] = 0.0;
   out_4356899462224032128[107] = 0.0;
   out_4356899462224032128[108] = 0.0;
   out_4356899462224032128[109] = 0.0;
   out_4356899462224032128[110] = 0.0;
   out_4356899462224032128[111] = 0.0;
   out_4356899462224032128[112] = 0.0;
   out_4356899462224032128[113] = 0.0;
   out_4356899462224032128[114] = 1.0;
   out_4356899462224032128[115] = 0.0;
   out_4356899462224032128[116] = 0.0;
   out_4356899462224032128[117] = 0.0;
   out_4356899462224032128[118] = 0.0;
   out_4356899462224032128[119] = 0.0;
   out_4356899462224032128[120] = 0.0;
   out_4356899462224032128[121] = 0.0;
   out_4356899462224032128[122] = 0.0;
   out_4356899462224032128[123] = 0.0;
   out_4356899462224032128[124] = 0.0;
   out_4356899462224032128[125] = 0.0;
   out_4356899462224032128[126] = 0.0;
   out_4356899462224032128[127] = 0.0;
   out_4356899462224032128[128] = 0.0;
   out_4356899462224032128[129] = 0.0;
   out_4356899462224032128[130] = 0.0;
   out_4356899462224032128[131] = 0.0;
   out_4356899462224032128[132] = 0.0;
   out_4356899462224032128[133] = 1.0;
   out_4356899462224032128[134] = 0.0;
   out_4356899462224032128[135] = 0.0;
   out_4356899462224032128[136] = 0.0;
   out_4356899462224032128[137] = 0.0;
   out_4356899462224032128[138] = 0.0;
   out_4356899462224032128[139] = 0.0;
   out_4356899462224032128[140] = 0.0;
   out_4356899462224032128[141] = 0.0;
   out_4356899462224032128[142] = 0.0;
   out_4356899462224032128[143] = 0.0;
   out_4356899462224032128[144] = 0.0;
   out_4356899462224032128[145] = 0.0;
   out_4356899462224032128[146] = 0.0;
   out_4356899462224032128[147] = 0.0;
   out_4356899462224032128[148] = 0.0;
   out_4356899462224032128[149] = 0.0;
   out_4356899462224032128[150] = 0.0;
   out_4356899462224032128[151] = 0.0;
   out_4356899462224032128[152] = 1.0;
   out_4356899462224032128[153] = 0.0;
   out_4356899462224032128[154] = 0.0;
   out_4356899462224032128[155] = 0.0;
   out_4356899462224032128[156] = 0.0;
   out_4356899462224032128[157] = 0.0;
   out_4356899462224032128[158] = 0.0;
   out_4356899462224032128[159] = 0.0;
   out_4356899462224032128[160] = 0.0;
   out_4356899462224032128[161] = 0.0;
   out_4356899462224032128[162] = 0.0;
   out_4356899462224032128[163] = 0.0;
   out_4356899462224032128[164] = 0.0;
   out_4356899462224032128[165] = 0.0;
   out_4356899462224032128[166] = 0.0;
   out_4356899462224032128[167] = 0.0;
   out_4356899462224032128[168] = 0.0;
   out_4356899462224032128[169] = 0.0;
   out_4356899462224032128[170] = 0.0;
   out_4356899462224032128[171] = 1.0;
   out_4356899462224032128[172] = 0.0;
   out_4356899462224032128[173] = 0.0;
   out_4356899462224032128[174] = 0.0;
   out_4356899462224032128[175] = 0.0;
   out_4356899462224032128[176] = 0.0;
   out_4356899462224032128[177] = 0.0;
   out_4356899462224032128[178] = 0.0;
   out_4356899462224032128[179] = 0.0;
   out_4356899462224032128[180] = 0.0;
   out_4356899462224032128[181] = 0.0;
   out_4356899462224032128[182] = 0.0;
   out_4356899462224032128[183] = 0.0;
   out_4356899462224032128[184] = 0.0;
   out_4356899462224032128[185] = 0.0;
   out_4356899462224032128[186] = 0.0;
   out_4356899462224032128[187] = 0.0;
   out_4356899462224032128[188] = 0.0;
   out_4356899462224032128[189] = 0.0;
   out_4356899462224032128[190] = 1.0;
   out_4356899462224032128[191] = 0.0;
   out_4356899462224032128[192] = 0.0;
   out_4356899462224032128[193] = 0.0;
   out_4356899462224032128[194] = 0.0;
   out_4356899462224032128[195] = 0.0;
   out_4356899462224032128[196] = 0.0;
   out_4356899462224032128[197] = 0.0;
   out_4356899462224032128[198] = 0.0;
   out_4356899462224032128[199] = 0.0;
   out_4356899462224032128[200] = 0.0;
   out_4356899462224032128[201] = 0.0;
   out_4356899462224032128[202] = 0.0;
   out_4356899462224032128[203] = 0.0;
   out_4356899462224032128[204] = 0.0;
   out_4356899462224032128[205] = 0.0;
   out_4356899462224032128[206] = 0.0;
   out_4356899462224032128[207] = 0.0;
   out_4356899462224032128[208] = 0.0;
   out_4356899462224032128[209] = 1.0;
   out_4356899462224032128[210] = 0.0;
   out_4356899462224032128[211] = 0.0;
   out_4356899462224032128[212] = 0.0;
   out_4356899462224032128[213] = 0.0;
   out_4356899462224032128[214] = 0.0;
   out_4356899462224032128[215] = 0.0;
   out_4356899462224032128[216] = 0.0;
   out_4356899462224032128[217] = 0.0;
   out_4356899462224032128[218] = 0.0;
   out_4356899462224032128[219] = 0.0;
   out_4356899462224032128[220] = 0.0;
   out_4356899462224032128[221] = 0.0;
   out_4356899462224032128[222] = 0.0;
   out_4356899462224032128[223] = 0.0;
   out_4356899462224032128[224] = 0.0;
   out_4356899462224032128[225] = 0.0;
   out_4356899462224032128[226] = 0.0;
   out_4356899462224032128[227] = 0.0;
   out_4356899462224032128[228] = 1.0;
   out_4356899462224032128[229] = 0.0;
   out_4356899462224032128[230] = 0.0;
   out_4356899462224032128[231] = 0.0;
   out_4356899462224032128[232] = 0.0;
   out_4356899462224032128[233] = 0.0;
   out_4356899462224032128[234] = 0.0;
   out_4356899462224032128[235] = 0.0;
   out_4356899462224032128[236] = 0.0;
   out_4356899462224032128[237] = 0.0;
   out_4356899462224032128[238] = 0.0;
   out_4356899462224032128[239] = 0.0;
   out_4356899462224032128[240] = 0.0;
   out_4356899462224032128[241] = 0.0;
   out_4356899462224032128[242] = 0.0;
   out_4356899462224032128[243] = 0.0;
   out_4356899462224032128[244] = 0.0;
   out_4356899462224032128[245] = 0.0;
   out_4356899462224032128[246] = 0.0;
   out_4356899462224032128[247] = 1.0;
   out_4356899462224032128[248] = 0.0;
   out_4356899462224032128[249] = 0.0;
   out_4356899462224032128[250] = 0.0;
   out_4356899462224032128[251] = 0.0;
   out_4356899462224032128[252] = 0.0;
   out_4356899462224032128[253] = 0.0;
   out_4356899462224032128[254] = 0.0;
   out_4356899462224032128[255] = 0.0;
   out_4356899462224032128[256] = 0.0;
   out_4356899462224032128[257] = 0.0;
   out_4356899462224032128[258] = 0.0;
   out_4356899462224032128[259] = 0.0;
   out_4356899462224032128[260] = 0.0;
   out_4356899462224032128[261] = 0.0;
   out_4356899462224032128[262] = 0.0;
   out_4356899462224032128[263] = 0.0;
   out_4356899462224032128[264] = 0.0;
   out_4356899462224032128[265] = 0.0;
   out_4356899462224032128[266] = 1.0;
   out_4356899462224032128[267] = 0.0;
   out_4356899462224032128[268] = 0.0;
   out_4356899462224032128[269] = 0.0;
   out_4356899462224032128[270] = 0.0;
   out_4356899462224032128[271] = 0.0;
   out_4356899462224032128[272] = 0.0;
   out_4356899462224032128[273] = 0.0;
   out_4356899462224032128[274] = 0.0;
   out_4356899462224032128[275] = 0.0;
   out_4356899462224032128[276] = 0.0;
   out_4356899462224032128[277] = 0.0;
   out_4356899462224032128[278] = 0.0;
   out_4356899462224032128[279] = 0.0;
   out_4356899462224032128[280] = 0.0;
   out_4356899462224032128[281] = 0.0;
   out_4356899462224032128[282] = 0.0;
   out_4356899462224032128[283] = 0.0;
   out_4356899462224032128[284] = 0.0;
   out_4356899462224032128[285] = 1.0;
   out_4356899462224032128[286] = 0.0;
   out_4356899462224032128[287] = 0.0;
   out_4356899462224032128[288] = 0.0;
   out_4356899462224032128[289] = 0.0;
   out_4356899462224032128[290] = 0.0;
   out_4356899462224032128[291] = 0.0;
   out_4356899462224032128[292] = 0.0;
   out_4356899462224032128[293] = 0.0;
   out_4356899462224032128[294] = 0.0;
   out_4356899462224032128[295] = 0.0;
   out_4356899462224032128[296] = 0.0;
   out_4356899462224032128[297] = 0.0;
   out_4356899462224032128[298] = 0.0;
   out_4356899462224032128[299] = 0.0;
   out_4356899462224032128[300] = 0.0;
   out_4356899462224032128[301] = 0.0;
   out_4356899462224032128[302] = 0.0;
   out_4356899462224032128[303] = 0.0;
   out_4356899462224032128[304] = 1.0;
   out_4356899462224032128[305] = 0.0;
   out_4356899462224032128[306] = 0.0;
   out_4356899462224032128[307] = 0.0;
   out_4356899462224032128[308] = 0.0;
   out_4356899462224032128[309] = 0.0;
   out_4356899462224032128[310] = 0.0;
   out_4356899462224032128[311] = 0.0;
   out_4356899462224032128[312] = 0.0;
   out_4356899462224032128[313] = 0.0;
   out_4356899462224032128[314] = 0.0;
   out_4356899462224032128[315] = 0.0;
   out_4356899462224032128[316] = 0.0;
   out_4356899462224032128[317] = 0.0;
   out_4356899462224032128[318] = 0.0;
   out_4356899462224032128[319] = 0.0;
   out_4356899462224032128[320] = 0.0;
   out_4356899462224032128[321] = 0.0;
   out_4356899462224032128[322] = 0.0;
   out_4356899462224032128[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_4490200941257519683) {
   out_4490200941257519683[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_4490200941257519683[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_4490200941257519683[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_4490200941257519683[3] = dt*state[12] + state[3];
   out_4490200941257519683[4] = dt*state[13] + state[4];
   out_4490200941257519683[5] = dt*state[14] + state[5];
   out_4490200941257519683[6] = state[6];
   out_4490200941257519683[7] = state[7];
   out_4490200941257519683[8] = state[8];
   out_4490200941257519683[9] = state[9];
   out_4490200941257519683[10] = state[10];
   out_4490200941257519683[11] = state[11];
   out_4490200941257519683[12] = state[12];
   out_4490200941257519683[13] = state[13];
   out_4490200941257519683[14] = state[14];
   out_4490200941257519683[15] = state[15];
   out_4490200941257519683[16] = state[16];
   out_4490200941257519683[17] = state[17];
}
void F_fun(double *state, double dt, double *out_8040786116091496926) {
   out_8040786116091496926[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8040786116091496926[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8040786116091496926[2] = 0;
   out_8040786116091496926[3] = 0;
   out_8040786116091496926[4] = 0;
   out_8040786116091496926[5] = 0;
   out_8040786116091496926[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8040786116091496926[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8040786116091496926[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8040786116091496926[9] = 0;
   out_8040786116091496926[10] = 0;
   out_8040786116091496926[11] = 0;
   out_8040786116091496926[12] = 0;
   out_8040786116091496926[13] = 0;
   out_8040786116091496926[14] = 0;
   out_8040786116091496926[15] = 0;
   out_8040786116091496926[16] = 0;
   out_8040786116091496926[17] = 0;
   out_8040786116091496926[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8040786116091496926[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8040786116091496926[20] = 0;
   out_8040786116091496926[21] = 0;
   out_8040786116091496926[22] = 0;
   out_8040786116091496926[23] = 0;
   out_8040786116091496926[24] = 0;
   out_8040786116091496926[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8040786116091496926[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8040786116091496926[27] = 0;
   out_8040786116091496926[28] = 0;
   out_8040786116091496926[29] = 0;
   out_8040786116091496926[30] = 0;
   out_8040786116091496926[31] = 0;
   out_8040786116091496926[32] = 0;
   out_8040786116091496926[33] = 0;
   out_8040786116091496926[34] = 0;
   out_8040786116091496926[35] = 0;
   out_8040786116091496926[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8040786116091496926[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8040786116091496926[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8040786116091496926[39] = 0;
   out_8040786116091496926[40] = 0;
   out_8040786116091496926[41] = 0;
   out_8040786116091496926[42] = 0;
   out_8040786116091496926[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8040786116091496926[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8040786116091496926[45] = 0;
   out_8040786116091496926[46] = 0;
   out_8040786116091496926[47] = 0;
   out_8040786116091496926[48] = 0;
   out_8040786116091496926[49] = 0;
   out_8040786116091496926[50] = 0;
   out_8040786116091496926[51] = 0;
   out_8040786116091496926[52] = 0;
   out_8040786116091496926[53] = 0;
   out_8040786116091496926[54] = 0;
   out_8040786116091496926[55] = 0;
   out_8040786116091496926[56] = 0;
   out_8040786116091496926[57] = 1;
   out_8040786116091496926[58] = 0;
   out_8040786116091496926[59] = 0;
   out_8040786116091496926[60] = 0;
   out_8040786116091496926[61] = 0;
   out_8040786116091496926[62] = 0;
   out_8040786116091496926[63] = 0;
   out_8040786116091496926[64] = 0;
   out_8040786116091496926[65] = 0;
   out_8040786116091496926[66] = dt;
   out_8040786116091496926[67] = 0;
   out_8040786116091496926[68] = 0;
   out_8040786116091496926[69] = 0;
   out_8040786116091496926[70] = 0;
   out_8040786116091496926[71] = 0;
   out_8040786116091496926[72] = 0;
   out_8040786116091496926[73] = 0;
   out_8040786116091496926[74] = 0;
   out_8040786116091496926[75] = 0;
   out_8040786116091496926[76] = 1;
   out_8040786116091496926[77] = 0;
   out_8040786116091496926[78] = 0;
   out_8040786116091496926[79] = 0;
   out_8040786116091496926[80] = 0;
   out_8040786116091496926[81] = 0;
   out_8040786116091496926[82] = 0;
   out_8040786116091496926[83] = 0;
   out_8040786116091496926[84] = 0;
   out_8040786116091496926[85] = dt;
   out_8040786116091496926[86] = 0;
   out_8040786116091496926[87] = 0;
   out_8040786116091496926[88] = 0;
   out_8040786116091496926[89] = 0;
   out_8040786116091496926[90] = 0;
   out_8040786116091496926[91] = 0;
   out_8040786116091496926[92] = 0;
   out_8040786116091496926[93] = 0;
   out_8040786116091496926[94] = 0;
   out_8040786116091496926[95] = 1;
   out_8040786116091496926[96] = 0;
   out_8040786116091496926[97] = 0;
   out_8040786116091496926[98] = 0;
   out_8040786116091496926[99] = 0;
   out_8040786116091496926[100] = 0;
   out_8040786116091496926[101] = 0;
   out_8040786116091496926[102] = 0;
   out_8040786116091496926[103] = 0;
   out_8040786116091496926[104] = dt;
   out_8040786116091496926[105] = 0;
   out_8040786116091496926[106] = 0;
   out_8040786116091496926[107] = 0;
   out_8040786116091496926[108] = 0;
   out_8040786116091496926[109] = 0;
   out_8040786116091496926[110] = 0;
   out_8040786116091496926[111] = 0;
   out_8040786116091496926[112] = 0;
   out_8040786116091496926[113] = 0;
   out_8040786116091496926[114] = 1;
   out_8040786116091496926[115] = 0;
   out_8040786116091496926[116] = 0;
   out_8040786116091496926[117] = 0;
   out_8040786116091496926[118] = 0;
   out_8040786116091496926[119] = 0;
   out_8040786116091496926[120] = 0;
   out_8040786116091496926[121] = 0;
   out_8040786116091496926[122] = 0;
   out_8040786116091496926[123] = 0;
   out_8040786116091496926[124] = 0;
   out_8040786116091496926[125] = 0;
   out_8040786116091496926[126] = 0;
   out_8040786116091496926[127] = 0;
   out_8040786116091496926[128] = 0;
   out_8040786116091496926[129] = 0;
   out_8040786116091496926[130] = 0;
   out_8040786116091496926[131] = 0;
   out_8040786116091496926[132] = 0;
   out_8040786116091496926[133] = 1;
   out_8040786116091496926[134] = 0;
   out_8040786116091496926[135] = 0;
   out_8040786116091496926[136] = 0;
   out_8040786116091496926[137] = 0;
   out_8040786116091496926[138] = 0;
   out_8040786116091496926[139] = 0;
   out_8040786116091496926[140] = 0;
   out_8040786116091496926[141] = 0;
   out_8040786116091496926[142] = 0;
   out_8040786116091496926[143] = 0;
   out_8040786116091496926[144] = 0;
   out_8040786116091496926[145] = 0;
   out_8040786116091496926[146] = 0;
   out_8040786116091496926[147] = 0;
   out_8040786116091496926[148] = 0;
   out_8040786116091496926[149] = 0;
   out_8040786116091496926[150] = 0;
   out_8040786116091496926[151] = 0;
   out_8040786116091496926[152] = 1;
   out_8040786116091496926[153] = 0;
   out_8040786116091496926[154] = 0;
   out_8040786116091496926[155] = 0;
   out_8040786116091496926[156] = 0;
   out_8040786116091496926[157] = 0;
   out_8040786116091496926[158] = 0;
   out_8040786116091496926[159] = 0;
   out_8040786116091496926[160] = 0;
   out_8040786116091496926[161] = 0;
   out_8040786116091496926[162] = 0;
   out_8040786116091496926[163] = 0;
   out_8040786116091496926[164] = 0;
   out_8040786116091496926[165] = 0;
   out_8040786116091496926[166] = 0;
   out_8040786116091496926[167] = 0;
   out_8040786116091496926[168] = 0;
   out_8040786116091496926[169] = 0;
   out_8040786116091496926[170] = 0;
   out_8040786116091496926[171] = 1;
   out_8040786116091496926[172] = 0;
   out_8040786116091496926[173] = 0;
   out_8040786116091496926[174] = 0;
   out_8040786116091496926[175] = 0;
   out_8040786116091496926[176] = 0;
   out_8040786116091496926[177] = 0;
   out_8040786116091496926[178] = 0;
   out_8040786116091496926[179] = 0;
   out_8040786116091496926[180] = 0;
   out_8040786116091496926[181] = 0;
   out_8040786116091496926[182] = 0;
   out_8040786116091496926[183] = 0;
   out_8040786116091496926[184] = 0;
   out_8040786116091496926[185] = 0;
   out_8040786116091496926[186] = 0;
   out_8040786116091496926[187] = 0;
   out_8040786116091496926[188] = 0;
   out_8040786116091496926[189] = 0;
   out_8040786116091496926[190] = 1;
   out_8040786116091496926[191] = 0;
   out_8040786116091496926[192] = 0;
   out_8040786116091496926[193] = 0;
   out_8040786116091496926[194] = 0;
   out_8040786116091496926[195] = 0;
   out_8040786116091496926[196] = 0;
   out_8040786116091496926[197] = 0;
   out_8040786116091496926[198] = 0;
   out_8040786116091496926[199] = 0;
   out_8040786116091496926[200] = 0;
   out_8040786116091496926[201] = 0;
   out_8040786116091496926[202] = 0;
   out_8040786116091496926[203] = 0;
   out_8040786116091496926[204] = 0;
   out_8040786116091496926[205] = 0;
   out_8040786116091496926[206] = 0;
   out_8040786116091496926[207] = 0;
   out_8040786116091496926[208] = 0;
   out_8040786116091496926[209] = 1;
   out_8040786116091496926[210] = 0;
   out_8040786116091496926[211] = 0;
   out_8040786116091496926[212] = 0;
   out_8040786116091496926[213] = 0;
   out_8040786116091496926[214] = 0;
   out_8040786116091496926[215] = 0;
   out_8040786116091496926[216] = 0;
   out_8040786116091496926[217] = 0;
   out_8040786116091496926[218] = 0;
   out_8040786116091496926[219] = 0;
   out_8040786116091496926[220] = 0;
   out_8040786116091496926[221] = 0;
   out_8040786116091496926[222] = 0;
   out_8040786116091496926[223] = 0;
   out_8040786116091496926[224] = 0;
   out_8040786116091496926[225] = 0;
   out_8040786116091496926[226] = 0;
   out_8040786116091496926[227] = 0;
   out_8040786116091496926[228] = 1;
   out_8040786116091496926[229] = 0;
   out_8040786116091496926[230] = 0;
   out_8040786116091496926[231] = 0;
   out_8040786116091496926[232] = 0;
   out_8040786116091496926[233] = 0;
   out_8040786116091496926[234] = 0;
   out_8040786116091496926[235] = 0;
   out_8040786116091496926[236] = 0;
   out_8040786116091496926[237] = 0;
   out_8040786116091496926[238] = 0;
   out_8040786116091496926[239] = 0;
   out_8040786116091496926[240] = 0;
   out_8040786116091496926[241] = 0;
   out_8040786116091496926[242] = 0;
   out_8040786116091496926[243] = 0;
   out_8040786116091496926[244] = 0;
   out_8040786116091496926[245] = 0;
   out_8040786116091496926[246] = 0;
   out_8040786116091496926[247] = 1;
   out_8040786116091496926[248] = 0;
   out_8040786116091496926[249] = 0;
   out_8040786116091496926[250] = 0;
   out_8040786116091496926[251] = 0;
   out_8040786116091496926[252] = 0;
   out_8040786116091496926[253] = 0;
   out_8040786116091496926[254] = 0;
   out_8040786116091496926[255] = 0;
   out_8040786116091496926[256] = 0;
   out_8040786116091496926[257] = 0;
   out_8040786116091496926[258] = 0;
   out_8040786116091496926[259] = 0;
   out_8040786116091496926[260] = 0;
   out_8040786116091496926[261] = 0;
   out_8040786116091496926[262] = 0;
   out_8040786116091496926[263] = 0;
   out_8040786116091496926[264] = 0;
   out_8040786116091496926[265] = 0;
   out_8040786116091496926[266] = 1;
   out_8040786116091496926[267] = 0;
   out_8040786116091496926[268] = 0;
   out_8040786116091496926[269] = 0;
   out_8040786116091496926[270] = 0;
   out_8040786116091496926[271] = 0;
   out_8040786116091496926[272] = 0;
   out_8040786116091496926[273] = 0;
   out_8040786116091496926[274] = 0;
   out_8040786116091496926[275] = 0;
   out_8040786116091496926[276] = 0;
   out_8040786116091496926[277] = 0;
   out_8040786116091496926[278] = 0;
   out_8040786116091496926[279] = 0;
   out_8040786116091496926[280] = 0;
   out_8040786116091496926[281] = 0;
   out_8040786116091496926[282] = 0;
   out_8040786116091496926[283] = 0;
   out_8040786116091496926[284] = 0;
   out_8040786116091496926[285] = 1;
   out_8040786116091496926[286] = 0;
   out_8040786116091496926[287] = 0;
   out_8040786116091496926[288] = 0;
   out_8040786116091496926[289] = 0;
   out_8040786116091496926[290] = 0;
   out_8040786116091496926[291] = 0;
   out_8040786116091496926[292] = 0;
   out_8040786116091496926[293] = 0;
   out_8040786116091496926[294] = 0;
   out_8040786116091496926[295] = 0;
   out_8040786116091496926[296] = 0;
   out_8040786116091496926[297] = 0;
   out_8040786116091496926[298] = 0;
   out_8040786116091496926[299] = 0;
   out_8040786116091496926[300] = 0;
   out_8040786116091496926[301] = 0;
   out_8040786116091496926[302] = 0;
   out_8040786116091496926[303] = 0;
   out_8040786116091496926[304] = 1;
   out_8040786116091496926[305] = 0;
   out_8040786116091496926[306] = 0;
   out_8040786116091496926[307] = 0;
   out_8040786116091496926[308] = 0;
   out_8040786116091496926[309] = 0;
   out_8040786116091496926[310] = 0;
   out_8040786116091496926[311] = 0;
   out_8040786116091496926[312] = 0;
   out_8040786116091496926[313] = 0;
   out_8040786116091496926[314] = 0;
   out_8040786116091496926[315] = 0;
   out_8040786116091496926[316] = 0;
   out_8040786116091496926[317] = 0;
   out_8040786116091496926[318] = 0;
   out_8040786116091496926[319] = 0;
   out_8040786116091496926[320] = 0;
   out_8040786116091496926[321] = 0;
   out_8040786116091496926[322] = 0;
   out_8040786116091496926[323] = 1;
}
void h_4(double *state, double *unused, double *out_8528256915470176316) {
   out_8528256915470176316[0] = state[6] + state[9];
   out_8528256915470176316[1] = state[7] + state[10];
   out_8528256915470176316[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_8937326226446438753) {
   out_8937326226446438753[0] = 0;
   out_8937326226446438753[1] = 0;
   out_8937326226446438753[2] = 0;
   out_8937326226446438753[3] = 0;
   out_8937326226446438753[4] = 0;
   out_8937326226446438753[5] = 0;
   out_8937326226446438753[6] = 1;
   out_8937326226446438753[7] = 0;
   out_8937326226446438753[8] = 0;
   out_8937326226446438753[9] = 1;
   out_8937326226446438753[10] = 0;
   out_8937326226446438753[11] = 0;
   out_8937326226446438753[12] = 0;
   out_8937326226446438753[13] = 0;
   out_8937326226446438753[14] = 0;
   out_8937326226446438753[15] = 0;
   out_8937326226446438753[16] = 0;
   out_8937326226446438753[17] = 0;
   out_8937326226446438753[18] = 0;
   out_8937326226446438753[19] = 0;
   out_8937326226446438753[20] = 0;
   out_8937326226446438753[21] = 0;
   out_8937326226446438753[22] = 0;
   out_8937326226446438753[23] = 0;
   out_8937326226446438753[24] = 0;
   out_8937326226446438753[25] = 1;
   out_8937326226446438753[26] = 0;
   out_8937326226446438753[27] = 0;
   out_8937326226446438753[28] = 1;
   out_8937326226446438753[29] = 0;
   out_8937326226446438753[30] = 0;
   out_8937326226446438753[31] = 0;
   out_8937326226446438753[32] = 0;
   out_8937326226446438753[33] = 0;
   out_8937326226446438753[34] = 0;
   out_8937326226446438753[35] = 0;
   out_8937326226446438753[36] = 0;
   out_8937326226446438753[37] = 0;
   out_8937326226446438753[38] = 0;
   out_8937326226446438753[39] = 0;
   out_8937326226446438753[40] = 0;
   out_8937326226446438753[41] = 0;
   out_8937326226446438753[42] = 0;
   out_8937326226446438753[43] = 0;
   out_8937326226446438753[44] = 1;
   out_8937326226446438753[45] = 0;
   out_8937326226446438753[46] = 0;
   out_8937326226446438753[47] = 1;
   out_8937326226446438753[48] = 0;
   out_8937326226446438753[49] = 0;
   out_8937326226446438753[50] = 0;
   out_8937326226446438753[51] = 0;
   out_8937326226446438753[52] = 0;
   out_8937326226446438753[53] = 0;
}
void h_10(double *state, double *unused, double *out_7690386288098460548) {
   out_7690386288098460548[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_7690386288098460548[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_7690386288098460548[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_1073245631186437521) {
   out_1073245631186437521[0] = 0;
   out_1073245631186437521[1] = 9.8100000000000005*cos(state[1]);
   out_1073245631186437521[2] = 0;
   out_1073245631186437521[3] = 0;
   out_1073245631186437521[4] = -state[8];
   out_1073245631186437521[5] = state[7];
   out_1073245631186437521[6] = 0;
   out_1073245631186437521[7] = state[5];
   out_1073245631186437521[8] = -state[4];
   out_1073245631186437521[9] = 0;
   out_1073245631186437521[10] = 0;
   out_1073245631186437521[11] = 0;
   out_1073245631186437521[12] = 1;
   out_1073245631186437521[13] = 0;
   out_1073245631186437521[14] = 0;
   out_1073245631186437521[15] = 1;
   out_1073245631186437521[16] = 0;
   out_1073245631186437521[17] = 0;
   out_1073245631186437521[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_1073245631186437521[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_1073245631186437521[20] = 0;
   out_1073245631186437521[21] = state[8];
   out_1073245631186437521[22] = 0;
   out_1073245631186437521[23] = -state[6];
   out_1073245631186437521[24] = -state[5];
   out_1073245631186437521[25] = 0;
   out_1073245631186437521[26] = state[3];
   out_1073245631186437521[27] = 0;
   out_1073245631186437521[28] = 0;
   out_1073245631186437521[29] = 0;
   out_1073245631186437521[30] = 0;
   out_1073245631186437521[31] = 1;
   out_1073245631186437521[32] = 0;
   out_1073245631186437521[33] = 0;
   out_1073245631186437521[34] = 1;
   out_1073245631186437521[35] = 0;
   out_1073245631186437521[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_1073245631186437521[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_1073245631186437521[38] = 0;
   out_1073245631186437521[39] = -state[7];
   out_1073245631186437521[40] = state[6];
   out_1073245631186437521[41] = 0;
   out_1073245631186437521[42] = state[4];
   out_1073245631186437521[43] = -state[3];
   out_1073245631186437521[44] = 0;
   out_1073245631186437521[45] = 0;
   out_1073245631186437521[46] = 0;
   out_1073245631186437521[47] = 0;
   out_1073245631186437521[48] = 0;
   out_1073245631186437521[49] = 0;
   out_1073245631186437521[50] = 1;
   out_1073245631186437521[51] = 0;
   out_1073245631186437521[52] = 0;
   out_1073245631186437521[53] = 1;
}
void h_13(double *state, double *unused, double *out_8262554337236856834) {
   out_8262554337236856834[0] = state[3];
   out_8262554337236856834[1] = state[4];
   out_8262554337236856834[2] = state[5];
}
void H_13(double *state, double *unused, double *out_5725052401114105952) {
   out_5725052401114105952[0] = 0;
   out_5725052401114105952[1] = 0;
   out_5725052401114105952[2] = 0;
   out_5725052401114105952[3] = 1;
   out_5725052401114105952[4] = 0;
   out_5725052401114105952[5] = 0;
   out_5725052401114105952[6] = 0;
   out_5725052401114105952[7] = 0;
   out_5725052401114105952[8] = 0;
   out_5725052401114105952[9] = 0;
   out_5725052401114105952[10] = 0;
   out_5725052401114105952[11] = 0;
   out_5725052401114105952[12] = 0;
   out_5725052401114105952[13] = 0;
   out_5725052401114105952[14] = 0;
   out_5725052401114105952[15] = 0;
   out_5725052401114105952[16] = 0;
   out_5725052401114105952[17] = 0;
   out_5725052401114105952[18] = 0;
   out_5725052401114105952[19] = 0;
   out_5725052401114105952[20] = 0;
   out_5725052401114105952[21] = 0;
   out_5725052401114105952[22] = 1;
   out_5725052401114105952[23] = 0;
   out_5725052401114105952[24] = 0;
   out_5725052401114105952[25] = 0;
   out_5725052401114105952[26] = 0;
   out_5725052401114105952[27] = 0;
   out_5725052401114105952[28] = 0;
   out_5725052401114105952[29] = 0;
   out_5725052401114105952[30] = 0;
   out_5725052401114105952[31] = 0;
   out_5725052401114105952[32] = 0;
   out_5725052401114105952[33] = 0;
   out_5725052401114105952[34] = 0;
   out_5725052401114105952[35] = 0;
   out_5725052401114105952[36] = 0;
   out_5725052401114105952[37] = 0;
   out_5725052401114105952[38] = 0;
   out_5725052401114105952[39] = 0;
   out_5725052401114105952[40] = 0;
   out_5725052401114105952[41] = 1;
   out_5725052401114105952[42] = 0;
   out_5725052401114105952[43] = 0;
   out_5725052401114105952[44] = 0;
   out_5725052401114105952[45] = 0;
   out_5725052401114105952[46] = 0;
   out_5725052401114105952[47] = 0;
   out_5725052401114105952[48] = 0;
   out_5725052401114105952[49] = 0;
   out_5725052401114105952[50] = 0;
   out_5725052401114105952[51] = 0;
   out_5725052401114105952[52] = 0;
   out_5725052401114105952[53] = 0;
}
void h_14(double *state, double *unused, double *out_4077511583104220390) {
   out_4077511583104220390[0] = state[6];
   out_4077511583104220390[1] = state[7];
   out_4077511583104220390[2] = state[8];
}
void H_14(double *state, double *unused, double *out_4974085370106954224) {
   out_4974085370106954224[0] = 0;
   out_4974085370106954224[1] = 0;
   out_4974085370106954224[2] = 0;
   out_4974085370106954224[3] = 0;
   out_4974085370106954224[4] = 0;
   out_4974085370106954224[5] = 0;
   out_4974085370106954224[6] = 1;
   out_4974085370106954224[7] = 0;
   out_4974085370106954224[8] = 0;
   out_4974085370106954224[9] = 0;
   out_4974085370106954224[10] = 0;
   out_4974085370106954224[11] = 0;
   out_4974085370106954224[12] = 0;
   out_4974085370106954224[13] = 0;
   out_4974085370106954224[14] = 0;
   out_4974085370106954224[15] = 0;
   out_4974085370106954224[16] = 0;
   out_4974085370106954224[17] = 0;
   out_4974085370106954224[18] = 0;
   out_4974085370106954224[19] = 0;
   out_4974085370106954224[20] = 0;
   out_4974085370106954224[21] = 0;
   out_4974085370106954224[22] = 0;
   out_4974085370106954224[23] = 0;
   out_4974085370106954224[24] = 0;
   out_4974085370106954224[25] = 1;
   out_4974085370106954224[26] = 0;
   out_4974085370106954224[27] = 0;
   out_4974085370106954224[28] = 0;
   out_4974085370106954224[29] = 0;
   out_4974085370106954224[30] = 0;
   out_4974085370106954224[31] = 0;
   out_4974085370106954224[32] = 0;
   out_4974085370106954224[33] = 0;
   out_4974085370106954224[34] = 0;
   out_4974085370106954224[35] = 0;
   out_4974085370106954224[36] = 0;
   out_4974085370106954224[37] = 0;
   out_4974085370106954224[38] = 0;
   out_4974085370106954224[39] = 0;
   out_4974085370106954224[40] = 0;
   out_4974085370106954224[41] = 0;
   out_4974085370106954224[42] = 0;
   out_4974085370106954224[43] = 0;
   out_4974085370106954224[44] = 1;
   out_4974085370106954224[45] = 0;
   out_4974085370106954224[46] = 0;
   out_4974085370106954224[47] = 0;
   out_4974085370106954224[48] = 0;
   out_4974085370106954224[49] = 0;
   out_4974085370106954224[50] = 0;
   out_4974085370106954224[51] = 0;
   out_4974085370106954224[52] = 0;
   out_4974085370106954224[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_8743027159399082829) {
  err_fun(nom_x, delta_x, out_8743027159399082829);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_9195712374344789466) {
  inv_err_fun(nom_x, true_x, out_9195712374344789466);
}
void pose_H_mod_fun(double *state, double *out_4356899462224032128) {
  H_mod_fun(state, out_4356899462224032128);
}
void pose_f_fun(double *state, double dt, double *out_4490200941257519683) {
  f_fun(state,  dt, out_4490200941257519683);
}
void pose_F_fun(double *state, double dt, double *out_8040786116091496926) {
  F_fun(state,  dt, out_8040786116091496926);
}
void pose_h_4(double *state, double *unused, double *out_8528256915470176316) {
  h_4(state, unused, out_8528256915470176316);
}
void pose_H_4(double *state, double *unused, double *out_8937326226446438753) {
  H_4(state, unused, out_8937326226446438753);
}
void pose_h_10(double *state, double *unused, double *out_7690386288098460548) {
  h_10(state, unused, out_7690386288098460548);
}
void pose_H_10(double *state, double *unused, double *out_1073245631186437521) {
  H_10(state, unused, out_1073245631186437521);
}
void pose_h_13(double *state, double *unused, double *out_8262554337236856834) {
  h_13(state, unused, out_8262554337236856834);
}
void pose_H_13(double *state, double *unused, double *out_5725052401114105952) {
  H_13(state, unused, out_5725052401114105952);
}
void pose_h_14(double *state, double *unused, double *out_4077511583104220390) {
  h_14(state, unused, out_4077511583104220390);
}
void pose_H_14(double *state, double *unused, double *out_4974085370106954224) {
  H_14(state, unused, out_4974085370106954224);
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
