#include <math.h>

#define ALPHA 0.064645334752209  // from lessard_gd_params(m,L)
#define RHO   0.993625377612020

#define x1_opt 1.000000000000000
#define x2_opt 1.000000000000000
#define x3_opt 1.000000000000000
#define x4_opt 1.000000000000000
#define x5_opt 1.000000000000000
#define x6_opt 1.000000000000000
#define x7_opt 1.000000000000000
#define x8_opt 1.000000000000000
#define x9_opt 1.000000000000000
#define x10_opt 1.000000000000000
#define x11_opt 1.000000000000000
#define x12_opt 1.000000000000000

static const double Q11 = 9.738198091123964;
static const double Q12 = 1.194126934340957;
static const double Q13 = 4.796481758916952;
static const double Q14 = -0.864302310941487;
static const double Q15 = 2.988312076463749;
static const double Q16 = -3.910398006860549;
static const double Q17 = 2.092686286352849;
static const double Q18 = 3.317037187871551;
static const double Q19 = 0.627170170866061;
static const double Q110 = 1.197192465990037;
static const double Q111 = 2.922341615165585;
static const double Q112 = -2.263050363557398;
static const double Q22 = 5.515072888285157;
static const double Q23 = 2.960407694342600;
static const double Q24 = -1.161302828914037;
static const double Q25 = 4.717518408040829;
static const double Q26 = 0.432772655124739;
static const double Q27 = -0.811068497528287;
static const double Q28 = -1.448512250685322;
static const double Q29 = 2.177178252121985;
static const double Q210 = 0.895532392358311;
static const double Q211 = 1.385546624022072;
static const double Q212 = 1.494250302272264;
static const double Q33 = 7.378485769915691;
static const double Q34 = -1.795087159212799;
static const double Q35 = 3.184406422509799;
static const double Q36 = -1.434680420974470;
static const double Q37 = 0.879480224603925;
static const double Q38 = -1.146806477772871;
static const double Q39 = -2.477820113750559;
static const double Q310 = 3.314498730536418;
static const double Q311 = 0.720155686629088;
static const double Q312 = -2.293702993733200;
static const double Q44 = 9.024804716486271;
static const double Q45 = -1.971252462729753;
static const double Q46 = -0.235019090267567;
static const double Q47 = -3.705838042079649;
static const double Q48 = -2.006453033975064;
static const double Q49 = 2.659539657073702;
static const double Q410 = -1.328345525771544;
static const double Q411 = -4.479860378480110;
static const double Q412 = 3.121044738312447;
static const double Q55 = 11.870272170228695;
static const double Q56 = 4.999329747257294;
static const double Q57 = -1.673995152145647;
static const double Q58 = -0.604389111338403;
static const double Q59 = 0.223354718840174;
static const double Q510 = 5.275659528401960;
static const double Q511 = 1.805265462093232;
static const double Q512 = 5.268020793462819;
static const double Q66 = 9.424792934566351;
static const double Q67 = -2.418191292659766;
static const double Q68 = -3.270204114047441;
static const double Q69 = -0.560291329680504;
static const double Q610 = 7.018463736334277;
static const double Q611 = 2.362831616817345;
static const double Q612 = 4.107554337691384;
static const double Q77 = 6.487011251658442;
static const double Q78 = 0.055653396943858;
static const double Q79 = 2.643540242591590;
static const double Q710 = 1.404717982218019;
static const double Q711 = 0.529813269681008;
static const double Q712 = -4.806637883377004;
static const double Q88 = 7.112283670075710;
static const double Q89 = 0.464217794206069;
static const double Q810 = -4.265645934231459;
static const double Q811 = -0.209579131572545;
static const double Q812 = -1.273607666349015;
static const double Q99 = 13.230693546026908;
static const double Q910 = 0.426672038046186;
static const double Q911 = -3.922625882303060;
static const double Q912 = -0.494375529100565;
static const double Q1010 = 15.066861250056430;
static const double Q1011 = 3.776795860639774;
static const double Q1012 = 2.333325804179768;
static const double Q1111 = 15.768406398215053;
static const double Q1112 = -1.093431207676897;
static const double Q1212 = 11.186047507760550;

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
    logic real normN(real a1, real a2, real a3, real a4, real a5, real a6, real a7, real a8, real a9, real a10, real a11, real a12) =
      sqr(a1) + sqr(a2) + sqr(a3) + sqr(a4) + sqr(a5) + sqr(a6) + sqr(a7) + sqr(a8) + sqr(a9) + sqr(a10) + sqr(a11) + sqr(a12);
