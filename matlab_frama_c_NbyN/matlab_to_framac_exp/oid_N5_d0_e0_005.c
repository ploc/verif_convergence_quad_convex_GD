#include <math.h>
#define SQRTN 2.4494897427831783

#define mu_max 11.181607757588143
#define EPS_FP 3.0241309999999999e-13
#define TOL 9.9999999999999995e-07
#define N_IT 216

#define Q_1_1 0.001712367437406831
#define Q_1_2 0
#define Q_1_3 0
#define Q_1_4 0
#define Q_1_5 0
#define Q_1_6 0
#define Q_2_2 0.0017842520405850725
#define Q_2_3 0
#define Q_2_4 0
#define Q_2_5 0
#define Q_2_6 0
#define Q_3_3 0.0029036798322172996
#define Q_3_4 0
#define Q_3_5 0
#define Q_3_6 0
#define Q_4_4 0.0061411960287443531
#define Q_4_5 0
#define Q_4_6 0
#define Q_5_5 0.0097870376479394904
#define Q_5_6 0
#define Q_6_6 0.045439330742693018

#define ALPHA 42.416287794361772
#define L 0.045439330742693032
#define m 0.0017123674374068313
#define RHO_best 0.92736723669433574
#define RHO    0.92736723669433574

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
    logic real x4_opt;
    logic real x5_opt;
    logic real x6_opt;
    logic real P1;
    logic real P2;
    logic real P3;
    logic real P4;
    logic real P5;
    logic real P6;
}
*/

