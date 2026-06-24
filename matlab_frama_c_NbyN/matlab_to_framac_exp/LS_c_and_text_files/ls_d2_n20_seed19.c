#include <math.h>
#define SQRTN 1.7320508075688774

#define mu_max 10
#define EPS_FP 4.082378e-10
#define TOL 1.0000000000000001e-05
#define N_IT 4191

#define Q_1_1 0.086128271468081746
#define Q_1_2 0
#define Q_1_3 0
#define Q_2_2 4.2226141082483366
#define Q_2_3 0
#define Q_3_3 51.29469191661137

#define ALPHA 0.038925030637483045
#define L 51.29469191661137
#define m 0.086128271468081136
#define RHO_best 0.99670310485839853
#define RHO    0.99670310485839853

/*@ lemma convergence_sound:
    0.0 <= RHO_best <= RHO < 1.0;
*/

/*@ axiomatic SqrtScale {
    // If norm2(step) <= c^2 * norm2(e), then norm(step) <= c * norm(e).
    lemma sqrt_norm_bound:
      \forall real c, real ns2, real ne2;
        c >= 0 && ne2 >= 0 && ns2 >= 0 &&
          ns2 <= c*c*ne2 ==>
          \sqrt(ns2) <= c * \sqrt(ne2);
}
*/

/*@ axiomatic optimal_point {
    logic real x1_opt;
    logic real x2_opt;
    logic real x3_opt;
    logic real P1;
    logic real P2;
    logic real P3;
}
*/

/*@
    logic real sqr(real a) = a*a;
    logic real norm2(real a1, real a2, real a3) = sqr(a1) + sqr(a2) + sqr(a3);
    logic real norm (real a1, real a2, real a3) = \sqrt(norm2(a1, a2, a3));
*/

/*@ axiomatic PowProps {
    axiom pow_zero:
      \forall real r; \pow(r,0) == 1.0;
    axiom pow_step:
      \forall real r; \forall integer k;
        k >= 0 ==> \pow(r, k+1) == r * \pow(r, k);
    axiom pow_nonneg:
      \forall real r; \forall integer k;
        k >= 0 && r >= 0 ==> \pow(r, k) >= 0;
}
*/

