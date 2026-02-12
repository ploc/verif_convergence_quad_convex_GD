#include <math.h>

#define ALPHA 0.065825006188950  // from lessard_gd_params(m,L)
#define RHO   0.994334429450261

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

static const double Q11 = 11.894588674957168;
static const double Q12 = -4.113808910433833;
static const double Q13 = -5.434094249782309;
static const double Q14 = 2.877083362478261;
static const double Q15 = -5.572183133026964;
static const double Q16 = -0.574388619043988;
static const double Q17 = -7.193445740479691;
static const double Q18 = -3.583398293235577;
static const double Q19 = -0.136186524362593;
static const double Q110 = 1.367758883344301;
static const double Q22 = 4.471449805226619;
static const double Q23 = 1.723509538353939;
static const double Q24 = -1.810211315431651;
static const double Q25 = 4.189853157380509;
static const double Q26 = -1.332203932725195;
static const double Q27 = 3.056926877038925;
static const double Q28 = 0.879738710525564;
static const double Q29 = -0.527674570677150;
static const double Q210 = 0.799631892598003;
static const double Q33 = 6.282503197198279;
static const double Q34 = -0.958536679227699;
static const double Q35 = 1.890384774500572;
static const double Q36 = -0.380450686240568;
static const double Q37 = 0.614090592243024;
static const double Q38 = 2.639218361140065;
static const double Q39 = 2.137373633490457;
static const double Q310 = -1.815462248090075;
static const double Q44 = 7.923148913150148;
static const double Q45 = -1.730177757715565;
static const double Q46 = 3.101147875615979;
static const double Q47 = 0.089949389896205;
static const double Q48 = -4.296602980373414;
static const double Q49 = 2.632745407790908;
static const double Q410 = 1.158125773872252;
static const double Q55 = 8.529043820876941;
static const double Q56 = -2.179537885919263;
static const double Q57 = 0.763167929538972;
static const double Q58 = 2.162820316008593;
static const double Q59 = -1.144247931978889;
static const double Q510 = 2.438953205192954;
static const double Q66 = 5.378214439827550;
static const double Q67 = 5.104666720126639;
static const double Q68 = -4.259875566738748;
static const double Q69 = 2.844594049339106;
static const double Q610 = -0.330149361104223;
static const double Q77 = 18.109568285858440;
static const double Q78 = 0.887248877745123;
static const double Q79 = 0.916605054951807;
static const double Q710 = -4.129552793393690;
static const double Q88 = 9.649897411204636;
static const double Q89 = -5.669407850751107;
static const double Q810 = -5.657393756490726;
static const double Q99 = 13.271561686744809;
static const double Q910 = 6.822809254515333;
static const double Q1010 = 9.434372802493542;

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
    logic real normN(real a1, real a2, real a3, real a4, real a5, real a6, real a7, real a8, real a9, real a10) =
      sqr(a1) + sqr(a2) + sqr(a3) + sqr(a4) + sqr(a5) + sqr(a6) + sqr(a7) + sqr(a8) + sqr(a9) + sqr(a10);
*/

typedef struct { double x1; double x2; double x3; double x4; double x5; double x6; double x7; double x8; double x9; double x10; } vec10;

/*@
    logic real step1(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10) =
    e1 - ALPHA*(Q11*e1 + Q12*e2 + Q13*e3 + Q14*e4 + Q15*e5 + Q16*e6 + Q17*e7 + Q18*e8 + Q19*e9 + Q110*e10);
    logic real step2(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10) =
    e2 - ALPHA*(Q12*e1 + Q22*e2 + Q23*e3 + Q24*e4 + Q25*e5 + Q26*e6 + Q27*e7 + Q28*e8 + Q29*e9 + Q210*e10);
    logic real step3(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10) =
    e3 - ALPHA*(Q13*e1 + Q23*e2 + Q33*e3 + Q34*e4 + Q35*e5 + Q36*e6 + Q37*e7 + Q38*e8 + Q39*e9 + Q310*e10);
    logic real step4(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10) =
    e4 - ALPHA*(Q14*e1 + Q24*e2 + Q34*e3 + Q44*e4 + Q45*e5 + Q46*e6 + Q47*e7 + Q48*e8 + Q49*e9 + Q410*e10);
    logic real step5(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10) =
    e5 - ALPHA*(Q15*e1 + Q25*e2 + Q35*e3 + Q45*e4 + Q55*e5 + Q56*e6 + Q57*e7 + Q58*e8 + Q59*e9 + Q510*e10);
    logic real step6(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10) =
    e6 - ALPHA*(Q16*e1 + Q26*e2 + Q36*e3 + Q46*e4 + Q56*e5 + Q66*e6 + Q67*e7 + Q68*e8 + Q69*e9 + Q610*e10);
    logic real step7(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10) =
    e7 - ALPHA*(Q17*e1 + Q27*e2 + Q37*e3 + Q47*e4 + Q57*e5 + Q67*e6 + Q77*e7 + Q78*e8 + Q79*e9 + Q710*e10);
    logic real step8(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10) =
    e8 - ALPHA*(Q18*e1 + Q28*e2 + Q38*e3 + Q48*e4 + Q58*e5 + Q68*e6 + Q78*e7 + Q88*e8 + Q89*e9 + Q810*e10);
    logic real step9(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10) =
    e9 - ALPHA*(Q19*e1 + Q29*e2 + Q39*e3 + Q49*e4 + Q59*e5 + Q69*e6 + Q79*e7 + Q89*e8 + Q99*e9 + Q910*e10);
    logic real step10(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10) =
    e10 - ALPHA*(Q110*e1 + Q210*e2 + Q310*e3 + Q410*e4 + Q510*e5 + Q610*e6 + Q710*e7 + Q810*e8 + Q910*e9 + Q1010*e10);
*/