*/

typedef struct { double x1; double x2; double x3; double x4; double x5; double x6; double x7; double x8; double x9; double x10; double x11; double x12; } vec12;

/*@
    logic real step1(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12) =
    e1 - ALPHA*(Q11*e1 + Q12*e2 + Q13*e3 + Q14*e4 + Q15*e5 + Q16*e6 + Q17*e7 + Q18*e8 + Q19*e9 + Q110*e10 + Q111*e11 + Q112*e12);
    logic real step2(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12) =
    e2 - ALPHA*(Q12*e1 + Q22*e2 + Q23*e3 + Q24*e4 + Q25*e5 + Q26*e6 + Q27*e7 + Q28*e8 + Q29*e9 + Q210*e10 + Q211*e11 + Q212*e12);
    logic real step3(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12) =
    e3 - ALPHA*(Q13*e1 + Q23*e2 + Q33*e3 + Q34*e4 + Q35*e5 + Q36*e6 + Q37*e7 + Q38*e8 + Q39*e9 + Q310*e10 + Q311*e11 + Q312*e12);
    logic real step4(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12) =
    e4 - ALPHA*(Q14*e1 + Q24*e2 + Q34*e3 + Q44*e4 + Q45*e5 + Q46*e6 + Q47*e7 + Q48*e8 + Q49*e9 + Q410*e10 + Q411*e11 + Q412*e12);
    logic real step5(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12) =
    e5 - ALPHA*(Q15*e1 + Q25*e2 + Q35*e3 + Q45*e4 + Q55*e5 + Q56*e6 + Q57*e7 + Q58*e8 + Q59*e9 + Q510*e10 + Q511*e11 + Q512*e12);
    logic real step6(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12) =
    e6 - ALPHA*(Q16*e1 + Q26*e2 + Q36*e3 + Q46*e4 + Q56*e5 + Q66*e6 + Q67*e7 + Q68*e8 + Q69*e9 + Q610*e10 + Q611*e11 + Q612*e12);
    logic real step7(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12) =
    e7 - ALPHA*(Q17*e1 + Q27*e2 + Q37*e3 + Q47*e4 + Q57*e5 + Q67*e6 + Q77*e7 + Q78*e8 + Q79*e9 + Q710*e10 + Q711*e11 + Q712*e12);
    logic real step8(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12) =
    e8 - ALPHA*(Q18*e1 + Q28*e2 + Q38*e3 + Q48*e4 + Q58*e5 + Q68*e6 + Q78*e7 + Q88*e8 + Q89*e9 + Q810*e10 + Q811*e11 + Q812*e12);
    logic real step9(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12) =
    e9 - ALPHA*(Q19*e1 + Q29*e2 + Q39*e3 + Q49*e4 + Q59*e5 + Q69*e6 + Q79*e7 + Q89*e8 + Q99*e9 + Q910*e10 + Q911*e11 + Q912*e12);
    logic real step10(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12) =
    e10 - ALPHA*(Q110*e1 + Q210*e2 + Q310*e3 + Q410*e4 + Q510*e5 + Q610*e6 + Q710*e7 + Q810*e8 + Q910*e9 + Q1010*e10 + Q1011*e11 + Q1012*e12);
    logic real step11(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12) =
    e11 - ALPHA*(Q111*e1 + Q211*e2 + Q311*e3 + Q411*e4 + Q511*e5 + Q611*e6 + Q711*e7 + Q811*e8 + Q911*e9 + Q1011*e10 + Q1111*e11 + Q1112*e12);
    logic real step12(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12) =
    e12 - ALPHA*(Q112*e1 + Q212*e2 + Q312*e3 + Q412*e4 + Q512*e5 + Q612*e6 + Q712*e7 + Q812*e8 + Q912*e9 + Q1012*e10 + Q1112*e11 + Q1212*e12);
*/

/*@ axiomatic CoupledGDContraction {
  axiom one_step_contraction:
    \forall real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12;
      normN(step1(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12), step2(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12), step3(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12), step4(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12), step5(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12), step6(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12), step7(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12), step8(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12), step9(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12), step10(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12), step11(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12), step12(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12))
      <= (RHO*RHO) * normN(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12);
}
*/