/*@ axiomatic PowHelpers {
    axiom pow_RHO_2:  \pow(RHO, 2)  == RHO * RHO;
    axiom pow_RHO_4: \pow(RHO, 4) == \pow(RHO, 2) * \pow(RHO, 2);
    axiom pow_RHO_8: \pow(RHO, 8) == \pow(RHO, 4) * \pow(RHO, 4);
    axiom pow_RHO_16: \pow(RHO, 16) == \pow(RHO, 8) * \pow(RHO, 8);
    axiom pow_RHO_32: \pow(RHO, 32) == \pow(RHO, 16) * \pow(RHO, 16);
    axiom pow_RHO_64: \pow(RHO, 64) == \pow(RHO, 32) * \pow(RHO, 32);
    axiom pow_RHO_128: \pow(RHO, 128) == \pow(RHO, 64) * \pow(RHO, 64);
    axiom pow_RHO_256: \pow(RHO, 256) == \pow(RHO, 128) * \pow(RHO, 128);
    axiom pow_RHO_512: \pow(RHO, 512) == \pow(RHO, 256) * \pow(RHO, 256);
    axiom pow_RHO_1024: \pow(RHO, 1024) == \pow(RHO, 512) * \pow(RHO, 512);
    axiom pow_RHO_2048: \pow(RHO, 2048) == \pow(RHO, 1024) * \pow(RHO, 1024);
    axiom pow_RHO_4096: \pow(RHO, 4096) == \pow(RHO, 2048) * \pow(RHO, 2048);
    axiom pow_RHO_4098: \pow(RHO, 4098) == \pow(RHO, 4096) * \pow(RHO, 2);
    axiom pow_RHO_4100: \pow(RHO, 4100) == \pow(RHO, 4098) * \pow(RHO, 2);
    axiom pow_RHO_4102: \pow(RHO, 4102) == \pow(RHO, 4100) * \pow(RHO, 2);
    axiom pow_RHO_4104: \pow(RHO, 4104) == \pow(RHO, 4102) * \pow(RHO, 2);
    axiom pow_RHO_4106: \pow(RHO, 4106) == \pow(RHO, 4104) * \pow(RHO, 2);
    axiom pow_RHO_4108: \pow(RHO, 4108) == \pow(RHO, 4106) * \pow(RHO, 2);
    axiom pow_RHO_4110: \pow(RHO, 4110) == \pow(RHO, 4108) * \pow(RHO, 2);
    axiom pow_RHO_4112: \pow(RHO, 4112) == \pow(RHO, 4110) * \pow(RHO, 2);
    axiom pow_RHO_4114: \pow(RHO, 4114) == \pow(RHO, 4112) * \pow(RHO, 2);
    axiom pow_RHO_4116: \pow(RHO, 4116) == \pow(RHO, 4114) * \pow(RHO, 2);
    axiom pow_RHO_4118: \pow(RHO, 4118) == \pow(RHO, 4116) * \pow(RHO, 2);
    axiom pow_RHO_4120: \pow(RHO, 4120) == \pow(RHO, 4118) * \pow(RHO, 2);
    axiom pow_RHO_4122: \pow(RHO, 4122) == \pow(RHO, 4120) * \pow(RHO, 2);
    axiom pow_RHO_4124: \pow(RHO, 4124) == \pow(RHO, 4122) * \pow(RHO, 2);
    axiom pow_RHO_4126: \pow(RHO, 4126) == \pow(RHO, 4124) * \pow(RHO, 2);
    axiom pow_RHO_4128: \pow(RHO, 4128) == \pow(RHO, 4126) * \pow(RHO, 2);
    axiom pow_RHO_4130: \pow(RHO, 4130) == \pow(RHO, 4128) * \pow(RHO, 2);
    axiom pow_RHO_4132: \pow(RHO, 4132) == \pow(RHO, 4130) * \pow(RHO, 2);
    axiom pow_RHO_4134: \pow(RHO, 4134) == \pow(RHO, 4132) * \pow(RHO, 2);
    axiom pow_RHO_4136: \pow(RHO, 4136) == \pow(RHO, 4134) * \pow(RHO, 2);
    axiom pow_RHO_4138: \pow(RHO, 4138) == \pow(RHO, 4136) * \pow(RHO, 2);
    axiom pow_RHO_4140: \pow(RHO, 4140) == \pow(RHO, 4138) * \pow(RHO, 2);
    axiom pow_RHO_4142: \pow(RHO, 4142) == \pow(RHO, 4140) * \pow(RHO, 2);
    axiom pow_RHO_4144: \pow(RHO, 4144) == \pow(RHO, 4142) * \pow(RHO, 2);
    axiom pow_RHO_4146: \pow(RHO, 4146) == \pow(RHO, 4144) * \pow(RHO, 2);
    axiom pow_RHO_4148: \pow(RHO, 4148) == \pow(RHO, 4146) * \pow(RHO, 2);
    axiom pow_RHO_4150: \pow(RHO, 4150) == \pow(RHO, 4148) * \pow(RHO, 2);
    axiom pow_RHO_4152: \pow(RHO, 4152) == \pow(RHO, 4150) * \pow(RHO, 2);
    axiom pow_RHO_4154: \pow(RHO, 4154) == \pow(RHO, 4152) * \pow(RHO, 2);
    axiom pow_RHO_4156: \pow(RHO, 4156) == \pow(RHO, 4154) * \pow(RHO, 2);
    axiom pow_RHO_4158: \pow(RHO, 4158) == \pow(RHO, 4156) * \pow(RHO, 2);
    axiom pow_RHO_4160: \pow(RHO, 4160) == \pow(RHO, 4158) * \pow(RHO, 2);
    axiom pow_RHO_4162: \pow(RHO, 4162) == \pow(RHO, 4160) * \pow(RHO, 2);
    axiom pow_RHO_4164: \pow(RHO, 4164) == \pow(RHO, 4162) * \pow(RHO, 2);
    axiom pow_RHO_4166: \pow(RHO, 4166) == \pow(RHO, 4164) * \pow(RHO, 2);
    axiom pow_RHO_4168: \pow(RHO, 4168) == \pow(RHO, 4166) * \pow(RHO, 2);
    axiom pow_RHO_4170: \pow(RHO, 4170) == \pow(RHO, 4168) * \pow(RHO, 2);
    axiom pow_RHO_4172: \pow(RHO, 4172) == \pow(RHO, 4170) * \pow(RHO, 2);
    axiom pow_RHO_4174: \pow(RHO, 4174) == \pow(RHO, 4172) * \pow(RHO, 2);
    axiom pow_RHO_4176: \pow(RHO, 4176) == \pow(RHO, 4174) * \pow(RHO, 2);
    axiom pow_RHO_4178: \pow(RHO, 4178) == \pow(RHO, 4176) * \pow(RHO, 2);
    axiom pow_RHO_4180: \pow(RHO, 4180) == \pow(RHO, 4178) * \pow(RHO, 2);
    axiom pow_RHO_4182: \pow(RHO, 4182) == \pow(RHO, 4180) * \pow(RHO, 2);
    axiom pow_RHO_4184: \pow(RHO, 4184) == \pow(RHO, 4182) * \pow(RHO, 2);
    axiom pow_RHO_4186: \pow(RHO, 4186) == \pow(RHO, 4184) * \pow(RHO, 2);
    axiom pow_RHO_4188: \pow(RHO, 4188) == \pow(RHO, 4186) * \pow(RHO, 2);
    axiom pow_RHO_4190: \pow(RHO, 4190) == \pow(RHO, 4188) * \pow(RHO, 2);
    axiom pow_RHO_4191: \pow(RHO, 4191) == \pow(RHO, 4190) * RHO;
}
*/

