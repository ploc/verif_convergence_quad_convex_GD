#include <math.h>

#define ALPHA 0.147067198207601  // from lessard_gd_params(m,L)
#define RHO   0.998602919434078

#define x1_opt 1.000000000000000
#define x2_opt 1.000000000000000
#define x3_opt 1.000000000000000
#define x4_opt 1.000000000000000
#define x5_opt 1.000000000000000

static const double Q11 = 3.267804142592940;
static const double Q12 = -0.088748408609448;
static const double Q13 = -0.420471339771089;
static const double Q14 = -2.603009636082683;
static const double Q15 = -2.101692391472475;
static const double Q22 = 1.576603439018676;
static const double Q23 = -1.018155104580532;
static const double Q24 = 0.050983848923971;
static const double Q25 = 3.146978942963639;
static const double Q33 = 3.778760287375989;
static const double Q34 = -0.784445265978660;
static const double Q35 = -4.007979874551050;
static const double Q44 = 4.485255771268221;
static const double Q45 = 2.569941960341202;
static const double Q55 = 9.131486990492517;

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
    logic real normN(real a1, real a2, real a3, real a4, real a5) =
      sqr(a1) + sqr(a2) + sqr(a3) + sqr(a4) + sqr(a5);
*/

typedef struct { double x1; double x2; double x3; double x4; double x5; } vec5;

/*@
    logic real step1(real e1, real e2, real e3, real e4, real e5) =
    e1 - ALPHA*(Q11*e1 + Q12*e2 + Q13*e3 + Q14*e4 + Q15*e5);
    logic real step2(real e1, real e2, real e3, real e4, real e5) =
    e2 - ALPHA*(Q12*e1 + Q22*e2 + Q23*e3 + Q24*e4 + Q25*e5);
    logic real step3(real e1, real e2, real e3, real e4, real e5) =
    e3 - ALPHA*(Q13*e1 + Q23*e2 + Q33*e3 + Q34*e4 + Q35*e5);
    logic real step4(real e1, real e2, real e3, real e4, real e5) =
    e4 - ALPHA*(Q14*e1 + Q24*e2 + Q34*e3 + Q44*e4 + Q45*e5);
    logic real step5(real e1, real e2, real e3, real e4, real e5) =
    e5 - ALPHA*(Q15*e1 + Q25*e2 + Q35*e3 + Q45*e4 + Q55*e5);
*/

/*@ axiomatic CoupledGDContraction {
  axiom one_step_contraction:
    \forall real e1, real e2, real e3, real e4, real e5;
      normN(step1(e1, e2, e3, e4, e5), step2(e1, e2, e3, e4, e5), step3(e1, e2, e3, e4, e5), step4(e1, e2, e3, e4, e5), step5(e1, e2, e3, e4, e5))
      <= (RHO*RHO) * normN(e1, e2, e3, e4, e5);
}
*/

/*@
  requires 0 <= i;
  requires lambda >= 0.0;

  // Optimality conditions: Q*x_opt + P == 0
  requires Q11*x1_opt + Q12*x2_opt + Q13*x3_opt + Q14*x4_opt + Q15*x5_opt + P1 == 0.0;
  requires Q12*x1_opt + Q22*x2_opt + Q23*x3_opt + Q24*x4_opt + Q25*x5_opt + P2 == 0.0;
  requires Q13*x1_opt + Q23*x2_opt + Q33*x3_opt + Q34*x4_opt + Q35*x5_opt + P3 == 0.0;
  requires Q14*x1_opt + Q24*x2_opt + Q34*x3_opt + Q44*x4_opt + Q45*x5_opt + P4 == 0.0;
  requires Q15*x1_opt + Q25*x2_opt + Q35*x3_opt + Q45*x4_opt + Q55*x5_opt + P5 == 0.0;

  requires normN(x1_init - x1_opt, x2_init - x2_opt, x3_init - x3_opt, x4_init - x4_opt, x5_init - x5_opt) <= lambda;

  assigns \nothing;

  ensures normN(\result.x1 - x1_opt, \result.x2 - x2_opt, \result.x3 - x3_opt, \result.x4 - x4_opt, \result.x5 - x5_opt) <= \pow(RHO*RHO, i) * lambda;
*/

vec5 gradient_descent_5x5(double x1_init, double x2_init, double x3_init, double x4_init, double x5_init, double P1, double P2, double P3, double P4, double P5, double lambda, int i) {
  vec5 out;

  double x1 = x1_init;
  double x2 = x2_init;
  double x3 = x3_init;
  double x4 = x4_init;
  double x5 = x5_init;

  double x1_prev = x1_init;
  double x2_prev = x2_init;
  double x3_prev = x3_init;
  double x4_prev = x4_init;
  double x5_prev = x5_init;

  /*@
    loop invariant 0 <= j <= i;

    // Main invariant in x-space:
    loop invariant normN(x1 - x1_opt, x2 - x2_opt, x3 - x3_opt, x4 - x4_opt, x5 - x5_opt) <= \pow(RHO*RHO, j) * lambda;

    loop assigns j, x1, x2, x3, x4, x5, x1_prev, x2_prev, x3_prev, x4_prev, x5_prev;
    loop variant i - j;
  */
  for (int j = 0; j < i; j++) {

    x1_prev = x1;
    x2_prev = x2;
    x3_prev = x3;
    x4_prev = x4;
    x5_prev = x5;

    x1 = x1_prev - ALPHA * (Q11*x1_prev + Q12*x2_prev + Q13*x3_prev + Q14*x4_prev + Q15*x5_prev + P1);
    x2 = x2_prev - ALPHA * (Q12*x1_prev + Q22*x2_prev + Q23*x3_prev + Q24*x4_prev + Q25*x5_prev + P2);
    x3 = x3_prev - ALPHA * (Q13*x1_prev + Q23*x2_prev + Q33*x3_prev + Q34*x4_prev + Q35*x5_prev + P3);
    x4 = x4_prev - ALPHA * (Q14*x1_prev + Q24*x2_prev + Q34*x3_prev + Q44*x4_prev + Q45*x5_prev + P4);
    x5 = x5_prev - ALPHA * (Q15*x1_prev + Q25*x2_prev + Q35*x3_prev + Q45*x4_prev + Q55*x5_prev + P5);

    //@ ghost double e1  = x1_prev - x1_opt;
    //@ ghost double e2  = x2_prev - x2_opt;
    //@ ghost double e3  = x3_prev - x3_opt;
    //@ ghost double e4  = x4_prev - x4_opt;
    //@ ghost double e5  = x5_prev - x5_opt;

    //@ ghost double en1 = x1 - x1_opt;
    //@ ghost double en2 = x2 - x2_opt;
    //@ ghost double en3 = x3 - x3_opt;
    //@ ghost double en4 = x4 - x4_opt;
    //@ ghost double en5 = x5 - x5_opt;

    //@ assert en1 == step1(e1, e2, e3, e4, e5);
    //@ assert en2 == step2(e1, e2, e3, e4, e5);
    //@ assert en3 == step3(e1, e2, e3, e4, e5);
    //@ assert en4 == step4(e1, e2, e3, e4, e5);
    //@ assert en5 == step5(e1, e2, e3, e4, e5);

    //@ assert normN(en1, en2, en3, en4, en5) <= (RHO*RHO) * normN(e1, e2, e3, e4, e5);

  }

  out.x1 = x1;
  out.x2 = x2;
  out.x3 = x3;
  out.x4 = x4;
  out.x5 = x5;
  return out;
}
