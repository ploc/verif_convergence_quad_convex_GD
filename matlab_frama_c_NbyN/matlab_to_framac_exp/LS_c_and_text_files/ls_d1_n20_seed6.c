#include <math.h>
#define SQRTN 1.4142135623730954

#define mu_max 10
#define EPS_FP 3.1870880000000001e-10
#define TOL 1.0000000000000001e-05
#define N_IT 198

#define Q_1_1 1.8884855542757695
#define Q_1_2 0
#define Q_2_2 53.968837219155617

#define ALPHA 0.035805511268637152
#define L 53.968837219155617
#define m 1.8884855542757695
#define RHO_best 0.93243314959716783
#define RHO    0.93243314959716783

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
    logic real P1;
    logic real P2;
}
*/

/*@
    logic real sqr(real a) = a*a;
    logic real norm2(real a1, real a2) = sqr(a1) + sqr(a2);
    logic real norm (real a1, real a2) = \sqrt(norm2(a1, a2));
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
}
*/

/*@ lemma N_IT_sufficient:
    \pow(RHO, N_IT) * mu_max
    + SQRTN * EPS_FP * (1 - \pow(RHO, N_IT)) / (1 - RHO)
    <= TOL;
*/

typedef struct { double x1; double x2; } vec2;

/*@
    logic real step1(real e1, real e2)
        = e1 - ALPHA*(Q_1_1*e1 + Q_1_2*e2);
    logic real step2(real e1, real e2)
        = e2 - ALPHA*(Q_1_2*e1 + Q_2_2*e2);
*/

/*@ axiomatic CoupledGDContraction {
  lemma one_step_contraction_norm:
    \forall real e1, real e2;
      norm(step1(e1, e2), step2(e1, e2))
        <= RHO_best * norm(e1, e2);
}
*/

/*@
  requires mu >= 0.0;
  requires 0 <= N_IT;
  requires mu <= mu_max;
  requires Q_1_1*x1_opt + Q_1_2*x2_opt + P1 == 0.0;
  requires Q_1_2*x1_opt + Q_2_2*x2_opt + P2 == 0.0;
  requires norm(x1_init - x1_opt, x2_init - x2_opt) <= mu;
  requires \pow(RHO, N_IT) * mu + SQRTN * EPS_FP * (1 - \pow(RHO, N_IT)) / (1 - RHO) <= TOL;
  assigns  \nothing;
  ensures norm(\result.x1 - x1_opt, \result.x2 - x2_opt)
          <= \pow(RHO, N_IT) * mu + SQRTN * EPS_FP * (1 - \pow(RHO, N_IT)) / (1 - RHO);
  ensures norm(\result.x1 - x1_opt, \result.x2 - x2_opt) <= TOL;
*/
vec2 gradient_descent_2x2(double x1_init, double x2_init,
                          double P1, double P2,
                          double mu) {
  vec2 out;
  double x1 = x1_init, x1_prev = x1_init;
  double x2 = x2_init, x2_prev = x2_init;
  //@ ghost double B = mu;

  /*@
    loop invariant 0 <= j <= N_IT;
    loop invariant B >= 0;
    loop invariant B == \pow(RHO, j) * mu + SQRTN * EPS_FP * (1 - \pow(RHO, j)) / (1 - RHO);
    loop invariant norm(x1 - x1_opt, x2 - x2_opt) <= B;
    loop assigns j, x1, x2, x1_prev, x2_prev, B;
    loop variant N_IT - j;
  */
  for (int j = 0; j < N_IT; j++) {
    x1_prev = x1; x2_prev = x2;
    x1 = x1_prev - ALPHA*(Q_1_1*x1_prev + Q_1_2*x2_prev + P1);
    x2 = x2_prev - ALPHA*(Q_1_2*x1_prev + Q_2_2*x2_prev + P2);


    //@ ghost B = RHO * B + SQRTN * EPS_FP;
  }

  out.x1 = x1;
  out.x2 = x2;
  return out;
}
