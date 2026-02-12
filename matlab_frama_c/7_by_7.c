#include <math.h>

#define ALPHA 0.104805686894937  // from lessard_gd_params(m,L)
#define RHO   0.999878860086709

#define x1_opt 1.000000000000000
#define x2_opt 1.000000000000000
#define x3_opt 1.000000000000000
#define x4_opt 1.000000000000000
#define x5_opt 1.000000000000000
#define x6_opt 1.000000000000000
#define x7_opt 1.000000000000000

static const double Q11 = 2.876703459121914;
static const double Q12 = -0.132488772246795;
static const double Q13 = 0.985664960796870;
static const double Q14 = 1.404129026771396;
static const double Q15 = -1.508894848264346;
static const double Q16 = -0.441917665248863;
static const double Q17 = 2.115850668173503;
static const double Q22 = 1.766592833986310;
static const double Q23 = -0.709120068825426;
static const double Q24 = -0.216321849883541;
static const double Q25 = 1.604219343958993;
static const double Q26 = -0.551537870327419;
static const double Q27 = 1.396264752347000;
static const double Q33 = 4.065567374585485;
static const double Q34 = 2.933698672934842;
static const double Q35 = -1.478374669987028;
static const double Q36 = 0.442618660844663;
static const double Q37 = 0.232960106447127;
static const double Q44 = 6.371129508211789;
static const double Q45 = -1.305953526220757;
static const double Q46 = 3.845381040754148;
static const double Q47 = -2.905005986542879;
static const double Q55 = 9.466300505146139;
static const double Q56 = -2.244403944845929;
static const double Q57 = -6.645394652797965;
static const double Q66 = 6.493177485199670;
static const double Q67 = -2.839913163441020;
static const double Q77 = 13.259204953706925;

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
    logic real normN(real a1, real a2, real a3, real a4, real a5, real a6, real a7) =
      sqr(a1) + sqr(a2) + sqr(a3) + sqr(a4) + sqr(a5) + sqr(a6) + sqr(a7);
*/

typedef struct { double x1; double x2; double x3; double x4; double x5; double x6; double x7; } vec7;

/*@
    logic real step1(real e1, real e2, real e3, real e4, real e5, real e6, real e7) =
    e1 - ALPHA*(Q11*e1 + Q12*e2 + Q13*e3 + Q14*e4 + Q15*e5 + Q16*e6 + Q17*e7);
    logic real step2(real e1, real e2, real e3, real e4, real e5, real e6, real e7) =
    e2 - ALPHA*(Q12*e1 + Q22*e2 + Q23*e3 + Q24*e4 + Q25*e5 + Q26*e6 + Q27*e7);
    logic real step3(real e1, real e2, real e3, real e4, real e5, real e6, real e7) =
    e3 - ALPHA*(Q13*e1 + Q23*e2 + Q33*e3 + Q34*e4 + Q35*e5 + Q36*e6 + Q37*e7);
    logic real step4(real e1, real e2, real e3, real e4, real e5, real e6, real e7) =
    e4 - ALPHA*(Q14*e1 + Q24*e2 + Q34*e3 + Q44*e4 + Q45*e5 + Q46*e6 + Q47*e7);
    logic real step5(real e1, real e2, real e3, real e4, real e5, real e6, real e7) =
    e5 - ALPHA*(Q15*e1 + Q25*e2 + Q35*e3 + Q45*e4 + Q55*e5 + Q56*e6 + Q57*e7);
    logic real step6(real e1, real e2, real e3, real e4, real e5, real e6, real e7) =
    e6 - ALPHA*(Q16*e1 + Q26*e2 + Q36*e3 + Q46*e4 + Q56*e5 + Q66*e6 + Q67*e7);
    logic real step7(real e1, real e2, real e3, real e4, real e5, real e6, real e7) =
    e7 - ALPHA*(Q17*e1 + Q27*e2 + Q37*e3 + Q47*e4 + Q57*e5 + Q67*e6 + Q77*e7);
*/

