#include <math.h>

#define ALPHA 0.179322093225385  // from lessard_gd_params(m,L)
#define RHO   0.844893922784943

#define x1_opt 1.000000000000000
#define x2_opt 1.000000000000000
#define x3_opt 1.000000000000000

//static const double Q11 = 8.906962711517636;
//static const double Q12 = 2.613704525601563;
//static const double Q13 = 1.190745177342673;
//static const double Q22 = 4.003200369122015;
//static const double Q23 = 1.027858398470249;
//static const double Q33 = 1.220707551222665;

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
    logic real normN(real a1, real a2, real a3) =
      sqr(a1) + sqr(a2) + sqr(a3);
*/

typedef struct { double x1; double x2; double x3; } vec3;

/*@
  logic real step1(real q11, real q12, real q13, real e1, real e2, real e3) =
    e1 - ALPHA*(q11*e1 + q12*e2 + q13*e3);

  logic real step2(real q21, real q22, real q23, real e1, real e2, real e3) =
    e2 - ALPHA*(q21*e1 + q22*e2 + q23*e3);

  logic real step3(real q31, real q32, real q33, real e1, real e2, real e3) =
    e3 - ALPHA*(q31*e1 + q32*e2 + q33*e3);

*/

/*@ axiomatic CoupledGDContraction {
  axiom one_step_contraction:
    \forall real e1, real e2, real e3, real q11, real q12, real q13, real q22, real q23, real q33;
      normN(step1(q11, q12, q13, e1, e2, e3), step2(q12, q22, q23, e1, e2, e3), step3(q13, q23, q33, e1, e2, e3))
      <= (RHO*RHO) * normN(e1, e2, e3);
}
*/

/*@
  requires 0 <= i;
  requires lambda >= 0.0;

  // Optimality conditions: Q*x_opt + P == 0
  requires Q11*x1_opt + Q12*x2_opt + Q13*x3_opt + P1 == 0.0;
  requires Q12*x1_opt + Q22*x2_opt + Q23*x3_opt + P2 == 0.0;
  requires Q13*x1_opt + Q23*x2_opt + Q33*x3_opt + P3 == 0.0;

  requires normN(x1_init - x1_opt, x2_init - x2_opt, x3_init - x3_opt) <= lambda;

  assigns \nothing;

  ensures normN(\result.x1 - x1_opt, \result.x2 - x2_opt, \result.x3 - x3_opt) <= \pow(RHO*RHO, i) * lambda;
*/

vec3 gradient_descent_3x3(double Q11, double Q12, double Q13, double Q22, double Q23, double Q33, double x1_init, double x2_init, double x3_init, double P1, double P2, double P3, double lambda, int i) {
  vec3 out;

  double x1 = x1_init;
  double x2 = x2_init;
  double x3 = x3_init;

  double x1_prev = x1_init;
  double x2_prev = x2_init;
  double x3_prev = x3_init;

  /*@
    loop invariant 0 <= j <= i;

    // Main invariant in x-space:
    loop invariant normN(x1 - x1_opt, x2 - x2_opt, x3 - x3_opt) <= \pow(RHO*RHO, j) * lambda;

    loop assigns j, x1, x2, x3, x1_prev, x2_prev, x3_prev;
    loop variant i - j;
  */
  for (int j = 0; j < i; j++) {

    x1_prev = x1;
    x2_prev = x2;
    x3_prev = x3;

    x1 = x1_prev - ALPHA * (Q11*x1_prev + Q12*x2_prev + Q13*x3_prev + P1);
    x2 = x2_prev - ALPHA * (Q12*x1_prev + Q22*x2_prev + Q23*x3_prev + P2);
    x3 = x3_prev - ALPHA * (Q13*x1_prev + Q23*x2_prev + Q33*x3_prev + P3);

    //@ ghost double e1  = x1_prev - x1_opt;
    //@ ghost double e2  = x2_prev - x2_opt;
    //@ ghost double e3  = x3_prev - x3_opt;

    //@ ghost double en1 = x1 - x1_opt;
    //@ ghost double en2 = x2 - x2_opt;
    //@ ghost double en3 = x3 - x3_opt;

    //@ assert en1 == step1(Q11, Q12, Q13, e1, e2, e3);
    //@ assert en2 == step2(Q12, Q22, Q23, e1, e2, e3);
    //@ assert en3 == step3(Q13, Q23, Q33, e1, e2, e3);

    //@ assert normN(en1, en2, en3) <= (RHO*RHO) * normN(e1, e2, e3);

  }

  out.x1 = x1;
  out.x2 = x2;
  out.x3 = x3;
  return out;
}
