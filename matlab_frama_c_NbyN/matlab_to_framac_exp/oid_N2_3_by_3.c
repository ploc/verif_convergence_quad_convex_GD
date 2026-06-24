#include <math.h>
#define SQRTN 1.7320508075688774

#define mu_max 10
#define EPS_FP 5.1677540000000002e-13
#define TOL 9.9999999999999995e-07
#define N_IT 124

#define Q_1_1 0.060944905331656349
#define Q_1_2 0
#define Q_1_3 0
#define Q_2_2 0.34050138075577541
#define Q_2_3 0
#define Q_3_3 0.93417716695656372

#define ALPHA 2.0098036770515266
#define L 0.93417716695656394
#define m 0.060944905331656342
#define RHO_best 0.87756259899902345
#define RHO    0.87756259899902345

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
    axiom pow_RHO_66: \pow(RHO, 66) == \pow(RHO, 64) * \pow(RHO, 2);
    axiom pow_RHO_68: \pow(RHO, 68) == \pow(RHO, 66) * \pow(RHO, 2);
    axiom pow_RHO_70: \pow(RHO, 70) == \pow(RHO, 68) * \pow(RHO, 2);
    axiom pow_RHO_72: \pow(RHO, 72) == \pow(RHO, 70) * \pow(RHO, 2);
    axiom pow_RHO_74: \pow(RHO, 74) == \pow(RHO, 72) * \pow(RHO, 2);
    axiom pow_RHO_76: \pow(RHO, 76) == \pow(RHO, 74) * \pow(RHO, 2);
    axiom pow_RHO_78: \pow(RHO, 78) == \pow(RHO, 76) * \pow(RHO, 2);
    axiom pow_RHO_80: \pow(RHO, 80) == \pow(RHO, 78) * \pow(RHO, 2);
    axiom pow_RHO_82: \pow(RHO, 82) == \pow(RHO, 80) * \pow(RHO, 2);
    axiom pow_RHO_84: \pow(RHO, 84) == \pow(RHO, 82) * \pow(RHO, 2);
    axiom pow_RHO_86: \pow(RHO, 86) == \pow(RHO, 84) * \pow(RHO, 2);
    axiom pow_RHO_88: \pow(RHO, 88) == \pow(RHO, 86) * \pow(RHO, 2);
    axiom pow_RHO_90: \pow(RHO, 90) == \pow(RHO, 88) * \pow(RHO, 2);
    axiom pow_RHO_92: \pow(RHO, 92) == \pow(RHO, 90) * \pow(RHO, 2);
    axiom pow_RHO_94: \pow(RHO, 94) == \pow(RHO, 92) * \pow(RHO, 2);
    axiom pow_RHO_96: \pow(RHO, 96) == \pow(RHO, 94) * \pow(RHO, 2);
    axiom pow_RHO_98: \pow(RHO, 98) == \pow(RHO, 96) * \pow(RHO, 2);
    axiom pow_RHO_100: \pow(RHO, 100) == \pow(RHO, 98) * \pow(RHO, 2);
    axiom pow_RHO_102: \pow(RHO, 102) == \pow(RHO, 100) * \pow(RHO, 2);
    axiom pow_RHO_104: \pow(RHO, 104) == \pow(RHO, 102) * \pow(RHO, 2);
    axiom pow_RHO_106: \pow(RHO, 106) == \pow(RHO, 104) * \pow(RHO, 2);
    axiom pow_RHO_108: \pow(RHO, 108) == \pow(RHO, 106) * \pow(RHO, 2);
    axiom pow_RHO_110: \pow(RHO, 110) == \pow(RHO, 108) * \pow(RHO, 2);
    axiom pow_RHO_112: \pow(RHO, 112) == \pow(RHO, 110) * \pow(RHO, 2);
    axiom pow_RHO_114: \pow(RHO, 114) == \pow(RHO, 112) * \pow(RHO, 2);
    axiom pow_RHO_116: \pow(RHO, 116) == \pow(RHO, 114) * \pow(RHO, 2);
    axiom pow_RHO_118: \pow(RHO, 118) == \pow(RHO, 116) * \pow(RHO, 2);
    axiom pow_RHO_120: \pow(RHO, 120) == \pow(RHO, 118) * \pow(RHO, 2);
    axiom pow_RHO_122: \pow(RHO, 122) == \pow(RHO, 120) * \pow(RHO, 2);
    axiom pow_RHO_124: \pow(RHO, 124) == \pow(RHO, 122) * \pow(RHO, 2);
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