/*@ lemma N_IT_sufficient:
    \pow(RHO, N_IT) * mu_max
    + SQRTN * EPS_FP * (1 - \pow(RHO, N_IT)) / (1 - RHO)
    <= TOL;
*/

typedef struct { double x1; double x2; double x3; } vec3;

/*@
    logic real step1(real e1, real e2, real e3)
        = e1 - ALPHA*(Q_1_1*e1 + Q_1_2*e2 + Q_1_3*e3);
    logic real step2(real e1, real e2, real e3)
        = e2 - ALPHA*(Q_1_2*e1 + Q_2_2*e2 + Q_2_3*e3);
    logic real step3(real e1, real e2, real e3)
        = e3 - ALPHA*(Q_1_3*e1 + Q_2_3*e2 + Q_3_3*e3);
*/

/*@ axiomatic CoupledGDContraction {
  lemma one_step_contraction_norm:
    \forall real e1, real e2, real e3;
      norm(step1(e1, e2, e3), step2(e1, e2, e3), step3(e1, e2, e3))
        <= RHO_best * norm(e1, e2, e3);
}
*/

/*@
  requires mu >= 0.0;
  requires 0 <= N_IT;
  requires mu <= mu_max;
  requires Q_1_1*x1_opt + Q_1_2*x2_opt + Q_1_3*x3_opt + P1 == 0.0;
  requires Q_1_2*x1_opt + Q_2_2*x2_opt + Q_2_3*x3_opt + P2 == 0.0;
  requires Q_1_3*x1_opt + Q_2_3*x2_opt + Q_3_3*x3_opt + P3 == 0.0;
  requires norm(x1_init - x1_opt, x2_init - x2_opt, x3_init - x3_opt) <= mu;
  requires \pow(RHO, N_IT) * mu + SQRTN * EPS_FP * (1 - \pow(RHO, N_IT)) / (1 - RHO) <= TOL;
  assigns  \nothing;
  ensures norm(\result.x1 - x1_opt, \result.x2 - x2_opt, \result.x3 - x3_opt)
          <= \pow(RHO, N_IT) * mu + SQRTN * EPS_FP * (1 - \pow(RHO, N_IT)) / (1 - RHO);
  ensures norm(\result.x1 - x1_opt, \result.x2 - x2_opt, \result.x3 - x3_opt) <= TOL;
*/
vec3 gradient_descent_3x3(double x1_init, double x2_init, double x3_init,
                          double P1, double P2, double P3,
                          double mu) {
  vec3 out;
  double x1 = x1_init, x1_prev = x1_init;
  double x2 = x2_init, x2_prev = x2_init;
  double x3 = x3_init, x3_prev = x3_init;
  //@ ghost double B = mu;

  /*@
    loop invariant 0 <= j <= N_IT;
    loop invariant B >= 0;
    loop invariant B == \pow(RHO, j) * mu + SQRTN * EPS_FP * (1 - \pow(RHO, j)) / (1 - RHO);
    loop invariant norm(x1 - x1_opt, x2 - x2_opt, x3 - x3_opt) <= B;
    loop assigns j, x1, x2, x3, x1_prev, x2_prev, x3_prev, B;
    loop variant N_IT - j;
  */
  for (int j = 0; j < N_IT; j++) {
    x1_prev = x1; x2_prev = x2; x3_prev = x3;
    x1 = x1_prev - ALPHA*(Q_1_1*x1_prev + Q_1_2*x2_prev + Q_1_3*x3_prev + P1);
    x2 = x2_prev - ALPHA*(Q_1_2*x1_prev + Q_2_2*x2_prev + Q_2_3*x3_prev + P2);
    x3 = x3_prev - ALPHA*(Q_1_3*x1_prev + Q_2_3*x2_prev + Q_3_3*x3_prev + P3);


    //@ ghost B = RHO * B + SQRTN * EPS_FP;
  }

  out.x1 = x1;
  out.x2 = x2;
  out.x3 = x3;
  return out;
}