/*@
    logic real sqr(real a) = a*a;
    logic real norm2(real a1, real a2, real a3, real a4, real a5, real a6) = sqr(a1) + sqr(a2) + sqr(a3) + sqr(a4) + sqr(a5) + sqr(a6);
    logic real norm (real a1, real a2, real a3, real a4, real a5, real a6) = \sqrt(norm2(a1, a2, a3, a4, a5, a6));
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
    axiom pow_RHO_130: \pow(RHO, 130) == \pow(RHO, 128) * \pow(RHO, 2);
    axiom pow_RHO_132: \pow(RHO, 132) == \pow(RHO, 130) * \pow(RHO, 2);
    axiom pow_RHO_134: \pow(RHO, 134) == \pow(RHO, 132) * \pow(RHO, 2);
    axiom pow_RHO_136: \pow(RHO, 136) == \pow(RHO, 134) * \pow(RHO, 2);
    axiom pow_RHO_138: \pow(RHO, 138) == \pow(RHO, 136) * \pow(RHO, 2);
    axiom pow_RHO_140: \pow(RHO, 140) == \pow(RHO, 138) * \pow(RHO, 2);
    axiom pow_RHO_142: \pow(RHO, 142) == \pow(RHO, 140) * \pow(RHO, 2);
    axiom pow_RHO_144: \pow(RHO, 144) == \pow(RHO, 142) * \pow(RHO, 2);
    axiom pow_RHO_146: \pow(RHO, 146) == \pow(RHO, 144) * \pow(RHO, 2);
    axiom pow_RHO_148: \pow(RHO, 148) == \pow(RHO, 146) * \pow(RHO, 2);
    axiom pow_RHO_150: \pow(RHO, 150) == \pow(RHO, 148) * \pow(RHO, 2);
    axiom pow_RHO_152: \pow(RHO, 152) == \pow(RHO, 150) * \pow(RHO, 2);
    axiom pow_RHO_154: \pow(RHO, 154) == \pow(RHO, 152) * \pow(RHO, 2);
    axiom pow_RHO_156: \pow(RHO, 156) == \pow(RHO, 154) * \pow(RHO, 2);
    axiom pow_RHO_158: \pow(RHO, 158) == \pow(RHO, 156) * \pow(RHO, 2);
    axiom pow_RHO_160: \pow(RHO, 160) == \pow(RHO, 158) * \pow(RHO, 2);
    axiom pow_RHO_162: \pow(RHO, 162) == \pow(RHO, 160) * \pow(RHO, 2);
    axiom pow_RHO_164: \pow(RHO, 164) == \pow(RHO, 162) * \pow(RHO, 2);
    axiom pow_RHO_166: \pow(RHO, 166) == \pow(RHO, 164) * \pow(RHO, 2);
    axiom pow_RHO_168: \pow(RHO, 168) == \pow(RHO, 166) * \pow(RHO, 2);
    axiom pow_RHO_170: \pow(RHO, 170) == \pow(RHO, 168) * \pow(RHO, 2);
    axiom pow_RHO_172: \pow(RHO, 172) == \pow(RHO, 170) * \pow(RHO, 2);
    axiom pow_RHO_174: \pow(RHO, 174) == \pow(RHO, 172) * \pow(RHO, 2);
    axiom pow_RHO_176: \pow(RHO, 176) == \pow(RHO, 174) * \pow(RHO, 2);
    axiom pow_RHO_178: \pow(RHO, 178) == \pow(RHO, 176) * \pow(RHO, 2);
    axiom pow_RHO_180: \pow(RHO, 180) == \pow(RHO, 178) * \pow(RHO, 2);
    axiom pow_RHO_182: \pow(RHO, 182) == \pow(RHO, 180) * \pow(RHO, 2);
    axiom pow_RHO_184: \pow(RHO, 184) == \pow(RHO, 182) * \pow(RHO, 2);
    axiom pow_RHO_186: \pow(RHO, 186) == \pow(RHO, 184) * \pow(RHO, 2);
    axiom pow_RHO_188: \pow(RHO, 188) == \pow(RHO, 186) * \pow(RHO, 2);
    axiom pow_RHO_190: \pow(RHO, 190) == \pow(RHO, 188) * \pow(RHO, 2);
    axiom pow_RHO_192: \pow(RHO, 192) == \pow(RHO, 190) * \pow(RHO, 2);
    axiom pow_RHO_194: \pow(RHO, 194) == \pow(RHO, 192) * \pow(RHO, 2);
    axiom pow_RHO_196: \pow(RHO, 196) == \pow(RHO, 194) * \pow(RHO, 2);
    axiom pow_RHO_198: \pow(RHO, 198) == \pow(RHO, 196) * \pow(RHO, 2);
    axiom pow_RHO_200: \pow(RHO, 200) == \pow(RHO, 198) * \pow(RHO, 2);
    axiom pow_RHO_202: \pow(RHO, 202) == \pow(RHO, 200) * \pow(RHO, 2);
    axiom pow_RHO_204: \pow(RHO, 204) == \pow(RHO, 202) * \pow(RHO, 2);
    axiom pow_RHO_206: \pow(RHO, 206) == \pow(RHO, 204) * \pow(RHO, 2);
    axiom pow_RHO_208: \pow(RHO, 208) == \pow(RHO, 206) * \pow(RHO, 2);
    axiom pow_RHO_210: \pow(RHO, 210) == \pow(RHO, 208) * \pow(RHO, 2);
    axiom pow_RHO_212: \pow(RHO, 212) == \pow(RHO, 210) * \pow(RHO, 2);
    axiom pow_RHO_214: \pow(RHO, 214) == \pow(RHO, 212) * \pow(RHO, 2);
    axiom pow_RHO_216: \pow(RHO, 216) == \pow(RHO, 214) * \pow(RHO, 2);
}
*/

/*@ lemma N_IT_sufficient:
    \pow(RHO, N_IT) * mu_max
    + SQRTN * EPS_FP * (1 - \pow(RHO, N_IT)) / (1 - RHO)
    <= TOL;
*/

typedef struct { double x1; double x2; double x3; double x4; double x5; double x6; } vec6;