/*@
  requires 0 <= i;
  requires lambda >= 0.0;

  // Optimality conditions: Q*x_opt + P == 0
  requires Q11*x1_opt + Q12*x2_opt + Q13*x3_opt + Q14*x4_opt + Q15*x5_opt + Q16*x6_opt + Q17*x7_opt + Q18*x8_opt + Q19*x9_opt + Q110*x10_opt + Q111*x11_opt + Q112*x12_opt + P1 == 0.0;
  requires Q12*x1_opt + Q22*x2_opt + Q23*x3_opt + Q24*x4_opt + Q25*x5_opt + Q26*x6_opt + Q27*x7_opt + Q28*x8_opt + Q29*x9_opt + Q210*x10_opt + Q211*x11_opt + Q212*x12_opt + P2 == 0.0;
  requires Q13*x1_opt + Q23*x2_opt + Q33*x3_opt + Q34*x4_opt + Q35*x5_opt + Q36*x6_opt + Q37*x7_opt + Q38*x8_opt + Q39*x9_opt + Q310*x10_opt + Q311*x11_opt + Q312*x12_opt + P3 == 0.0;
  requires Q14*x1_opt + Q24*x2_opt + Q34*x3_opt + Q44*x4_opt + Q45*x5_opt + Q46*x6_opt + Q47*x7_opt + Q48*x8_opt + Q49*x9_opt + Q410*x10_opt + Q411*x11_opt + Q412*x12_opt + P4 == 0.0;
  requires Q15*x1_opt + Q25*x2_opt + Q35*x3_opt + Q45*x4_opt + Q55*x5_opt + Q56*x6_opt + Q57*x7_opt + Q58*x8_opt + Q59*x9_opt + Q510*x10_opt + Q511*x11_opt + Q512*x12_opt + P5 == 0.0;
  requires Q16*x1_opt + Q26*x2_opt + Q36*x3_opt + Q46*x4_opt + Q56*x5_opt + Q66*x6_opt + Q67*x7_opt + Q68*x8_opt + Q69*x9_opt + Q610*x10_opt + Q611*x11_opt + Q612*x12_opt + P6 == 0.0;
  requires Q17*x1_opt + Q27*x2_opt + Q37*x3_opt + Q47*x4_opt + Q57*x5_opt + Q67*x6_opt + Q77*x7_opt + Q78*x8_opt + Q79*x9_opt + Q710*x10_opt + Q711*x11_opt + Q712*x12_opt + P7 == 0.0;
  requires Q18*x1_opt + Q28*x2_opt + Q38*x3_opt + Q48*x4_opt + Q58*x5_opt + Q68*x6_opt + Q78*x7_opt + Q88*x8_opt + Q89*x9_opt + Q810*x10_opt + Q811*x11_opt + Q812*x12_opt + P8 == 0.0;
  requires Q19*x1_opt + Q29*x2_opt + Q39*x3_opt + Q49*x4_opt + Q59*x5_opt + Q69*x6_opt + Q79*x7_opt + Q89*x8_opt + Q99*x9_opt + Q910*x10_opt + Q911*x11_opt + Q912*x12_opt + P9 == 0.0;
  requires Q110*x1_opt + Q210*x2_opt + Q310*x3_opt + Q410*x4_opt + Q510*x5_opt + Q610*x6_opt + Q710*x7_opt + Q810*x8_opt + Q910*x9_opt + Q1010*x10_opt + Q1011*x11_opt + Q1012*x12_opt + P10 == 0.0;
  requires Q111*x1_opt + Q211*x2_opt + Q311*x3_opt + Q411*x4_opt + Q511*x5_opt + Q611*x6_opt + Q711*x7_opt + Q811*x8_opt + Q911*x9_opt + Q1011*x10_opt + Q1111*x11_opt + Q1112*x12_opt + P11 == 0.0;
  requires Q112*x1_opt + Q212*x2_opt + Q312*x3_opt + Q412*x4_opt + Q512*x5_opt + Q612*x6_opt + Q712*x7_opt + Q812*x8_opt + Q912*x9_opt + Q1012*x10_opt + Q1112*x11_opt + Q1212*x12_opt + P12 == 0.0;

  requires normN(x1_init - x1_opt, x2_init - x2_opt, x3_init - x3_opt, x4_init - x4_opt, x5_init - x5_opt, x6_init - x6_opt, x7_init - x7_opt, x8_init - x8_opt, x9_init - x9_opt, x10_init - x10_opt, x11_init - x11_opt, x12_init - x12_opt) <= lambda;

  assigns \nothing;

  ensures normN(\result.x1 - x1_opt, \result.x2 - x2_opt, \result.x3 - x3_opt, \result.x4 - x4_opt, \result.x5 - x5_opt, \result.x6 - x6_opt, \result.x7 - x7_opt, \result.x8 - x8_opt, \result.x9 - x9_opt, \result.x10 - x10_opt, \result.x11 - x11_opt, \result.x12 - x12_opt) <= \pow(RHO*RHO, i) * lambda;
*/