/*@ axiomatic CoupledGDContraction {
  axiom one_step_contraction:
    \forall real e1, real e2, real e3, real e4, real e5, real e6, real e7;
      normN(step1(e1, e2, e3, e4, e5, e6, e7), step2(e1, e2, e3, e4, e5, e6, e7), step3(e1, e2, e3, e4, e5, e6, e7), step4(e1, e2, e3, e4, e5, e6, e7), step5(e1, e2, e3, e4, e5, e6, e7), step6(e1, e2, e3, e4, e5, e6, e7), step7(e1, e2, e3, e4, e5, e6, e7))
      <= (RHO*RHO) * normN(e1, e2, e3, e4, e5, e6, e7);
}
*/

/*@
  requires 0 <= i;
  requires lambda >= 0.0;

  // Optimality conditions: Q*x_opt + P == 0
  requires Q11*x1_opt + Q12*x2_opt + Q13*x3_opt + Q14*x4_opt + Q15*x5_opt + Q16*x6_opt + Q17*x7_opt + P1 == 0.0;
  requires Q12*x1_opt + Q22*x2_opt + Q23*x3_opt + Q24*x4_opt + Q25*x5_opt + Q26*x6_opt + Q27*x7_opt + P2 == 0.0;
  requires Q13*x1_opt + Q23*x2_opt + Q33*x3_opt + Q34*x4_opt + Q35*x5_opt + Q36*x6_opt + Q37*x7_opt + P3 == 0.0;
  requires Q14*x1_opt + Q24*x2_opt + Q34*x3_opt + Q44*x4_opt + Q45*x5_opt + Q46*x6_opt + Q47*x7_opt + P4 == 0.0;
  requires Q15*x1_opt + Q25*x2_opt + Q35*x3_opt + Q45*x4_opt + Q55*x5_opt + Q56*x6_opt + Q57*x7_opt + P5 == 0.0;
  requires Q16*x1_opt + Q26*x2_opt + Q36*x3_opt + Q46*x4_opt + Q56*x5_opt + Q66*x6_opt + Q67*x7_opt + P6 == 0.0;
  requires Q17*x1_opt + Q27*x2_opt + Q37*x3_opt + Q47*x4_opt + Q57*x5_opt + Q67*x6_opt + Q77*x7_opt + P7 == 0.0;

  requires normN(x1_init - x1_opt, x2_init - x2_opt, x3_init - x3_opt, x4_init - x4_opt, x5_init - x5_opt, x6_init - x6_opt, x7_init - x7_opt) <= lambda;

  assigns \nothing;

  ensures normN(\result.x1 - x1_opt, \result.x2 - x2_opt, \result.x3 - x3_opt, \result.x4 - x4_opt, \result.x5 - x5_opt, \result.x6 - x6_opt, \result.x7 - x7_opt) <= \pow(RHO*RHO, i) * lambda;
*/