/*@
    logic real step1(real e1, real e2, real e3, real e4, real e5, real e6)
        = e1 - ALPHA*(Q_1_1*e1 + Q_1_2*e2 + Q_1_3*e3 + Q_1_4*e4 + Q_1_5*e5 + Q_1_6*e6);
    logic real step2(real e1, real e2, real e3, real e4, real e5, real e6)
        = e2 - ALPHA*(Q_1_2*e1 + Q_2_2*e2 + Q_2_3*e3 + Q_2_4*e4 + Q_2_5*e5 + Q_2_6*e6);
    logic real step3(real e1, real e2, real e3, real e4, real e5, real e6)
        = e3 - ALPHA*(Q_1_3*e1 + Q_2_3*e2 + Q_3_3*e3 + Q_3_4*e4 + Q_3_5*e5 + Q_3_6*e6);
    logic real step4(real e1, real e2, real e3, real e4, real e5, real e6)
        = e4 - ALPHA*(Q_1_4*e1 + Q_2_4*e2 + Q_3_4*e3 + Q_4_4*e4 + Q_4_5*e5 + Q_4_6*e6);
    logic real step5(real e1, real e2, real e3, real e4, real e5, real e6)
        = e5 - ALPHA*(Q_1_5*e1 + Q_2_5*e2 + Q_3_5*e3 + Q_4_5*e4 + Q_5_5*e5 + Q_5_6*e6);
    logic real step6(real e1, real e2, real e3, real e4, real e5, real e6)
        = e6 - ALPHA*(Q_1_6*e1 + Q_2_6*e2 + Q_3_6*e3 + Q_4_6*e4 + Q_5_6*e5 + Q_6_6*e6);
*/

/*@ axiomatic CoupledGDContraction {
  lemma one_step_contraction_norm:
    \forall real e1, real e2, real e3, real e4, real e5, real e6;
      norm(step1(e1, e2, e3, e4, e5, e6), step2(e1, e2, e3, e4, e5, e6), step3(e1, e2, e3, e4, e5, e6), step4(e1, e2, e3, e4, e5, e6), step5(e1, e2, e3, e4, e5, e6), step6(e1, e2, e3, e4, e5, e6))
        <= RHO_best * norm(e1, e2, e3, e4, e5, e6);
}
*/

