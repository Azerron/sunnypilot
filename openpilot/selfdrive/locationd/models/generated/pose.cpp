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
void err_fun(double *nom_x, double *delta_x, double *out_785966784861286404) {
   out_785966784861286404[0] = delta_x[0] + nom_x[0];
   out_785966784861286404[1] = delta_x[1] + nom_x[1];
   out_785966784861286404[2] = delta_x[2] + nom_x[2];
   out_785966784861286404[3] = delta_x[3] + nom_x[3];
   out_785966784861286404[4] = delta_x[4] + nom_x[4];
   out_785966784861286404[5] = delta_x[5] + nom_x[5];
   out_785966784861286404[6] = delta_x[6] + nom_x[6];
   out_785966784861286404[7] = delta_x[7] + nom_x[7];
   out_785966784861286404[8] = delta_x[8] + nom_x[8];
   out_785966784861286404[9] = delta_x[9] + nom_x[9];
   out_785966784861286404[10] = delta_x[10] + nom_x[10];
   out_785966784861286404[11] = delta_x[11] + nom_x[11];
   out_785966784861286404[12] = delta_x[12] + nom_x[12];
   out_785966784861286404[13] = delta_x[13] + nom_x[13];
   out_785966784861286404[14] = delta_x[14] + nom_x[14];
   out_785966784861286404[15] = delta_x[15] + nom_x[15];
   out_785966784861286404[16] = delta_x[16] + nom_x[16];
   out_785966784861286404[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6478157856702096281) {
   out_6478157856702096281[0] = -nom_x[0] + true_x[0];
   out_6478157856702096281[1] = -nom_x[1] + true_x[1];
   out_6478157856702096281[2] = -nom_x[2] + true_x[2];
   out_6478157856702096281[3] = -nom_x[3] + true_x[3];
   out_6478157856702096281[4] = -nom_x[4] + true_x[4];
   out_6478157856702096281[5] = -nom_x[5] + true_x[5];
   out_6478157856702096281[6] = -nom_x[6] + true_x[6];
   out_6478157856702096281[7] = -nom_x[7] + true_x[7];
   out_6478157856702096281[8] = -nom_x[8] + true_x[8];
   out_6478157856702096281[9] = -nom_x[9] + true_x[9];
   out_6478157856702096281[10] = -nom_x[10] + true_x[10];
   out_6478157856702096281[11] = -nom_x[11] + true_x[11];
   out_6478157856702096281[12] = -nom_x[12] + true_x[12];
   out_6478157856702096281[13] = -nom_x[13] + true_x[13];
   out_6478157856702096281[14] = -nom_x[14] + true_x[14];
   out_6478157856702096281[15] = -nom_x[15] + true_x[15];
   out_6478157856702096281[16] = -nom_x[16] + true_x[16];
   out_6478157856702096281[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_9216476143927273721) {
   out_9216476143927273721[0] = 1.0;
   out_9216476143927273721[1] = 0.0;
   out_9216476143927273721[2] = 0.0;
   out_9216476143927273721[3] = 0.0;
   out_9216476143927273721[4] = 0.0;
   out_9216476143927273721[5] = 0.0;
   out_9216476143927273721[6] = 0.0;
   out_9216476143927273721[7] = 0.0;
   out_9216476143927273721[8] = 0.0;
   out_9216476143927273721[9] = 0.0;
   out_9216476143927273721[10] = 0.0;
   out_9216476143927273721[11] = 0.0;
   out_9216476143927273721[12] = 0.0;
   out_9216476143927273721[13] = 0.0;
   out_9216476143927273721[14] = 0.0;
   out_9216476143927273721[15] = 0.0;
   out_9216476143927273721[16] = 0.0;
   out_9216476143927273721[17] = 0.0;
   out_9216476143927273721[18] = 0.0;
   out_9216476143927273721[19] = 1.0;
   out_9216476143927273721[20] = 0.0;
   out_9216476143927273721[21] = 0.0;
   out_9216476143927273721[22] = 0.0;
   out_9216476143927273721[23] = 0.0;
   out_9216476143927273721[24] = 0.0;
   out_9216476143927273721[25] = 0.0;
   out_9216476143927273721[26] = 0.0;
   out_9216476143927273721[27] = 0.0;
   out_9216476143927273721[28] = 0.0;
   out_9216476143927273721[29] = 0.0;
   out_9216476143927273721[30] = 0.0;
   out_9216476143927273721[31] = 0.0;
   out_9216476143927273721[32] = 0.0;
   out_9216476143927273721[33] = 0.0;
   out_9216476143927273721[34] = 0.0;
   out_9216476143927273721[35] = 0.0;
   out_9216476143927273721[36] = 0.0;
   out_9216476143927273721[37] = 0.0;
   out_9216476143927273721[38] = 1.0;
   out_9216476143927273721[39] = 0.0;
   out_9216476143927273721[40] = 0.0;
   out_9216476143927273721[41] = 0.0;
   out_9216476143927273721[42] = 0.0;
   out_9216476143927273721[43] = 0.0;
   out_9216476143927273721[44] = 0.0;
   out_9216476143927273721[45] = 0.0;
   out_9216476143927273721[46] = 0.0;
   out_9216476143927273721[47] = 0.0;
   out_9216476143927273721[48] = 0.0;
   out_9216476143927273721[49] = 0.0;
   out_9216476143927273721[50] = 0.0;
   out_9216476143927273721[51] = 0.0;
   out_9216476143927273721[52] = 0.0;
   out_9216476143927273721[53] = 0.0;
   out_9216476143927273721[54] = 0.0;
   out_9216476143927273721[55] = 0.0;
   out_9216476143927273721[56] = 0.0;
   out_9216476143927273721[57] = 1.0;
   out_9216476143927273721[58] = 0.0;
   out_9216476143927273721[59] = 0.0;
   out_9216476143927273721[60] = 0.0;
   out_9216476143927273721[61] = 0.0;
   out_9216476143927273721[62] = 0.0;
   out_9216476143927273721[63] = 0.0;
   out_9216476143927273721[64] = 0.0;
   out_9216476143927273721[65] = 0.0;
   out_9216476143927273721[66] = 0.0;
   out_9216476143927273721[67] = 0.0;
   out_9216476143927273721[68] = 0.0;
   out_9216476143927273721[69] = 0.0;
   out_9216476143927273721[70] = 0.0;
   out_9216476143927273721[71] = 0.0;
   out_9216476143927273721[72] = 0.0;
   out_9216476143927273721[73] = 0.0;
   out_9216476143927273721[74] = 0.0;
   out_9216476143927273721[75] = 0.0;
   out_9216476143927273721[76] = 1.0;
   out_9216476143927273721[77] = 0.0;
   out_9216476143927273721[78] = 0.0;
   out_9216476143927273721[79] = 0.0;
   out_9216476143927273721[80] = 0.0;
   out_9216476143927273721[81] = 0.0;
   out_9216476143927273721[82] = 0.0;
   out_9216476143927273721[83] = 0.0;
   out_9216476143927273721[84] = 0.0;
   out_9216476143927273721[85] = 0.0;
   out_9216476143927273721[86] = 0.0;
   out_9216476143927273721[87] = 0.0;
   out_9216476143927273721[88] = 0.0;
   out_9216476143927273721[89] = 0.0;
   out_9216476143927273721[90] = 0.0;
   out_9216476143927273721[91] = 0.0;
   out_9216476143927273721[92] = 0.0;
   out_9216476143927273721[93] = 0.0;
   out_9216476143927273721[94] = 0.0;
   out_9216476143927273721[95] = 1.0;
   out_9216476143927273721[96] = 0.0;
   out_9216476143927273721[97] = 0.0;
   out_9216476143927273721[98] = 0.0;
   out_9216476143927273721[99] = 0.0;
   out_9216476143927273721[100] = 0.0;
   out_9216476143927273721[101] = 0.0;
   out_9216476143927273721[102] = 0.0;
   out_9216476143927273721[103] = 0.0;
   out_9216476143927273721[104] = 0.0;
   out_9216476143927273721[105] = 0.0;
   out_9216476143927273721[106] = 0.0;
   out_9216476143927273721[107] = 0.0;
   out_9216476143927273721[108] = 0.0;
   out_9216476143927273721[109] = 0.0;
   out_9216476143927273721[110] = 0.0;
   out_9216476143927273721[111] = 0.0;
   out_9216476143927273721[112] = 0.0;
   out_9216476143927273721[113] = 0.0;
   out_9216476143927273721[114] = 1.0;
   out_9216476143927273721[115] = 0.0;
   out_9216476143927273721[116] = 0.0;
   out_9216476143927273721[117] = 0.0;
   out_9216476143927273721[118] = 0.0;
   out_9216476143927273721[119] = 0.0;
   out_9216476143927273721[120] = 0.0;
   out_9216476143927273721[121] = 0.0;
   out_9216476143927273721[122] = 0.0;
   out_9216476143927273721[123] = 0.0;
   out_9216476143927273721[124] = 0.0;
   out_9216476143927273721[125] = 0.0;
   out_9216476143927273721[126] = 0.0;
   out_9216476143927273721[127] = 0.0;
   out_9216476143927273721[128] = 0.0;
   out_9216476143927273721[129] = 0.0;
   out_9216476143927273721[130] = 0.0;
   out_9216476143927273721[131] = 0.0;
   out_9216476143927273721[132] = 0.0;
   out_9216476143927273721[133] = 1.0;
   out_9216476143927273721[134] = 0.0;
   out_9216476143927273721[135] = 0.0;
   out_9216476143927273721[136] = 0.0;
   out_9216476143927273721[137] = 0.0;
   out_9216476143927273721[138] = 0.0;
   out_9216476143927273721[139] = 0.0;
   out_9216476143927273721[140] = 0.0;
   out_9216476143927273721[141] = 0.0;
   out_9216476143927273721[142] = 0.0;
   out_9216476143927273721[143] = 0.0;
   out_9216476143927273721[144] = 0.0;
   out_9216476143927273721[145] = 0.0;
   out_9216476143927273721[146] = 0.0;
   out_9216476143927273721[147] = 0.0;
   out_9216476143927273721[148] = 0.0;
   out_9216476143927273721[149] = 0.0;
   out_9216476143927273721[150] = 0.0;
   out_9216476143927273721[151] = 0.0;
   out_9216476143927273721[152] = 1.0;
   out_9216476143927273721[153] = 0.0;
   out_9216476143927273721[154] = 0.0;
   out_9216476143927273721[155] = 0.0;
   out_9216476143927273721[156] = 0.0;
   out_9216476143927273721[157] = 0.0;
   out_9216476143927273721[158] = 0.0;
   out_9216476143927273721[159] = 0.0;
   out_9216476143927273721[160] = 0.0;
   out_9216476143927273721[161] = 0.0;
   out_9216476143927273721[162] = 0.0;
   out_9216476143927273721[163] = 0.0;
   out_9216476143927273721[164] = 0.0;
   out_9216476143927273721[165] = 0.0;
   out_9216476143927273721[166] = 0.0;
   out_9216476143927273721[167] = 0.0;
   out_9216476143927273721[168] = 0.0;
   out_9216476143927273721[169] = 0.0;
   out_9216476143927273721[170] = 0.0;
   out_9216476143927273721[171] = 1.0;
   out_9216476143927273721[172] = 0.0;
   out_9216476143927273721[173] = 0.0;
   out_9216476143927273721[174] = 0.0;
   out_9216476143927273721[175] = 0.0;
   out_9216476143927273721[176] = 0.0;
   out_9216476143927273721[177] = 0.0;
   out_9216476143927273721[178] = 0.0;
   out_9216476143927273721[179] = 0.0;
   out_9216476143927273721[180] = 0.0;
   out_9216476143927273721[181] = 0.0;
   out_9216476143927273721[182] = 0.0;
   out_9216476143927273721[183] = 0.0;
   out_9216476143927273721[184] = 0.0;
   out_9216476143927273721[185] = 0.0;
   out_9216476143927273721[186] = 0.0;
   out_9216476143927273721[187] = 0.0;
   out_9216476143927273721[188] = 0.0;
   out_9216476143927273721[189] = 0.0;
   out_9216476143927273721[190] = 1.0;
   out_9216476143927273721[191] = 0.0;
   out_9216476143927273721[192] = 0.0;
   out_9216476143927273721[193] = 0.0;
   out_9216476143927273721[194] = 0.0;
   out_9216476143927273721[195] = 0.0;
   out_9216476143927273721[196] = 0.0;
   out_9216476143927273721[197] = 0.0;
   out_9216476143927273721[198] = 0.0;
   out_9216476143927273721[199] = 0.0;
   out_9216476143927273721[200] = 0.0;
   out_9216476143927273721[201] = 0.0;
   out_9216476143927273721[202] = 0.0;
   out_9216476143927273721[203] = 0.0;
   out_9216476143927273721[204] = 0.0;
   out_9216476143927273721[205] = 0.0;
   out_9216476143927273721[206] = 0.0;
   out_9216476143927273721[207] = 0.0;
   out_9216476143927273721[208] = 0.0;
   out_9216476143927273721[209] = 1.0;
   out_9216476143927273721[210] = 0.0;
   out_9216476143927273721[211] = 0.0;
   out_9216476143927273721[212] = 0.0;
   out_9216476143927273721[213] = 0.0;
   out_9216476143927273721[214] = 0.0;
   out_9216476143927273721[215] = 0.0;
   out_9216476143927273721[216] = 0.0;
   out_9216476143927273721[217] = 0.0;
   out_9216476143927273721[218] = 0.0;
   out_9216476143927273721[219] = 0.0;
   out_9216476143927273721[220] = 0.0;
   out_9216476143927273721[221] = 0.0;
   out_9216476143927273721[222] = 0.0;
   out_9216476143927273721[223] = 0.0;
   out_9216476143927273721[224] = 0.0;
   out_9216476143927273721[225] = 0.0;
   out_9216476143927273721[226] = 0.0;
   out_9216476143927273721[227] = 0.0;
   out_9216476143927273721[228] = 1.0;
   out_9216476143927273721[229] = 0.0;
   out_9216476143927273721[230] = 0.0;
   out_9216476143927273721[231] = 0.0;
   out_9216476143927273721[232] = 0.0;
   out_9216476143927273721[233] = 0.0;
   out_9216476143927273721[234] = 0.0;
   out_9216476143927273721[235] = 0.0;
   out_9216476143927273721[236] = 0.0;
   out_9216476143927273721[237] = 0.0;
   out_9216476143927273721[238] = 0.0;
   out_9216476143927273721[239] = 0.0;
   out_9216476143927273721[240] = 0.0;
   out_9216476143927273721[241] = 0.0;
   out_9216476143927273721[242] = 0.0;
   out_9216476143927273721[243] = 0.0;
   out_9216476143927273721[244] = 0.0;
   out_9216476143927273721[245] = 0.0;
   out_9216476143927273721[246] = 0.0;
   out_9216476143927273721[247] = 1.0;
   out_9216476143927273721[248] = 0.0;
   out_9216476143927273721[249] = 0.0;
   out_9216476143927273721[250] = 0.0;
   out_9216476143927273721[251] = 0.0;
   out_9216476143927273721[252] = 0.0;
   out_9216476143927273721[253] = 0.0;
   out_9216476143927273721[254] = 0.0;
   out_9216476143927273721[255] = 0.0;
   out_9216476143927273721[256] = 0.0;
   out_9216476143927273721[257] = 0.0;
   out_9216476143927273721[258] = 0.0;
   out_9216476143927273721[259] = 0.0;
   out_9216476143927273721[260] = 0.0;
   out_9216476143927273721[261] = 0.0;
   out_9216476143927273721[262] = 0.0;
   out_9216476143927273721[263] = 0.0;
   out_9216476143927273721[264] = 0.0;
   out_9216476143927273721[265] = 0.0;
   out_9216476143927273721[266] = 1.0;
   out_9216476143927273721[267] = 0.0;
   out_9216476143927273721[268] = 0.0;
   out_9216476143927273721[269] = 0.0;
   out_9216476143927273721[270] = 0.0;
   out_9216476143927273721[271] = 0.0;
   out_9216476143927273721[272] = 0.0;
   out_9216476143927273721[273] = 0.0;
   out_9216476143927273721[274] = 0.0;
   out_9216476143927273721[275] = 0.0;
   out_9216476143927273721[276] = 0.0;
   out_9216476143927273721[277] = 0.0;
   out_9216476143927273721[278] = 0.0;
   out_9216476143927273721[279] = 0.0;
   out_9216476143927273721[280] = 0.0;
   out_9216476143927273721[281] = 0.0;
   out_9216476143927273721[282] = 0.0;
   out_9216476143927273721[283] = 0.0;
   out_9216476143927273721[284] = 0.0;
   out_9216476143927273721[285] = 1.0;
   out_9216476143927273721[286] = 0.0;
   out_9216476143927273721[287] = 0.0;
   out_9216476143927273721[288] = 0.0;
   out_9216476143927273721[289] = 0.0;
   out_9216476143927273721[290] = 0.0;
   out_9216476143927273721[291] = 0.0;
   out_9216476143927273721[292] = 0.0;
   out_9216476143927273721[293] = 0.0;
   out_9216476143927273721[294] = 0.0;
   out_9216476143927273721[295] = 0.0;
   out_9216476143927273721[296] = 0.0;
   out_9216476143927273721[297] = 0.0;
   out_9216476143927273721[298] = 0.0;
   out_9216476143927273721[299] = 0.0;
   out_9216476143927273721[300] = 0.0;
   out_9216476143927273721[301] = 0.0;
   out_9216476143927273721[302] = 0.0;
   out_9216476143927273721[303] = 0.0;
   out_9216476143927273721[304] = 1.0;
   out_9216476143927273721[305] = 0.0;
   out_9216476143927273721[306] = 0.0;
   out_9216476143927273721[307] = 0.0;
   out_9216476143927273721[308] = 0.0;
   out_9216476143927273721[309] = 0.0;
   out_9216476143927273721[310] = 0.0;
   out_9216476143927273721[311] = 0.0;
   out_9216476143927273721[312] = 0.0;
   out_9216476143927273721[313] = 0.0;
   out_9216476143927273721[314] = 0.0;
   out_9216476143927273721[315] = 0.0;
   out_9216476143927273721[316] = 0.0;
   out_9216476143927273721[317] = 0.0;
   out_9216476143927273721[318] = 0.0;
   out_9216476143927273721[319] = 0.0;
   out_9216476143927273721[320] = 0.0;
   out_9216476143927273721[321] = 0.0;
   out_9216476143927273721[322] = 0.0;
   out_9216476143927273721[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_7769445860570950187) {
   out_7769445860570950187[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_7769445860570950187[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_7769445860570950187[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_7769445860570950187[3] = dt*state[12] + state[3];
   out_7769445860570950187[4] = dt*state[13] + state[4];
   out_7769445860570950187[5] = dt*state[14] + state[5];
   out_7769445860570950187[6] = state[6];
   out_7769445860570950187[7] = state[7];
   out_7769445860570950187[8] = state[8];
   out_7769445860570950187[9] = state[9];
   out_7769445860570950187[10] = state[10];
   out_7769445860570950187[11] = state[11];
   out_7769445860570950187[12] = state[12];
   out_7769445860570950187[13] = state[13];
   out_7769445860570950187[14] = state[14];
   out_7769445860570950187[15] = state[15];
   out_7769445860570950187[16] = state[16];
   out_7769445860570950187[17] = state[17];
}
void F_fun(double *state, double dt, double *out_4163924084603311387) {
   out_4163924084603311387[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4163924084603311387[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4163924084603311387[2] = 0;
   out_4163924084603311387[3] = 0;
   out_4163924084603311387[4] = 0;
   out_4163924084603311387[5] = 0;
   out_4163924084603311387[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4163924084603311387[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4163924084603311387[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4163924084603311387[9] = 0;
   out_4163924084603311387[10] = 0;
   out_4163924084603311387[11] = 0;
   out_4163924084603311387[12] = 0;
   out_4163924084603311387[13] = 0;
   out_4163924084603311387[14] = 0;
   out_4163924084603311387[15] = 0;
   out_4163924084603311387[16] = 0;
   out_4163924084603311387[17] = 0;
   out_4163924084603311387[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4163924084603311387[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4163924084603311387[20] = 0;
   out_4163924084603311387[21] = 0;
   out_4163924084603311387[22] = 0;
   out_4163924084603311387[23] = 0;
   out_4163924084603311387[24] = 0;
   out_4163924084603311387[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4163924084603311387[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4163924084603311387[27] = 0;
   out_4163924084603311387[28] = 0;
   out_4163924084603311387[29] = 0;
   out_4163924084603311387[30] = 0;
   out_4163924084603311387[31] = 0;
   out_4163924084603311387[32] = 0;
   out_4163924084603311387[33] = 0;
   out_4163924084603311387[34] = 0;
   out_4163924084603311387[35] = 0;
   out_4163924084603311387[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4163924084603311387[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4163924084603311387[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4163924084603311387[39] = 0;
   out_4163924084603311387[40] = 0;
   out_4163924084603311387[41] = 0;
   out_4163924084603311387[42] = 0;
   out_4163924084603311387[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4163924084603311387[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4163924084603311387[45] = 0;
   out_4163924084603311387[46] = 0;
   out_4163924084603311387[47] = 0;
   out_4163924084603311387[48] = 0;
   out_4163924084603311387[49] = 0;
   out_4163924084603311387[50] = 0;
   out_4163924084603311387[51] = 0;
   out_4163924084603311387[52] = 0;
   out_4163924084603311387[53] = 0;
   out_4163924084603311387[54] = 0;
   out_4163924084603311387[55] = 0;
   out_4163924084603311387[56] = 0;
   out_4163924084603311387[57] = 1;
   out_4163924084603311387[58] = 0;
   out_4163924084603311387[59] = 0;
   out_4163924084603311387[60] = 0;
   out_4163924084603311387[61] = 0;
   out_4163924084603311387[62] = 0;
   out_4163924084603311387[63] = 0;
   out_4163924084603311387[64] = 0;
   out_4163924084603311387[65] = 0;
   out_4163924084603311387[66] = dt;
   out_4163924084603311387[67] = 0;
   out_4163924084603311387[68] = 0;
   out_4163924084603311387[69] = 0;
   out_4163924084603311387[70] = 0;
   out_4163924084603311387[71] = 0;
   out_4163924084603311387[72] = 0;
   out_4163924084603311387[73] = 0;
   out_4163924084603311387[74] = 0;
   out_4163924084603311387[75] = 0;
   out_4163924084603311387[76] = 1;
   out_4163924084603311387[77] = 0;
   out_4163924084603311387[78] = 0;
   out_4163924084603311387[79] = 0;
   out_4163924084603311387[80] = 0;
   out_4163924084603311387[81] = 0;
   out_4163924084603311387[82] = 0;
   out_4163924084603311387[83] = 0;
   out_4163924084603311387[84] = 0;
   out_4163924084603311387[85] = dt;
   out_4163924084603311387[86] = 0;
   out_4163924084603311387[87] = 0;
   out_4163924084603311387[88] = 0;
   out_4163924084603311387[89] = 0;
   out_4163924084603311387[90] = 0;
   out_4163924084603311387[91] = 0;
   out_4163924084603311387[92] = 0;
   out_4163924084603311387[93] = 0;
   out_4163924084603311387[94] = 0;
   out_4163924084603311387[95] = 1;
   out_4163924084603311387[96] = 0;
   out_4163924084603311387[97] = 0;
   out_4163924084603311387[98] = 0;
   out_4163924084603311387[99] = 0;
   out_4163924084603311387[100] = 0;
   out_4163924084603311387[101] = 0;
   out_4163924084603311387[102] = 0;
   out_4163924084603311387[103] = 0;
   out_4163924084603311387[104] = dt;
   out_4163924084603311387[105] = 0;
   out_4163924084603311387[106] = 0;
   out_4163924084603311387[107] = 0;
   out_4163924084603311387[108] = 0;
   out_4163924084603311387[109] = 0;
   out_4163924084603311387[110] = 0;
   out_4163924084603311387[111] = 0;
   out_4163924084603311387[112] = 0;
   out_4163924084603311387[113] = 0;
   out_4163924084603311387[114] = 1;
   out_4163924084603311387[115] = 0;
   out_4163924084603311387[116] = 0;
   out_4163924084603311387[117] = 0;
   out_4163924084603311387[118] = 0;
   out_4163924084603311387[119] = 0;
   out_4163924084603311387[120] = 0;
   out_4163924084603311387[121] = 0;
   out_4163924084603311387[122] = 0;
   out_4163924084603311387[123] = 0;
   out_4163924084603311387[124] = 0;
   out_4163924084603311387[125] = 0;
   out_4163924084603311387[126] = 0;
   out_4163924084603311387[127] = 0;
   out_4163924084603311387[128] = 0;
   out_4163924084603311387[129] = 0;
   out_4163924084603311387[130] = 0;
   out_4163924084603311387[131] = 0;
   out_4163924084603311387[132] = 0;
   out_4163924084603311387[133] = 1;
   out_4163924084603311387[134] = 0;
   out_4163924084603311387[135] = 0;
   out_4163924084603311387[136] = 0;
   out_4163924084603311387[137] = 0;
   out_4163924084603311387[138] = 0;
   out_4163924084603311387[139] = 0;
   out_4163924084603311387[140] = 0;
   out_4163924084603311387[141] = 0;
   out_4163924084603311387[142] = 0;
   out_4163924084603311387[143] = 0;
   out_4163924084603311387[144] = 0;
   out_4163924084603311387[145] = 0;
   out_4163924084603311387[146] = 0;
   out_4163924084603311387[147] = 0;
   out_4163924084603311387[148] = 0;
   out_4163924084603311387[149] = 0;
   out_4163924084603311387[150] = 0;
   out_4163924084603311387[151] = 0;
   out_4163924084603311387[152] = 1;
   out_4163924084603311387[153] = 0;
   out_4163924084603311387[154] = 0;
   out_4163924084603311387[155] = 0;
   out_4163924084603311387[156] = 0;
   out_4163924084603311387[157] = 0;
   out_4163924084603311387[158] = 0;
   out_4163924084603311387[159] = 0;
   out_4163924084603311387[160] = 0;
   out_4163924084603311387[161] = 0;
   out_4163924084603311387[162] = 0;
   out_4163924084603311387[163] = 0;
   out_4163924084603311387[164] = 0;
   out_4163924084603311387[165] = 0;
   out_4163924084603311387[166] = 0;
   out_4163924084603311387[167] = 0;
   out_4163924084603311387[168] = 0;
   out_4163924084603311387[169] = 0;
   out_4163924084603311387[170] = 0;
   out_4163924084603311387[171] = 1;
   out_4163924084603311387[172] = 0;
   out_4163924084603311387[173] = 0;
   out_4163924084603311387[174] = 0;
   out_4163924084603311387[175] = 0;
   out_4163924084603311387[176] = 0;
   out_4163924084603311387[177] = 0;
   out_4163924084603311387[178] = 0;
   out_4163924084603311387[179] = 0;
   out_4163924084603311387[180] = 0;
   out_4163924084603311387[181] = 0;
   out_4163924084603311387[182] = 0;
   out_4163924084603311387[183] = 0;
   out_4163924084603311387[184] = 0;
   out_4163924084603311387[185] = 0;
   out_4163924084603311387[186] = 0;
   out_4163924084603311387[187] = 0;
   out_4163924084603311387[188] = 0;
   out_4163924084603311387[189] = 0;
   out_4163924084603311387[190] = 1;
   out_4163924084603311387[191] = 0;
   out_4163924084603311387[192] = 0;
   out_4163924084603311387[193] = 0;
   out_4163924084603311387[194] = 0;
   out_4163924084603311387[195] = 0;
   out_4163924084603311387[196] = 0;
   out_4163924084603311387[197] = 0;
   out_4163924084603311387[198] = 0;
   out_4163924084603311387[199] = 0;
   out_4163924084603311387[200] = 0;
   out_4163924084603311387[201] = 0;
   out_4163924084603311387[202] = 0;
   out_4163924084603311387[203] = 0;
   out_4163924084603311387[204] = 0;
   out_4163924084603311387[205] = 0;
   out_4163924084603311387[206] = 0;
   out_4163924084603311387[207] = 0;
   out_4163924084603311387[208] = 0;
   out_4163924084603311387[209] = 1;
   out_4163924084603311387[210] = 0;
   out_4163924084603311387[211] = 0;
   out_4163924084603311387[212] = 0;
   out_4163924084603311387[213] = 0;
   out_4163924084603311387[214] = 0;
   out_4163924084603311387[215] = 0;
   out_4163924084603311387[216] = 0;
   out_4163924084603311387[217] = 0;
   out_4163924084603311387[218] = 0;
   out_4163924084603311387[219] = 0;
   out_4163924084603311387[220] = 0;
   out_4163924084603311387[221] = 0;
   out_4163924084603311387[222] = 0;
   out_4163924084603311387[223] = 0;
   out_4163924084603311387[224] = 0;
   out_4163924084603311387[225] = 0;
   out_4163924084603311387[226] = 0;
   out_4163924084603311387[227] = 0;
   out_4163924084603311387[228] = 1;
   out_4163924084603311387[229] = 0;
   out_4163924084603311387[230] = 0;
   out_4163924084603311387[231] = 0;
   out_4163924084603311387[232] = 0;
   out_4163924084603311387[233] = 0;
   out_4163924084603311387[234] = 0;
   out_4163924084603311387[235] = 0;
   out_4163924084603311387[236] = 0;
   out_4163924084603311387[237] = 0;
   out_4163924084603311387[238] = 0;
   out_4163924084603311387[239] = 0;
   out_4163924084603311387[240] = 0;
   out_4163924084603311387[241] = 0;
   out_4163924084603311387[242] = 0;
   out_4163924084603311387[243] = 0;
   out_4163924084603311387[244] = 0;
   out_4163924084603311387[245] = 0;
   out_4163924084603311387[246] = 0;
   out_4163924084603311387[247] = 1;
   out_4163924084603311387[248] = 0;
   out_4163924084603311387[249] = 0;
   out_4163924084603311387[250] = 0;
   out_4163924084603311387[251] = 0;
   out_4163924084603311387[252] = 0;
   out_4163924084603311387[253] = 0;
   out_4163924084603311387[254] = 0;
   out_4163924084603311387[255] = 0;
   out_4163924084603311387[256] = 0;
   out_4163924084603311387[257] = 0;
   out_4163924084603311387[258] = 0;
   out_4163924084603311387[259] = 0;
   out_4163924084603311387[260] = 0;
   out_4163924084603311387[261] = 0;
   out_4163924084603311387[262] = 0;
   out_4163924084603311387[263] = 0;
   out_4163924084603311387[264] = 0;
   out_4163924084603311387[265] = 0;
   out_4163924084603311387[266] = 1;
   out_4163924084603311387[267] = 0;
   out_4163924084603311387[268] = 0;
   out_4163924084603311387[269] = 0;
   out_4163924084603311387[270] = 0;
   out_4163924084603311387[271] = 0;
   out_4163924084603311387[272] = 0;
   out_4163924084603311387[273] = 0;
   out_4163924084603311387[274] = 0;
   out_4163924084603311387[275] = 0;
   out_4163924084603311387[276] = 0;
   out_4163924084603311387[277] = 0;
   out_4163924084603311387[278] = 0;
   out_4163924084603311387[279] = 0;
   out_4163924084603311387[280] = 0;
   out_4163924084603311387[281] = 0;
   out_4163924084603311387[282] = 0;
   out_4163924084603311387[283] = 0;
   out_4163924084603311387[284] = 0;
   out_4163924084603311387[285] = 1;
   out_4163924084603311387[286] = 0;
   out_4163924084603311387[287] = 0;
   out_4163924084603311387[288] = 0;
   out_4163924084603311387[289] = 0;
   out_4163924084603311387[290] = 0;
   out_4163924084603311387[291] = 0;
   out_4163924084603311387[292] = 0;
   out_4163924084603311387[293] = 0;
   out_4163924084603311387[294] = 0;
   out_4163924084603311387[295] = 0;
   out_4163924084603311387[296] = 0;
   out_4163924084603311387[297] = 0;
   out_4163924084603311387[298] = 0;
   out_4163924084603311387[299] = 0;
   out_4163924084603311387[300] = 0;
   out_4163924084603311387[301] = 0;
   out_4163924084603311387[302] = 0;
   out_4163924084603311387[303] = 0;
   out_4163924084603311387[304] = 1;
   out_4163924084603311387[305] = 0;
   out_4163924084603311387[306] = 0;
   out_4163924084603311387[307] = 0;
   out_4163924084603311387[308] = 0;
   out_4163924084603311387[309] = 0;
   out_4163924084603311387[310] = 0;
   out_4163924084603311387[311] = 0;
   out_4163924084603311387[312] = 0;
   out_4163924084603311387[313] = 0;
   out_4163924084603311387[314] = 0;
   out_4163924084603311387[315] = 0;
   out_4163924084603311387[316] = 0;
   out_4163924084603311387[317] = 0;
   out_4163924084603311387[318] = 0;
   out_4163924084603311387[319] = 0;
   out_4163924084603311387[320] = 0;
   out_4163924084603311387[321] = 0;
   out_4163924084603311387[322] = 0;
   out_4163924084603311387[323] = 1;
}
void h_4(double *state, double *unused, double *out_1055624249599892189) {
   out_1055624249599892189[0] = state[6] + state[9];
   out_1055624249599892189[1] = state[7] + state[10];
   out_1055624249599892189[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_5444668934083366149) {
   out_5444668934083366149[0] = 0;
   out_5444668934083366149[1] = 0;
   out_5444668934083366149[2] = 0;
   out_5444668934083366149[3] = 0;
   out_5444668934083366149[4] = 0;
   out_5444668934083366149[5] = 0;
   out_5444668934083366149[6] = 1;
   out_5444668934083366149[7] = 0;
   out_5444668934083366149[8] = 0;
   out_5444668934083366149[9] = 1;
   out_5444668934083366149[10] = 0;
   out_5444668934083366149[11] = 0;
   out_5444668934083366149[12] = 0;
   out_5444668934083366149[13] = 0;
   out_5444668934083366149[14] = 0;
   out_5444668934083366149[15] = 0;
   out_5444668934083366149[16] = 0;
   out_5444668934083366149[17] = 0;
   out_5444668934083366149[18] = 0;
   out_5444668934083366149[19] = 0;
   out_5444668934083366149[20] = 0;
   out_5444668934083366149[21] = 0;
   out_5444668934083366149[22] = 0;
   out_5444668934083366149[23] = 0;
   out_5444668934083366149[24] = 0;
   out_5444668934083366149[25] = 1;
   out_5444668934083366149[26] = 0;
   out_5444668934083366149[27] = 0;
   out_5444668934083366149[28] = 1;
   out_5444668934083366149[29] = 0;
   out_5444668934083366149[30] = 0;
   out_5444668934083366149[31] = 0;
   out_5444668934083366149[32] = 0;
   out_5444668934083366149[33] = 0;
   out_5444668934083366149[34] = 0;
   out_5444668934083366149[35] = 0;
   out_5444668934083366149[36] = 0;
   out_5444668934083366149[37] = 0;
   out_5444668934083366149[38] = 0;
   out_5444668934083366149[39] = 0;
   out_5444668934083366149[40] = 0;
   out_5444668934083366149[41] = 0;
   out_5444668934083366149[42] = 0;
   out_5444668934083366149[43] = 0;
   out_5444668934083366149[44] = 1;
   out_5444668934083366149[45] = 0;
   out_5444668934083366149[46] = 0;
   out_5444668934083366149[47] = 1;
   out_5444668934083366149[48] = 0;
   out_5444668934083366149[49] = 0;
   out_5444668934083366149[50] = 0;
   out_5444668934083366149[51] = 0;
   out_5444668934083366149[52] = 0;
   out_5444668934083366149[53] = 0;
}
void h_10(double *state, double *unused, double *out_3357050007149611070) {
   out_3357050007149611070[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_3357050007149611070[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_3357050007149611070[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_7866112443117830443) {
   out_7866112443117830443[0] = 0;
   out_7866112443117830443[1] = 9.8100000000000005*cos(state[1]);
   out_7866112443117830443[2] = 0;
   out_7866112443117830443[3] = 0;
   out_7866112443117830443[4] = -state[8];
   out_7866112443117830443[5] = state[7];
   out_7866112443117830443[6] = 0;
   out_7866112443117830443[7] = state[5];
   out_7866112443117830443[8] = -state[4];
   out_7866112443117830443[9] = 0;
   out_7866112443117830443[10] = 0;
   out_7866112443117830443[11] = 0;
   out_7866112443117830443[12] = 1;
   out_7866112443117830443[13] = 0;
   out_7866112443117830443[14] = 0;
   out_7866112443117830443[15] = 1;
   out_7866112443117830443[16] = 0;
   out_7866112443117830443[17] = 0;
   out_7866112443117830443[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_7866112443117830443[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_7866112443117830443[20] = 0;
   out_7866112443117830443[21] = state[8];
   out_7866112443117830443[22] = 0;
   out_7866112443117830443[23] = -state[6];
   out_7866112443117830443[24] = -state[5];
   out_7866112443117830443[25] = 0;
   out_7866112443117830443[26] = state[3];
   out_7866112443117830443[27] = 0;
   out_7866112443117830443[28] = 0;
   out_7866112443117830443[29] = 0;
   out_7866112443117830443[30] = 0;
   out_7866112443117830443[31] = 1;
   out_7866112443117830443[32] = 0;
   out_7866112443117830443[33] = 0;
   out_7866112443117830443[34] = 1;
   out_7866112443117830443[35] = 0;
   out_7866112443117830443[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_7866112443117830443[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_7866112443117830443[38] = 0;
   out_7866112443117830443[39] = -state[7];
   out_7866112443117830443[40] = state[6];
   out_7866112443117830443[41] = 0;
   out_7866112443117830443[42] = state[4];
   out_7866112443117830443[43] = -state[3];
   out_7866112443117830443[44] = 0;
   out_7866112443117830443[45] = 0;
   out_7866112443117830443[46] = 0;
   out_7866112443117830443[47] = 0;
   out_7866112443117830443[48] = 0;
   out_7866112443117830443[49] = 0;
   out_7866112443117830443[50] = 1;
   out_7866112443117830443[51] = 0;
   out_7866112443117830443[52] = 0;
   out_7866112443117830443[53] = 1;
}
void h_13(double *state, double *unused, double *out_6583273033262105881) {
   out_6583273033262105881[0] = state[3];
   out_6583273033262105881[1] = state[4];
   out_6583273033262105881[2] = state[5];
}
void H_13(double *state, double *unused, double *out_4880067014401522045) {
   out_4880067014401522045[0] = 0;
   out_4880067014401522045[1] = 0;
   out_4880067014401522045[2] = 0;
   out_4880067014401522045[3] = 1;
   out_4880067014401522045[4] = 0;
   out_4880067014401522045[5] = 0;
   out_4880067014401522045[6] = 0;
   out_4880067014401522045[7] = 0;
   out_4880067014401522045[8] = 0;
   out_4880067014401522045[9] = 0;
   out_4880067014401522045[10] = 0;
   out_4880067014401522045[11] = 0;
   out_4880067014401522045[12] = 0;
   out_4880067014401522045[13] = 0;
   out_4880067014401522045[14] = 0;
   out_4880067014401522045[15] = 0;
   out_4880067014401522045[16] = 0;
   out_4880067014401522045[17] = 0;
   out_4880067014401522045[18] = 0;
   out_4880067014401522045[19] = 0;
   out_4880067014401522045[20] = 0;
   out_4880067014401522045[21] = 0;
   out_4880067014401522045[22] = 1;
   out_4880067014401522045[23] = 0;
   out_4880067014401522045[24] = 0;
   out_4880067014401522045[25] = 0;
   out_4880067014401522045[26] = 0;
   out_4880067014401522045[27] = 0;
   out_4880067014401522045[28] = 0;
   out_4880067014401522045[29] = 0;
   out_4880067014401522045[30] = 0;
   out_4880067014401522045[31] = 0;
   out_4880067014401522045[32] = 0;
   out_4880067014401522045[33] = 0;
   out_4880067014401522045[34] = 0;
   out_4880067014401522045[35] = 0;
   out_4880067014401522045[36] = 0;
   out_4880067014401522045[37] = 0;
   out_4880067014401522045[38] = 0;
   out_4880067014401522045[39] = 0;
   out_4880067014401522045[40] = 0;
   out_4880067014401522045[41] = 1;
   out_4880067014401522045[42] = 0;
   out_4880067014401522045[43] = 0;
   out_4880067014401522045[44] = 0;
   out_4880067014401522045[45] = 0;
   out_4880067014401522045[46] = 0;
   out_4880067014401522045[47] = 0;
   out_4880067014401522045[48] = 0;
   out_4880067014401522045[49] = 0;
   out_4880067014401522045[50] = 0;
   out_4880067014401522045[51] = 0;
   out_4880067014401522045[52] = 0;
   out_4880067014401522045[53] = 0;
}
void h_14(double *state, double *unused, double *out_2403391669474631888) {
   out_2403391669474631888[0] = state[6];
   out_2403391669474631888[1] = state[7];
   out_2403391669474631888[2] = state[8];
}
void H_14(double *state, double *unused, double *out_8527457366378738445) {
   out_8527457366378738445[0] = 0;
   out_8527457366378738445[1] = 0;
   out_8527457366378738445[2] = 0;
   out_8527457366378738445[3] = 0;
   out_8527457366378738445[4] = 0;
   out_8527457366378738445[5] = 0;
   out_8527457366378738445[6] = 1;
   out_8527457366378738445[7] = 0;
   out_8527457366378738445[8] = 0;
   out_8527457366378738445[9] = 0;
   out_8527457366378738445[10] = 0;
   out_8527457366378738445[11] = 0;
   out_8527457366378738445[12] = 0;
   out_8527457366378738445[13] = 0;
   out_8527457366378738445[14] = 0;
   out_8527457366378738445[15] = 0;
   out_8527457366378738445[16] = 0;
   out_8527457366378738445[17] = 0;
   out_8527457366378738445[18] = 0;
   out_8527457366378738445[19] = 0;
   out_8527457366378738445[20] = 0;
   out_8527457366378738445[21] = 0;
   out_8527457366378738445[22] = 0;
   out_8527457366378738445[23] = 0;
   out_8527457366378738445[24] = 0;
   out_8527457366378738445[25] = 1;
   out_8527457366378738445[26] = 0;
   out_8527457366378738445[27] = 0;
   out_8527457366378738445[28] = 0;
   out_8527457366378738445[29] = 0;
   out_8527457366378738445[30] = 0;
   out_8527457366378738445[31] = 0;
   out_8527457366378738445[32] = 0;
   out_8527457366378738445[33] = 0;
   out_8527457366378738445[34] = 0;
   out_8527457366378738445[35] = 0;
   out_8527457366378738445[36] = 0;
   out_8527457366378738445[37] = 0;
   out_8527457366378738445[38] = 0;
   out_8527457366378738445[39] = 0;
   out_8527457366378738445[40] = 0;
   out_8527457366378738445[41] = 0;
   out_8527457366378738445[42] = 0;
   out_8527457366378738445[43] = 0;
   out_8527457366378738445[44] = 1;
   out_8527457366378738445[45] = 0;
   out_8527457366378738445[46] = 0;
   out_8527457366378738445[47] = 0;
   out_8527457366378738445[48] = 0;
   out_8527457366378738445[49] = 0;
   out_8527457366378738445[50] = 0;
   out_8527457366378738445[51] = 0;
   out_8527457366378738445[52] = 0;
   out_8527457366378738445[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_785966784861286404) {
  err_fun(nom_x, delta_x, out_785966784861286404);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6478157856702096281) {
  inv_err_fun(nom_x, true_x, out_6478157856702096281);
}
void pose_H_mod_fun(double *state, double *out_9216476143927273721) {
  H_mod_fun(state, out_9216476143927273721);
}
void pose_f_fun(double *state, double dt, double *out_7769445860570950187) {
  f_fun(state,  dt, out_7769445860570950187);
}
void pose_F_fun(double *state, double dt, double *out_4163924084603311387) {
  F_fun(state,  dt, out_4163924084603311387);
}
void pose_h_4(double *state, double *unused, double *out_1055624249599892189) {
  h_4(state, unused, out_1055624249599892189);
}
void pose_H_4(double *state, double *unused, double *out_5444668934083366149) {
  H_4(state, unused, out_5444668934083366149);
}
void pose_h_10(double *state, double *unused, double *out_3357050007149611070) {
  h_10(state, unused, out_3357050007149611070);
}
void pose_H_10(double *state, double *unused, double *out_7866112443117830443) {
  H_10(state, unused, out_7866112443117830443);
}
void pose_h_13(double *state, double *unused, double *out_6583273033262105881) {
  h_13(state, unused, out_6583273033262105881);
}
void pose_H_13(double *state, double *unused, double *out_4880067014401522045) {
  H_13(state, unused, out_4880067014401522045);
}
void pose_h_14(double *state, double *unused, double *out_2403391669474631888) {
  h_14(state, unused, out_2403391669474631888);
}
void pose_H_14(double *state, double *unused, double *out_8527457366378738445) {
  H_14(state, unused, out_8527457366378738445);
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
