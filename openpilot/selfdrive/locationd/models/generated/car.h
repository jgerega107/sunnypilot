#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_7271672378497913228);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_2138980085586908190);
void car_H_mod_fun(double *state, double *out_3763507447282318499);
void car_f_fun(double *state, double dt, double *out_2929266998407164463);
void car_F_fun(double *state, double dt, double *out_6609195329568502391);
void car_h_25(double *state, double *unused, double *out_6162947231673753018);
void car_H_25(double *state, double *unused, double *out_7286488097271810176);
void car_h_24(double *state, double *unused, double *out_5561331608595623694);
void car_H_24(double *state, double *unused, double *out_6816030615228471452);
void car_h_30(double *state, double *unused, double *out_848339182984767811);
void car_H_30(double *state, double *unused, double *out_7157149150128570106);
void car_h_26(double *state, double *unused, double *out_511288348024602017);
void car_H_26(double *state, double *unused, double *out_3544984778397753952);
void car_h_27(double *state, double *unused, double *out_7106457084575415453);
void car_H_27(double *state, double *unused, double *out_4982385838328145195);
void car_h_29(double *state, double *unused, double *out_4905669076053949017);
void car_H_29(double *state, double *unused, double *out_7667380494442962290);
void car_h_28(double *state, double *unused, double *out_4337524285341070384);
void car_H_28(double *state, double *unused, double *out_2584981477373431716);
void car_h_31(double *state, double *unused, double *out_2701164193219268168);
void car_H_31(double *state, double *unused, double *out_7317134059148770604);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}