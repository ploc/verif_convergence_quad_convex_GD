#include <math.h>

#define ALPHA 0.168976059906814  // from lessard_gd_params(m,L)
#define RHO   0.998231831549206

#define x1_opt 1.000000000000000
#define x2_opt 1.000000000000000
#define x3_opt 1.000000000000000
#define x4_opt 1.000000000000000

//static const double Q11 = 5.583111032827811;
//static const double Q12 = 4.765699706714908;
//static const double Q13 = -0.791841045287111;
//static const double Q14 = 0.814061986395400;
//static const double Q22 = 7.678956446242274;
//static const double Q23 = -1.631189651881796;
//static const double Q24 = 0.074496566555254;
//static const double Q33 = 0.608712688654522;
//static const double Q34 = -0.372962210804531;
//static const double Q44 = 1.004502800013253;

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
    logic real normN(real a1, real a2, real a3, real a4) =
      sqr(a1) + sqr(a2) + sqr(a3) + sqr(a4);
*/

typedef struct { double x1; double x2; double x3; double x4; } vec4;

/*@
  logic real step1(real q11, real q12, real q13, real q14, real e1, real e2, real e3, real e4) =
    e1 - ALPHA*(q11*e1 + q12*e2 + q13*e3 + q14*e4);

  logic real step2(real q21, real q22, real q23, real q24, real e1, real e2, real e3, real e4) =
    e2 - ALPHA*(q21*e1 + q22*e2 + q23*e3 + q24*e4);

  logic real step3(real q31, real q32, real q33, real q34, real e1, real e2, real e3, real e4) =
    e3 - ALPHA*(q31*e1 + q32*e2 + q33*e3 + q34*e4);

  logic real step4(real q41, real q42, real q43, real q44, real e1, real e2, real e3, real e4) =
    e4 - ALPHA*(q41*e1 + q42*e2 + q43*e3 + q44*e4);

*/

/*@ axiomatic CoupledGDContraction {
  axiom one_step_contraction:
    \forall real e1, real e2, real e3, real e4, real q11, real q12, real q13, real q14, real q22, real q23, real q24, real q33, real q34, real q44;
      normN(step1(q11, q12, q13, q14, e1, e2, e3, e4), step2(q12, q22, q23, q24, e1, e2, e3, e4), step3(q13, q23, q33, q34, e1, e2, e3, e4), step4(q14, q24, q34, q44, e1, e2, e3, e4))
      <= (RHO*RHO) * normN(e1, e2, e3, e4);
}
*/

/*@
  requires 0 <= i;
  requires lambda >= 0.0;

  // Optimality conditions: Q*x_opt + P == 0
  requires Q11*x1_opt + Q12*x2_opt + Q13*x3_opt + Q14*x4_opt + P1 == 0.0;
  requires Q12*x1_opt + Q22*x2_opt + Q23*x3_opt + Q24*x4_opt + P2 == 0.0;
  requires Q13*x1_opt + Q23*x2_opt + Q33*x3_opt + Q34*x4_opt + P3 == 0.0;
  requires Q14*x1_opt + Q24*x2_opt + Q34*x3_opt + Q44*x4_opt + P4 == 0.0;

  requires normN(x1_init - x1_opt, x2_init - x2_opt, x3_init - x3_opt, x4_init - x4_opt) <= lambda;

  assigns \nothing;

  ensures normN(\result.x1 - x1_opt, \result.x2 - x2_opt, \result.x3 - x3_opt, \result.x4 - x4_opt) <= \pow(RHO*RHO, i) * lambda;
*/

vec4 gradient_descent_4x4(double Q11, double Q12, double Q13, double Q14, double Q22, double Q23, double Q24, double Q33, double Q34, double Q44, double x1_init, double x2_init, double x3_init, double x4_init, double P1, double P2, double P3, double P4, double lambda, int i) {
  vec4 out;

  double x1 = x1_init;
  double x2 = x2_init;
  double x3 = x3_init;
  double x4 = x4_init;

  double x1_prev = x1_init;
  double x2_prev = x2_init;
  double x3_prev = x3_init;
  double x4_prev = x4_init;

  /*@
    loop invariant 0 <= j <= i;

    // Main invariant in x-space:
    loop invariant normN(x1 - x1_opt, x2 - x2_opt, x3 - x3_opt, x4 - x4_opt) <= \pow(RHO*RHO, j) * lambda;

    loop assigns j, x1, x2, x3, x4, x1_prev, x2_prev, x3_prev, x4_prev;
    loop variant i - j;
  */
  for (int j = 0; j < i; j++) {

    x1_prev = x1;
    x2_prev = x2;
    x3_prev = x3;
    x4_prev = x4;

    x1 = x1_prev - ALPHA * (Q11*x1_prev + Q12*x2_prev + Q13*x3_prev + Q14*x4_prev + P1);
    x2 = x2_prev - ALPHA * (Q12*x1_prev + Q22*x2_prev + Q23*x3_prev + Q24*x4_prev + P2);
    x3 = x3_prev - ALPHA * (Q13*x1_prev + Q23*x2_prev + Q33*x3_prev + Q34*x4_prev + P3);
    x4 = x4_prev - ALPHA * (Q14*x1_prev + Q24*x2_prev + Q34*x3_prev + Q44*x4_prev + P4);

    //@ ghost double e1  = x1_prev - x1_opt;
    //@ ghost double e2  = x2_prev - x2_opt;
    //@ ghost double e3  = x3_prev - x3_opt;
    //@ ghost double e4  = x4_prev - x4_opt;

    //@ ghost double en1 = x1 - x1_opt;
    //@ ghost double en2 = x2 - x2_opt;
    //@ ghost double en3 = x3 - x3_opt;
    //@ ghost double en4 = x4 - x4_opt;

    //@ assert en1 == step1(Q11, Q12, Q13, Q14, e1, e2, e3, e4);
    //@ assert en2 == step2(Q12, Q22, Q23, Q24, e1, e2, e3, e4);
    //@ assert en3 == step3(Q13, Q23, Q33, Q34, e1, e2, e3, e4);
    //@ assert en4 == step4(Q14, Q24, Q34, Q44, e1, e2, e3, e4);

    //@ assert normN(en1, en2, en3, en4) <= (RHO*RHO) * normN(e1, e2, e3, e4);

  }

  out.x1 = x1;
  out.x2 = x2;
  out.x3 = x3;
  out.x4 = x4;
  return out;
}