/*@ axiomatic CoupledGDContraction {
  axiom one_step_contraction:
    \forall real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10;
      normN(step1(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10), step2(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10), step3(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10), step4(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10), step5(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10), step6(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10), step7(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10), step8(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10), step9(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10), step10(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10))
      <= (RHO*RHO) * normN(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10);
}
*/

/*@
  requires 0 <= i;
  requires lambda >= 0.0;

  // Optimality conditions: Q*x_opt + P == 0
  requires Q11*x1_opt + Q12*x2_opt + Q13*x3_opt + Q14*x4_opt + Q15*x5_opt + Q16*x6_opt + Q17*x7_opt + Q18*x8_opt + Q19*x9_opt + Q110*x10_opt + P1 == 0.0;
  requires Q12*x1_opt + Q22*x2_opt + Q23*x3_opt + Q24*x4_opt + Q25*x5_opt + Q26*x6_opt + Q27*x7_opt + Q28*x8_opt + Q29*x9_opt + Q210*x10_opt + P2 == 0.0;
  requires Q13*x1_opt + Q23*x2_opt + Q33*x3_opt + Q34*x4_opt + Q35*x5_opt + Q36*x6_opt + Q37*x7_opt + Q38*x8_opt + Q39*x9_opt + Q310*x10_opt + P3 == 0.0;
  requires Q14*x1_opt + Q24*x2_opt + Q34*x3_opt + Q44*x4_opt + Q45*x5_opt + Q46*x6_opt + Q47*x7_opt + Q48*x8_opt + Q49*x9_opt + Q410*x10_opt + P4 == 0.0;
  requires Q15*x1_opt + Q25*x2_opt + Q35*x3_opt + Q45*x4_opt + Q55*x5_opt + Q56*x6_opt + Q57*x7_opt + Q58*x8_opt + Q59*x9_opt + Q510*x10_opt + P5 == 0.0;
  requires Q16*x1_opt + Q26*x2_opt + Q36*x3_opt + Q46*x4_opt + Q56*x5_opt + Q66*x6_opt + Q67*x7_opt + Q68*x8_opt + Q69*x9_opt + Q610*x10_opt + P6 == 0.0;
  requires Q17*x1_opt + Q27*x2_opt + Q37*x3_opt + Q47*x4_opt + Q57*x5_opt + Q67*x6_opt + Q77*x7_opt + Q78*x8_opt + Q79*x9_opt + Q710*x10_opt + P7 == 0.0;
  requires Q18*x1_opt + Q28*x2_opt + Q38*x3_opt + Q48*x4_opt + Q58*x5_opt + Q68*x6_opt + Q78*x7_opt + Q88*x8_opt + Q89*x9_opt + Q810*x10_opt + P8 == 0.0;
  requires Q19*x1_opt + Q29*x2_opt + Q39*x3_opt + Q49*x4_opt + Q59*x5_opt + Q69*x6_opt + Q79*x7_opt + Q89*x8_opt + Q99*x9_opt + Q910*x10_opt + P9 == 0.0;
  requires Q110*x1_opt + Q210*x2_opt + Q310*x3_opt + Q410*x4_opt + Q510*x5_opt + Q610*x6_opt + Q710*x7_opt + Q810*x8_opt + Q910*x9_opt + Q1010*x10_opt + P10 == 0.0;

  requires normN(x1_init - x1_opt, x2_init - x2_opt, x3_init - x3_opt, x4_init - x4_opt, x5_init - x5_opt, x6_init - x6_opt, x7_init - x7_opt, x8_init - x8_opt, x9_init - x9_opt, x10_init - x10_opt) <= lambda;

  assigns \nothing;

  ensures normN(\result.x1 - x1_opt, \result.x2 - x2_opt, \result.x3 - x3_opt, \result.x4 - x4_opt, \result.x5 - x5_opt, \result.x6 - x6_opt, \result.x7 - x7_opt, \result.x8 - x8_opt, \result.x9 - x9_opt, \result.x10 - x10_opt) <= \pow(RHO*RHO, i) * lambda;
*/