vec12 gradient_descent_12x12(double x1_init, double x2_init, double x3_init, double x4_init, double x5_init, double x6_init, double x7_init, double x8_init, double x9_init, double x10_init, double x11_init, double x12_init, double P1, double P2, double P3, double P4, double P5, double P6, double P7, double P8, double P9, double P10, double P11, double P12, double lambda, int i) {
  vec12 out;

  double x1 = x1_init;
  double x2 = x2_init;
  double x3 = x3_init;
  double x4 = x4_init;
  double x5 = x5_init;
  double x6 = x6_init;
  double x7 = x7_init;
  double x8 = x8_init;
  double x9 = x9_init;
  double x10 = x10_init;
  double x11 = x11_init;
  double x12 = x12_init;

  double x1_prev = x1_init;
  double x2_prev = x2_init;
  double x3_prev = x3_init;
  double x4_prev = x4_init;
  double x5_prev = x5_init;
  double x6_prev = x6_init;
  double x7_prev = x7_init;
  double x8_prev = x8_init;
  double x9_prev = x9_init;
  double x10_prev = x10_init;
  double x11_prev = x11_init;
  double x12_prev = x12_init;

  /*@
    loop invariant 0 <= j <= i;

    // Main invariant in x-space:
    loop invariant normN(x1 - x1_opt, x2 - x2_opt, x3 - x3_opt, x4 - x4_opt, x5 - x5_opt, x6 - x6_opt, x7 - x7_opt, x8 - x8_opt, x9 - x9_opt, x10 - x10_opt, x11 - x11_opt, x12 - x12_opt) <= \pow(RHO*RHO, j) * lambda;

    loop assigns j, x1, x2, x3, x4, x5, x6, x7, x8, x9, x10, x11, x12, x1_prev, x2_prev, x3_prev, x4_prev, x5_prev, x6_prev, x7_prev, x8_prev, x9_prev, x10_prev, x11_prev, x12_prev;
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
    x8_prev = x8;
    x9_prev = x9;
    x10_prev = x10;
    x11_prev = x11;
    x12_prev = x12;

    x1 = x1_prev - ALPHA * (Q11*x1_prev + Q12*x2_prev + Q13*x3_prev + Q14*x4_prev + Q15*x5_prev + Q16*x6_prev + Q17*x7_prev + Q18*x8_prev + Q19*x9_prev + Q110*x10_prev + Q111*x11_prev + Q112*x12_prev + P1);
    x2 = x2_prev - ALPHA * (Q12*x1_prev + Q22*x2_prev + Q23*x3_prev + Q24*x4_prev + Q25*x5_prev + Q26*x6_prev + Q27*x7_prev + Q28*x8_prev + Q29*x9_prev + Q210*x10_prev + Q211*x11_prev + Q212*x12_prev + P2);
    x3 = x3_prev - ALPHA * (Q13*x1_prev + Q23*x2_prev + Q33*x3_prev + Q34*x4_prev + Q35*x5_prev + Q36*x6_prev + Q37*x7_prev + Q38*x8_prev + Q39*x9_prev + Q310*x10_prev + Q311*x11_prev + Q312*x12_prev + P3);
    x4 = x4_prev - ALPHA * (Q14*x1_prev + Q24*x2_prev + Q34*x3_prev + Q44*x4_prev + Q45*x5_prev + Q46*x6_prev + Q47*x7_prev + Q48*x8_prev + Q49*x9_prev + Q410*x10_prev + Q411*x11_prev + Q412*x12_prev + P4);
    x5 = x5_prev - ALPHA * (Q15*x1_prev + Q25*x2_prev + Q35*x3_prev + Q45*x4_prev + Q55*x5_prev + Q56*x6_prev + Q57*x7_prev + Q58*x8_prev + Q59*x9_prev + Q510*x10_prev + Q511*x11_prev + Q512*x12_prev + P5);
    x6 = x6_prev - ALPHA * (Q16*x1_prev + Q26*x2_prev + Q36*x3_prev + Q46*x4_prev + Q56*x5_prev + Q66*x6_prev + Q67*x7_prev + Q68*x8_prev + Q69*x9_prev + Q610*x10_prev + Q611*x11_prev + Q612*x12_prev + P6);
    x7 = x7_prev - ALPHA * (Q17*x1_prev + Q27*x2_prev + Q37*x3_prev + Q47*x4_prev + Q57*x5_prev + Q67*x6_prev + Q77*x7_prev + Q78*x8_prev + Q79*x9_prev + Q710*x10_prev + Q711*x11_prev + Q712*x12_prev + P7);
    x8 = x8_prev - ALPHA * (Q18*x1_prev + Q28*x2_prev + Q38*x3_prev + Q48*x4_prev + Q58*x5_prev + Q68*x6_prev + Q78*x7_prev + Q88*x8_prev + Q89*x9_prev + Q810*x10_prev + Q811*x11_prev + Q812*x12_prev + P8);
    x9 = x9_prev - ALPHA * (Q19*x1_prev + Q29*x2_prev + Q39*x3_prev + Q49*x4_prev + Q59*x5_prev + Q69*x6_prev + Q79*x7_prev + Q89*x8_prev + Q99*x9_prev + Q910*x10_prev + Q911*x11_prev + Q912*x12_prev + P9);
    x10 = x10_prev - ALPHA * (Q110*x1_prev + Q210*x2_prev + Q310*x3_prev + Q410*x4_prev + Q510*x5_prev + Q610*x6_prev + Q710*x7_prev + Q810*x8_prev + Q910*x9_prev + Q1010*x10_prev + Q1011*x11_prev + Q1012*x12_prev + P10);
    x11 = x11_prev - ALPHA * (Q111*x1_prev + Q211*x2_prev + Q311*x3_prev + Q411*x4_prev + Q511*x5_prev + Q611*x6_prev + Q711*x7_prev + Q811*x8_prev + Q911*x9_prev + Q1011*x10_prev + Q1111*x11_prev + Q1112*x12_prev + P11);
    x12 = x12_prev - ALPHA * (Q112*x1_prev + Q212*x2_prev + Q312*x3_prev + Q412*x4_prev + Q512*x5_prev + Q612*x6_prev + Q712*x7_prev + Q812*x8_prev + Q912*x9_prev + Q1012*x10_prev + Q1112*x11_prev + Q1212*x12_prev + P12);

    //@ ghost double e1  = x1_prev - x1_opt;
    //@ ghost double e2  = x2_prev - x2_opt;
    //@ ghost double e3  = x3_prev - x3_opt;
    //@ ghost double e4  = x4_prev - x4_opt;
    //@ ghost double e5  = x5_prev - x5_opt;
    //@ ghost double e6  = x6_prev - x6_opt;
    //@ ghost double e7  = x7_prev - x7_opt;
    //@ ghost double e8  = x8_prev - x8_opt;
    //@ ghost double e9  = x9_prev - x9_opt;
    //@ ghost double e10  = x10_prev - x10_opt;
    //@ ghost double e11  = x11_prev - x11_opt;
    //@ ghost double e12  = x12_prev - x12_opt;

    //@ ghost double en1 = x1 - x1_opt;
    //@ ghost double en2 = x2 - x2_opt;
    //@ ghost double en3 = x3 - x3_opt;
    //@ ghost double en4 = x4 - x4_opt;
    //@ ghost double en5 = x5 - x5_opt;
    //@ ghost double en6 = x6 - x6_opt;
    //@ ghost double en7 = x7 - x7_opt;
    //@ ghost double en8 = x8 - x8_opt;
    //@ ghost double en9 = x9 - x9_opt;
    //@ ghost double en10 = x10 - x10_opt;
    //@ ghost double en11 = x11 - x11_opt;
    //@ ghost double en12 = x12 - x12_opt;

    //@ assert en1 == step1(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12);
    //@ assert en2 == step2(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12);
    //@ assert en3 == step3(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12);
    //@ assert en4 == step4(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12);
    //@ assert en5 == step5(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12);
    //@ assert en6 == step6(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12);
    //@ assert en7 == step7(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12);
    //@ assert en8 == step8(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12);
    //@ assert en9 == step9(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12);
    //@ assert en10 == step10(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12);
    //@ assert en11 == step11(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12);
    //@ assert en12 == step12(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12);

    //@ assert normN(en1, en2, en3, en4, en5, en6, en7, en8, en9, en10, en11, en12) <= (RHO*RHO) * normN(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12);

  }

  out.x1 = x1;
  out.x2 = x2;
  out.x3 = x3;
  out.x4 = x4;
  out.x5 = x5;
  out.x6 = x6;
  out.x7 = x7;
  out.x8 = x8;
  out.x9 = x9;
  out.x10 = x10;
  out.x11 = x11;
  out.x12 = x12;
  return out;
}
