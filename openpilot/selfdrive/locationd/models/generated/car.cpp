#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_7271672378497913228) {
   out_7271672378497913228[0] = delta_x[0] + nom_x[0];
   out_7271672378497913228[1] = delta_x[1] + nom_x[1];
   out_7271672378497913228[2] = delta_x[2] + nom_x[2];
   out_7271672378497913228[3] = delta_x[3] + nom_x[3];
   out_7271672378497913228[4] = delta_x[4] + nom_x[4];
   out_7271672378497913228[5] = delta_x[5] + nom_x[5];
   out_7271672378497913228[6] = delta_x[6] + nom_x[6];
   out_7271672378497913228[7] = delta_x[7] + nom_x[7];
   out_7271672378497913228[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_2138980085586908190) {
   out_2138980085586908190[0] = -nom_x[0] + true_x[0];
   out_2138980085586908190[1] = -nom_x[1] + true_x[1];
   out_2138980085586908190[2] = -nom_x[2] + true_x[2];
   out_2138980085586908190[3] = -nom_x[3] + true_x[3];
   out_2138980085586908190[4] = -nom_x[4] + true_x[4];
   out_2138980085586908190[5] = -nom_x[5] + true_x[5];
   out_2138980085586908190[6] = -nom_x[6] + true_x[6];
   out_2138980085586908190[7] = -nom_x[7] + true_x[7];
   out_2138980085586908190[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_3763507447282318499) {
   out_3763507447282318499[0] = 1.0;
   out_3763507447282318499[1] = 0.0;
   out_3763507447282318499[2] = 0.0;
   out_3763507447282318499[3] = 0.0;
   out_3763507447282318499[4] = 0.0;
   out_3763507447282318499[5] = 0.0;
   out_3763507447282318499[6] = 0.0;
   out_3763507447282318499[7] = 0.0;
   out_3763507447282318499[8] = 0.0;
   out_3763507447282318499[9] = 0.0;
   out_3763507447282318499[10] = 1.0;
   out_3763507447282318499[11] = 0.0;
   out_3763507447282318499[12] = 0.0;
   out_3763507447282318499[13] = 0.0;
   out_3763507447282318499[14] = 0.0;
   out_3763507447282318499[15] = 0.0;
   out_3763507447282318499[16] = 0.0;
   out_3763507447282318499[17] = 0.0;
   out_3763507447282318499[18] = 0.0;
   out_3763507447282318499[19] = 0.0;
   out_3763507447282318499[20] = 1.0;
   out_3763507447282318499[21] = 0.0;
   out_3763507447282318499[22] = 0.0;
   out_3763507447282318499[23] = 0.0;
   out_3763507447282318499[24] = 0.0;
   out_3763507447282318499[25] = 0.0;
   out_3763507447282318499[26] = 0.0;
   out_3763507447282318499[27] = 0.0;
   out_3763507447282318499[28] = 0.0;
   out_3763507447282318499[29] = 0.0;
   out_3763507447282318499[30] = 1.0;
   out_3763507447282318499[31] = 0.0;
   out_3763507447282318499[32] = 0.0;
   out_3763507447282318499[33] = 0.0;
   out_3763507447282318499[34] = 0.0;
   out_3763507447282318499[35] = 0.0;
   out_3763507447282318499[36] = 0.0;
   out_3763507447282318499[37] = 0.0;
   out_3763507447282318499[38] = 0.0;
   out_3763507447282318499[39] = 0.0;
   out_3763507447282318499[40] = 1.0;
   out_3763507447282318499[41] = 0.0;
   out_3763507447282318499[42] = 0.0;
   out_3763507447282318499[43] = 0.0;
   out_3763507447282318499[44] = 0.0;
   out_3763507447282318499[45] = 0.0;
   out_3763507447282318499[46] = 0.0;
   out_3763507447282318499[47] = 0.0;
   out_3763507447282318499[48] = 0.0;
   out_3763507447282318499[49] = 0.0;
   out_3763507447282318499[50] = 1.0;
   out_3763507447282318499[51] = 0.0;
   out_3763507447282318499[52] = 0.0;
   out_3763507447282318499[53] = 0.0;
   out_3763507447282318499[54] = 0.0;
   out_3763507447282318499[55] = 0.0;
   out_3763507447282318499[56] = 0.0;
   out_3763507447282318499[57] = 0.0;
   out_3763507447282318499[58] = 0.0;
   out_3763507447282318499[59] = 0.0;
   out_3763507447282318499[60] = 1.0;
   out_3763507447282318499[61] = 0.0;
   out_3763507447282318499[62] = 0.0;
   out_3763507447282318499[63] = 0.0;
   out_3763507447282318499[64] = 0.0;
   out_3763507447282318499[65] = 0.0;
   out_3763507447282318499[66] = 0.0;
   out_3763507447282318499[67] = 0.0;
   out_3763507447282318499[68] = 0.0;
   out_3763507447282318499[69] = 0.0;
   out_3763507447282318499[70] = 1.0;
   out_3763507447282318499[71] = 0.0;
   out_3763507447282318499[72] = 0.0;
   out_3763507447282318499[73] = 0.0;
   out_3763507447282318499[74] = 0.0;
   out_3763507447282318499[75] = 0.0;
   out_3763507447282318499[76] = 0.0;
   out_3763507447282318499[77] = 0.0;
   out_3763507447282318499[78] = 0.0;
   out_3763507447282318499[79] = 0.0;
   out_3763507447282318499[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_2929266998407164463) {
   out_2929266998407164463[0] = state[0];
   out_2929266998407164463[1] = state[1];
   out_2929266998407164463[2] = state[2];
   out_2929266998407164463[3] = state[3];
   out_2929266998407164463[4] = state[4];
   out_2929266998407164463[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_2929266998407164463[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_2929266998407164463[7] = state[7];
   out_2929266998407164463[8] = state[8];
}
void F_fun(double *state, double dt, double *out_6609195329568502391) {
   out_6609195329568502391[0] = 1;
   out_6609195329568502391[1] = 0;
   out_6609195329568502391[2] = 0;
   out_6609195329568502391[3] = 0;
   out_6609195329568502391[4] = 0;
   out_6609195329568502391[5] = 0;
   out_6609195329568502391[6] = 0;
   out_6609195329568502391[7] = 0;
   out_6609195329568502391[8] = 0;
   out_6609195329568502391[9] = 0;
   out_6609195329568502391[10] = 1;
   out_6609195329568502391[11] = 0;
   out_6609195329568502391[12] = 0;
   out_6609195329568502391[13] = 0;
   out_6609195329568502391[14] = 0;
   out_6609195329568502391[15] = 0;
   out_6609195329568502391[16] = 0;
   out_6609195329568502391[17] = 0;
   out_6609195329568502391[18] = 0;
   out_6609195329568502391[19] = 0;
   out_6609195329568502391[20] = 1;
   out_6609195329568502391[21] = 0;
   out_6609195329568502391[22] = 0;
   out_6609195329568502391[23] = 0;
   out_6609195329568502391[24] = 0;
   out_6609195329568502391[25] = 0;
   out_6609195329568502391[26] = 0;
   out_6609195329568502391[27] = 0;
   out_6609195329568502391[28] = 0;
   out_6609195329568502391[29] = 0;
   out_6609195329568502391[30] = 1;
   out_6609195329568502391[31] = 0;
   out_6609195329568502391[32] = 0;
   out_6609195329568502391[33] = 0;
   out_6609195329568502391[34] = 0;
   out_6609195329568502391[35] = 0;
   out_6609195329568502391[36] = 0;
   out_6609195329568502391[37] = 0;
   out_6609195329568502391[38] = 0;
   out_6609195329568502391[39] = 0;
   out_6609195329568502391[40] = 1;
   out_6609195329568502391[41] = 0;
   out_6609195329568502391[42] = 0;
   out_6609195329568502391[43] = 0;
   out_6609195329568502391[44] = 0;
   out_6609195329568502391[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_6609195329568502391[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_6609195329568502391[47] = -dt*stiffness_front*state[0]/state[1];
   out_6609195329568502391[48] = -dt*stiffness_front*state[0]/state[1];
   out_6609195329568502391[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_6609195329568502391[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_6609195329568502391[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_6609195329568502391[52] = dt*stiffness_front*state[0]/state[1];
   out_6609195329568502391[53] = -9.8100000000000005*dt;
   out_6609195329568502391[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_6609195329568502391[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_6609195329568502391[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6609195329568502391[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6609195329568502391[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_6609195329568502391[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_6609195329568502391[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_6609195329568502391[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6609195329568502391[62] = 0;
   out_6609195329568502391[63] = 0;
   out_6609195329568502391[64] = 0;
   out_6609195329568502391[65] = 0;
   out_6609195329568502391[66] = 0;
   out_6609195329568502391[67] = 0;
   out_6609195329568502391[68] = 0;
   out_6609195329568502391[69] = 0;
   out_6609195329568502391[70] = 1;
   out_6609195329568502391[71] = 0;
   out_6609195329568502391[72] = 0;
   out_6609195329568502391[73] = 0;
   out_6609195329568502391[74] = 0;
   out_6609195329568502391[75] = 0;
   out_6609195329568502391[76] = 0;
   out_6609195329568502391[77] = 0;
   out_6609195329568502391[78] = 0;
   out_6609195329568502391[79] = 0;
   out_6609195329568502391[80] = 1;
}
void h_25(double *state, double *unused, double *out_6162947231673753018) {
   out_6162947231673753018[0] = state[6];
}
void H_25(double *state, double *unused, double *out_7286488097271810176) {
   out_7286488097271810176[0] = 0;
   out_7286488097271810176[1] = 0;
   out_7286488097271810176[2] = 0;
   out_7286488097271810176[3] = 0;
   out_7286488097271810176[4] = 0;
   out_7286488097271810176[5] = 0;
   out_7286488097271810176[6] = 1;
   out_7286488097271810176[7] = 0;
   out_7286488097271810176[8] = 0;
}
void h_24(double *state, double *unused, double *out_5561331608595623694) {
   out_5561331608595623694[0] = state[4];
   out_5561331608595623694[1] = state[5];
}
void H_24(double *state, double *unused, double *out_6816030615228471452) {
   out_6816030615228471452[0] = 0;
   out_6816030615228471452[1] = 0;
   out_6816030615228471452[2] = 0;
   out_6816030615228471452[3] = 0;
   out_6816030615228471452[4] = 1;
   out_6816030615228471452[5] = 0;
   out_6816030615228471452[6] = 0;
   out_6816030615228471452[7] = 0;
   out_6816030615228471452[8] = 0;
   out_6816030615228471452[9] = 0;
   out_6816030615228471452[10] = 0;
   out_6816030615228471452[11] = 0;
   out_6816030615228471452[12] = 0;
   out_6816030615228471452[13] = 0;
   out_6816030615228471452[14] = 1;
   out_6816030615228471452[15] = 0;
   out_6816030615228471452[16] = 0;
   out_6816030615228471452[17] = 0;
}
void h_30(double *state, double *unused, double *out_848339182984767811) {
   out_848339182984767811[0] = state[4];
}
void H_30(double *state, double *unused, double *out_7157149150128570106) {
   out_7157149150128570106[0] = 0;
   out_7157149150128570106[1] = 0;
   out_7157149150128570106[2] = 0;
   out_7157149150128570106[3] = 0;
   out_7157149150128570106[4] = 1;
   out_7157149150128570106[5] = 0;
   out_7157149150128570106[6] = 0;
   out_7157149150128570106[7] = 0;
   out_7157149150128570106[8] = 0;
}
void h_26(double *state, double *unused, double *out_511288348024602017) {
   out_511288348024602017[0] = state[7];
}
void H_26(double *state, double *unused, double *out_3544984778397753952) {
   out_3544984778397753952[0] = 0;
   out_3544984778397753952[1] = 0;
   out_3544984778397753952[2] = 0;
   out_3544984778397753952[3] = 0;
   out_3544984778397753952[4] = 0;
   out_3544984778397753952[5] = 0;
   out_3544984778397753952[6] = 0;
   out_3544984778397753952[7] = 1;
   out_3544984778397753952[8] = 0;
}
void h_27(double *state, double *unused, double *out_7106457084575415453) {
   out_7106457084575415453[0] = state[3];
}
void H_27(double *state, double *unused, double *out_4982385838328145195) {
   out_4982385838328145195[0] = 0;
   out_4982385838328145195[1] = 0;
   out_4982385838328145195[2] = 0;
   out_4982385838328145195[3] = 1;
   out_4982385838328145195[4] = 0;
   out_4982385838328145195[5] = 0;
   out_4982385838328145195[6] = 0;
   out_4982385838328145195[7] = 0;
   out_4982385838328145195[8] = 0;
}
void h_29(double *state, double *unused, double *out_4905669076053949017) {
   out_4905669076053949017[0] = state[1];
}
void H_29(double *state, double *unused, double *out_7667380494442962290) {
   out_7667380494442962290[0] = 0;
   out_7667380494442962290[1] = 1;
   out_7667380494442962290[2] = 0;
   out_7667380494442962290[3] = 0;
   out_7667380494442962290[4] = 0;
   out_7667380494442962290[5] = 0;
   out_7667380494442962290[6] = 0;
   out_7667380494442962290[7] = 0;
   out_7667380494442962290[8] = 0;
}
void h_28(double *state, double *unused, double *out_4337524285341070384) {
   out_4337524285341070384[0] = state[0];
}
void H_28(double *state, double *unused, double *out_2584981477373431716) {
   out_2584981477373431716[0] = 1;
   out_2584981477373431716[1] = 0;
   out_2584981477373431716[2] = 0;
   out_2584981477373431716[3] = 0;
   out_2584981477373431716[4] = 0;
   out_2584981477373431716[5] = 0;
   out_2584981477373431716[6] = 0;
   out_2584981477373431716[7] = 0;
   out_2584981477373431716[8] = 0;
}
void h_31(double *state, double *unused, double *out_2701164193219268168) {
   out_2701164193219268168[0] = state[8];
}
void H_31(double *state, double *unused, double *out_7317134059148770604) {
   out_7317134059148770604[0] = 0;
   out_7317134059148770604[1] = 0;
   out_7317134059148770604[2] = 0;
   out_7317134059148770604[3] = 0;
   out_7317134059148770604[4] = 0;
   out_7317134059148770604[5] = 0;
   out_7317134059148770604[6] = 0;
   out_7317134059148770604[7] = 0;
   out_7317134059148770604[8] = 1;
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

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_7271672378497913228) {
  err_fun(nom_x, delta_x, out_7271672378497913228);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_2138980085586908190) {
  inv_err_fun(nom_x, true_x, out_2138980085586908190);
}
void car_H_mod_fun(double *state, double *out_3763507447282318499) {
  H_mod_fun(state, out_3763507447282318499);
}
void car_f_fun(double *state, double dt, double *out_2929266998407164463) {
  f_fun(state,  dt, out_2929266998407164463);
}
void car_F_fun(double *state, double dt, double *out_6609195329568502391) {
  F_fun(state,  dt, out_6609195329568502391);
}
void car_h_25(double *state, double *unused, double *out_6162947231673753018) {
  h_25(state, unused, out_6162947231673753018);
}
void car_H_25(double *state, double *unused, double *out_7286488097271810176) {
  H_25(state, unused, out_7286488097271810176);
}
void car_h_24(double *state, double *unused, double *out_5561331608595623694) {
  h_24(state, unused, out_5561331608595623694);
}
void car_H_24(double *state, double *unused, double *out_6816030615228471452) {
  H_24(state, unused, out_6816030615228471452);
}
void car_h_30(double *state, double *unused, double *out_848339182984767811) {
  h_30(state, unused, out_848339182984767811);
}
void car_H_30(double *state, double *unused, double *out_7157149150128570106) {
  H_30(state, unused, out_7157149150128570106);
}
void car_h_26(double *state, double *unused, double *out_511288348024602017) {
  h_26(state, unused, out_511288348024602017);
}
void car_H_26(double *state, double *unused, double *out_3544984778397753952) {
  H_26(state, unused, out_3544984778397753952);
}
void car_h_27(double *state, double *unused, double *out_7106457084575415453) {
  h_27(state, unused, out_7106457084575415453);
}
void car_H_27(double *state, double *unused, double *out_4982385838328145195) {
  H_27(state, unused, out_4982385838328145195);
}
void car_h_29(double *state, double *unused, double *out_4905669076053949017) {
  h_29(state, unused, out_4905669076053949017);
}
void car_H_29(double *state, double *unused, double *out_7667380494442962290) {
  H_29(state, unused, out_7667380494442962290);
}
void car_h_28(double *state, double *unused, double *out_4337524285341070384) {
  h_28(state, unused, out_4337524285341070384);
}
void car_H_28(double *state, double *unused, double *out_2584981477373431716) {
  H_28(state, unused, out_2584981477373431716);
}
void car_h_31(double *state, double *unused, double *out_2701164193219268168) {
  h_31(state, unused, out_2701164193219268168);
}
void car_H_31(double *state, double *unused, double *out_7317134059148770604) {
  H_31(state, unused, out_7317134059148770604);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