vec7 gradient_descent_7x7(double x1_init, double x2_init, double x3_init, double x4_init, double x5_init, double x6_init, double x7_init, double P1, double P2, double P3, double P4, double P5, double P6, double P7, double lambda, int i) {
  vec7 out;

  double x1 = x1_init;
  double x2 = x2_init;
  double x3 = x3_init;
  double x4 = x4_init;
  double x5 = x5_init;
  double x6 = x6_init;
  double x7 = x7_init;

  double x1_prev = x1_init;
  double x2_prev = x2_init;
  double x3_prev = x3_init;
  double x4_prev = x4_init;
  double x5_prev = x5_init;
  double x6_prev = x6_init;
  double x7_prev = x7_init;

  /*@
    loop invariant 0 <= j <= i;

    // Main invariant in x-space:
    loop invariant normN(x1 - x1_opt, x2 - x2_opt, x3 - x3_opt, x4 - x4_opt, x5 - x5_opt, x6 - x6_opt, x7 - x7_opt) <= \pow(RHO*RHO, j) * lambda;

    loop assigns j, x1, x2, x3, x4, x5, x6, x7, x1_prev, x2_prev, x3_prev, x4_prev, x5_prev, x6_prev, x7_prev;
    loop variant i - j;
  */
  for (int j = 0; j < i; j++) {

    x1_prev = x1;
    x2_prev = x2;
    x3_prev = x3;
    x4_prev = x4;
    x5_prev = x5;
    x6_prev = x6;
    x7_prev = x7;

    x1 = x1_prev - ALPHA * (Q11*x1_prev + Q12*x2_prev + Q13*x3_prev + Q14*x4_prev + Q15*x5_prev + Q16*x6_prev + Q17*x7_prev + P1);
    x2 = x2_prev - ALPHA * (Q12*x1_prev + Q22*x2_prev + Q23*x3_prev + Q24*x4_prev + Q25*x5_prev + Q26*x6_prev + Q27*x7_prev + P2);
    x3 = x3_prev - ALPHA * (Q13*x1_prev + Q23*x2_prev + Q33*x3_prev + Q34*x4_prev + Q35*x5_prev + Q36*x6_prev + Q37*x7_prev + P3);
    x4 = x4_prev - ALPHA * (Q14*x1_prev + Q24*x2_prev + Q34*x3_prev + Q44*x4_prev + Q45*x5_prev + Q46*x6_prev + Q47*x7_prev + P4);
    x5 = x5_prev - ALPHA * (Q15*x1_prev + Q25*x2_prev + Q35*x3_prev + Q45*x4_prev + Q55*x5_prev + Q56*x6_prev + Q57*x7_prev + P5);
    x6 = x6_prev - ALPHA * (Q16*x1_prev + Q26*x2_prev + Q36*x3_prev + Q46*x4_prev + Q56*x5_prev + Q66*x6_prev + Q67*x7_prev + P6);
    x7 = x7_prev - ALPHA * (Q17*x1_prev + Q27*x2_prev + Q37*x3_prev + Q47*x4_prev + Q57*x5_prev + Q67*x6_prev + Q77*x7_prev + P7);

    //@ ghost double e1  = x1_prev - x1_opt;
    //@ ghost double e2  = x2_prev - x2_opt;
    //@ ghost double e3  = x3_prev - x3_opt;
    //@ ghost double e4  = x4_prev - x4_opt;
    //@ ghost double e5  = x5_prev - x5_opt;
    //@ ghost double e6  = x6_prev - x6_opt;
    //@ ghost double e7  = x7_prev - x7_opt;

    //@ ghost double en1 = x1 - x1_opt;
    //@ ghost double en2 = x2 - x2_opt;
    //@ ghost double en3 = x3 - x3_opt;
    //@ ghost double en4 = x4 - x4_opt;
    //@ ghost double en5 = x5 - x5_opt;
    //@ ghost double en6 = x6 - x6_opt;
    //@ ghost double en7 = x7 - x7_opt;

    //@ assert en1 == step1(e1, e2, e3, e4, e5, e6, e7);
    //@ assert en2 == step2(e1, e2, e3, e4, e5, e6, e7);
    //@ assert en3 == step3(e1, e2, e3, e4, e5, e6, e7);
    //@ assert en4 == step4(e1, e2, e3, e4, e5, e6, e7);
    //@ assert en5 == step5(e1, e2, e3, e4, e5, e6, e7);
    //@ assert en6 == step6(e1, e2, e3, e4, e5, e6, e7);
    //@ assert en7 == step7(e1, e2, e3, e4, e5, e6, e7);

    //@ assert normN(en1, en2, en3, en4, en5, en6, en7) <= (RHO*RHO) * normN(e1, e2, e3, e4, e5, e6, e7);

  }

  out.x1 = x1;
  out.x2 = x2;
  out.x3 = x3;
  out.x4 = x4;
  out.x5 = x5;
  out.x6 = x6;
  out.x7 = x7;
  return out;
}