vec10 gradient_descent_10x10(double x1_init, double x2_init, double x3_init, double x4_init, double x5_init, double x6_init, double x7_init, double x8_init, double x9_init, double x10_init, double P1, double P2, double P3, double P4, double P5, double P6, double P7, double P8, double P9, double P10, double lambda, int i) {
  vec10 out;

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

  /*@
    loop invariant 0 <= j <= i;

    // Main invariant in x-space:
    loop invariant normN(x1 - x1_opt, x2 - x2_opt, x3 - x3_opt, x4 - x4_opt, x5 - x5_opt, x6 - x6_opt, x7 - x7_opt, x8 - x8_opt, x9 - x9_opt, x10 - x10_opt) <= \pow(RHO*RHO, j) * lambda;

    loop assigns j, x1, x2, x3, x4, x5, x6, x7, x8, x9, x10, x1_prev, x2_prev, x3_prev, x4_prev, x5_prev, x6_prev, x7_prev, x8_prev, x9_prev, x10_prev;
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

    x1 = x1_prev - ALPHA * (Q11*x1_prev + Q12*x2_prev + Q13*x3_prev + Q14*x4_prev + Q15*x5_prev + Q16*x6_prev + Q17*x7_prev + Q18*x8_prev + Q19*x9_prev + Q110*x10_prev + P1);
    x2 = x2_prev - ALPHA * (Q12*x1_prev + Q22*x2_prev + Q23*x3_prev + Q24*x4_prev + Q25*x5_prev + Q26*x6_prev + Q27*x7_prev + Q28*x8_prev + Q29*x9_prev + Q210*x10_prev + P2);
    x3 = x3_prev - ALPHA * (Q13*x1_prev + Q23*x2_prev + Q33*x3_prev + Q34*x4_prev + Q35*x5_prev + Q36*x6_prev + Q37*x7_prev + Q38*x8_prev + Q39*x9_prev + Q310*x10_prev + P3);
    x4 = x4_prev - ALPHA * (Q14*x1_prev + Q24*x2_prev + Q34*x3_prev + Q44*x4_prev + Q45*x5_prev + Q46*x6_prev + Q47*x7_prev + Q48*x8_prev + Q49*x9_prev + Q410*x10_prev + P4);
    x5 = x5_prev - ALPHA * (Q15*x1_prev + Q25*x2_prev + Q35*x3_prev + Q45*x4_prev + Q55*x5_prev + Q56*x6_prev + Q57*x7_prev + Q58*x8_prev + Q59*x9_prev + Q510*x10_prev + P5);
    x6 = x6_prev - ALPHA * (Q16*x1_prev + Q26*x2_prev + Q36*x3_prev + Q46*x4_prev + Q56*x5_prev + Q66*x6_prev + Q67*x7_prev + Q68*x8_prev + Q69*x9_prev + Q610*x10_prev + P6);
    x7 = x7_prev - ALPHA * (Q17*x1_prev + Q27*x2_prev + Q37*x3_prev + Q47*x4_prev + Q57*x5_prev + Q67*x6_prev + Q77*x7_prev + Q78*x8_prev + Q79*x9_prev + Q710*x10_prev + P7);
    x8 = x8_prev - ALPHA * (Q18*x1_prev + Q28*x2_prev + Q38*x3_prev + Q48*x4_prev + Q58*x5_prev + Q68*x6_prev + Q78*x7_prev + Q88*x8_prev + Q89*x9_prev + Q810*x10_prev + P8);
    x9 = x9_prev - ALPHA * (Q19*x1_prev + Q29*x2_prev + Q39*x3_prev + Q49*x4_prev + Q59*x5_prev + Q69*x6_prev + Q79*x7_prev + Q89*x8_prev + Q99*x9_prev + Q910*x10_prev + P9);
    x10 = x10_prev - ALPHA * (Q110*x1_prev + Q210*x2_prev + Q310*x3_prev + Q410*x4_prev + Q510*x5_prev + Q610*x6_prev + Q710*x7_prev + Q810*x8_prev + Q910*x9_prev + Q1010*x10_prev + P10);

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

    //@ assert en1 == step1(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10);
    //@ assert en2 == step2(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10);
    //@ assert en3 == step3(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10);
    //@ assert en4 == step4(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10);
    //@ assert en5 == step5(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10);
    //@ assert en6 == step6(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10);
    //@ assert en7 == step7(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10);
    //@ assert en8 == step8(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10);
    //@ assert en9 == step9(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10);
    //@ assert en10 == step10(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10);

    //@ assert normN(en1, en2, en3, en4, en5, en6, en7, en8, en9, en10) <= (RHO*RHO) * normN(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10);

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
  return out;
}
