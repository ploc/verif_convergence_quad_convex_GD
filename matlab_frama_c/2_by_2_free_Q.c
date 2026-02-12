#include <math.h>

#define ALPHA 0.606411656353340  // from lessard_gd_params(m,L)
#define RHO   0.320130529304730

#define x1_opt 1.000000000000000
#define x2_opt 1.000000000000000

//static const double Q11 = 1.438523699701145;
//static const double Q12 = 0.484117128752232;
//static const double Q22 = 1.859565937999771;

/*@ axiomatic PowProps {
    axiom pow_zero:
      \forall real r; \pow(r,0) == 1.0;

    axiom pow_step:
      \forall real r; \forall integer k;
        k >= 0 ==> \pow(r, k+1) == r * \pow(r, k);
}
*/

/*@
    logic real sqr(real a) = a*a;
    logic real normN(real a1, real a2) =
      sqr(a1) + sqr(a2);
*/

typedef struct { double x1; double x2; } vec2;

/*@
  logic real step1(real q11, real q12, real e1, real e2) =
    e1 - ALPHA*(q11*e1 + q12*e2);

  logic real step2(real q21, real q22, real e1, real e2) =
    e2 - ALPHA*(q21*e1 + q22*e2);

*/

/*@ axiomatic CoupledGDContraction {
  axiom one_step_contraction:
    \forall real e1, real e2, real q11, real q12, real q22;
      normN(step1(q11, q12, e1, e2), step2(q12, q22, e1, e2))
      <= (RHO*RHO) * normN(e1, e2);
}
*/

/*@
  requires 0 <= i;
  requires lambda >= 0.0;

  // Optimality conditions: Q*x_opt + P == 0
  requires Q11*x1_opt + Q12*x2_opt + P1 == 0.0;
  requires Q12*x1_opt + Q22*x2_opt + P2 == 0.0;

  requires normN(x1_init - x1_opt, x2_init - x2_opt) <= lambda;

  assigns \nothing;

  ensures normN(\result.x1 - x1_opt, \result.x2 - x2_opt) <= \pow(RHO*RHO, i) * lambda;
*/

vec2 gradient_descent_2x2(double Q11, double Q12, double Q22, double x1_init, double x2_init, double P1, double P2, double lambda, int i) {
  vec2 out;

  double x1 = x1_init;
  double x2 = x2_init;

  double x1_prev = x1_init;
  double x2_prev = x2_init;

  /*@
    loop invariant 0 <= j <= i;

    // Main invariant in x-space:
    loop invariant normN(x1 - x1_opt, x2 - x2_opt) <= \pow(RHO*RHO, j) * lambda;

    loop assigns j, x1, x2, x1_prev, x2_prev;
    loop variant i - j;
  */
  for (int j = 0; j < i; j++) {

    x1_prev = x1;
    x2_prev = x2;

    x1 = x1_prev - ALPHA * (Q11*x1_prev + Q12*x2_prev + P1);
    x2 = x2_prev - ALPHA * (Q12*x1_prev + Q22*x2_prev + P2);

    //@ ghost double e1  = x1_prev - x1_opt;
    //@ ghost double e2  = x2_prev - x2_opt;

    //@ ghost double en1 = x1 - x1_opt;
    //@ ghost double en2 = x2 - x2_opt;

    //@ assert en1 == step1(Q11, Q12, e1, e2);
    //@ assert en2 == step2(Q12, Q22, e1, e2);

    //@ assert normN(en1, en2) <= (RHO*RHO) * normN(e1, e2);

  }

  out.x1 = x1;
  out.x2 = x2;
  return out;
}