/*@
  requires mu >= 0.0;
  requires 0 <= N_IT;
  requires mu <= mu_max;
  requires Q_1_1*x1_opt + Q_1_2*x2_opt + Q_1_3*x3_opt + Q_1_4*x4_opt + Q_1_5*x5_opt + Q_1_6*x6_opt + P1 == 0.0;
  requires Q_1_2*x1_opt + Q_2_2*x2_opt + Q_2_3*x3_opt + Q_2_4*x4_opt + Q_2_5*x5_opt + Q_2_6*x6_opt + P2 == 0.0;
  requires Q_1_3*x1_opt + Q_2_3*x2_opt + Q_3_3*x3_opt + Q_3_4*x4_opt + Q_3_5*x5_opt + Q_3_6*x6_opt + P3 == 0.0;
  requires Q_1_4*x1_opt + Q_2_4*x2_opt + Q_3_4*x3_opt + Q_4_4*x4_opt + Q_4_5*x5_opt + Q_4_6*x6_opt + P4 == 0.0;
  requires Q_1_5*x1_opt + Q_2_5*x2_opt + Q_3_5*x3_opt + Q_4_5*x4_opt + Q_5_5*x5_opt + Q_5_6*x6_opt + P5 == 0.0;
  requires Q_1_6*x1_opt + Q_2_6*x2_opt + Q_3_6*x3_opt + Q_4_6*x4_opt + Q_5_6*x5_opt + Q_6_6*x6_opt + P6 == 0.0;
  requires norm(x1_init - x1_opt, x2_init - x2_opt, x3_init - x3_opt, x4_init - x4_opt, x5_init - x5_opt, x6_init - x6_opt) <= mu;
  requires \pow(RHO, N_IT) * mu + SQRTN * EPS_FP * (1 - \pow(RHO, N_IT)) / (1 - RHO) <= TOL;
  assigns  \nothing;
  ensures norm(\result.x1 - x1_opt, \result.x2 - x2_opt, \result.x3 - x3_opt, \result.x4 - x4_opt, \result.x5 - x5_opt, \result.x6 - x6_opt)
          <= \pow(RHO, N_IT) * mu + SQRTN * EPS_FP * (1 - \pow(RHO, N_IT)) / (1 - RHO);
  ensures norm(\result.x1 - x1_opt, \result.x2 - x2_opt, \result.x3 - x3_opt, \result.x4 - x4_opt, \result.x5 - x5_opt, \result.x6 - x6_opt) <= TOL;
*/
vec6 gradient_descent_6x6(double x1_init, double x2_init, double x3_init, double x4_init, double x5_init, double x6_init,
                          double P1, double P2, double P3, double P4, double P5, double P6,
                          double mu) {
  vec6 out;
  double x1 = x1_init, x1_prev = x1_init;
  double x2 = x2_init, x2_prev = x2_init;
  double x3 = x3_init, x3_prev = x3_init;
  double x4 = x4_init, x4_prev = x4_init;
  double x5 = x5_init, x5_prev = x5_init;
  double x6 = x6_init, x6_prev = x6_init;
  //@ ghost double B = mu;

  /*@
    loop invariant 0 <= j <= N_IT;
    loop invariant B >= 0;
    loop invariant B == \pow(RHO, j) * mu + SQRTN * EPS_FP * (1 - \pow(RHO, j)) / (1 - RHO);
    loop invariant norm(x1 - x1_opt, x2 - x2_opt, x3 - x3_opt, x4 - x4_opt, x5 - x5_opt, x6 - x6_opt) <= B;
    loop assigns j, x1, x2, x3, x4, x5, x6, x1_prev, x2_prev, x3_prev, x4_prev, x5_prev, x6_prev, B;
    loop variant N_IT - j;
  */
  for (int j = 0; j < N_IT; j++) {
    x1_prev = x1; x2_prev = x2; x3_prev = x3; x4_prev = x4; x5_prev = x5; x6_prev = x6;
    x1 = x1_prev - ALPHA*(Q_1_1*x1_prev + Q_1_2*x2_prev + Q_1_3*x3_prev + Q_1_4*x4_prev + Q_1_5*x5_prev + Q_1_6*x6_prev + P1);
    x2 = x2_prev - ALPHA*(Q_1_2*x1_prev + Q_2_2*x2_prev + Q_2_3*x3_prev + Q_2_4*x4_prev + Q_2_5*x5_prev + Q_2_6*x6_prev + P2);
    x3 = x3_prev - ALPHA*(Q_1_3*x1_prev + Q_2_3*x2_prev + Q_3_3*x3_prev + Q_3_4*x4_prev + Q_3_5*x5_prev + Q_3_6*x6_prev + P3);
    x4 = x4_prev - ALPHA*(Q_1_4*x1_prev + Q_2_4*x2_prev + Q_3_4*x3_prev + Q_4_4*x4_prev + Q_4_5*x5_prev + Q_4_6*x6_prev + P4);
    x5 = x5_prev - ALPHA*(Q_1_5*x1_prev + Q_2_5*x2_prev + Q_3_5*x3_prev + Q_4_5*x4_prev + Q_5_5*x5_prev + Q_5_6*x6_prev + P5);
    x6 = x6_prev - ALPHA*(Q_1_6*x1_prev + Q_2_6*x2_prev + Q_3_6*x3_prev + Q_4_6*x4_prev + Q_5_6*x5_prev + Q_6_6*x6_prev + P6);


    //@ ghost B = RHO * B + SQRTN * EPS_FP;
  }

  out.x1 = x1;
  out.x2 = x2;
  out.x3 = x3;
  out.x4 = x4;
  out.x5 = x5;
  out.x6 = x6;
  return out;
}
