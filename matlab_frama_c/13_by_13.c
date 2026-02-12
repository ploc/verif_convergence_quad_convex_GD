#include <math.h>

#define ALPHA 0.042222902394502  // from lessard_gd_params(m,L)
#define RHO   0.996851743487825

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
#define x13_opt 1.000000000000000

static const double Q11 = 10.572072576688761;
static const double Q12 = 0.797295986852490;
static const double Q13 = 1.730329983489476;
static const double Q14 = -1.005335727787501;
static const double Q15 = -0.347235957059364;
static const double Q16 = -1.514654833587497;
static const double Q17 = 5.841847512708862;
static const double Q18 = -0.905496012605817;
static const double Q19 = 4.059614565594862;
static const double Q110 = -2.309173736096696;
static const double Q111 = 2.783149935311879;
static const double Q112 = 0.768270625294267;
static const double Q113 = -0.750299382358675;
static const double Q22 = 9.968031643985023;
static const double Q23 = 0.934844568296399;
static const double Q24 = -1.800646240904996;
static const double Q25 = -0.955895349584892;
static const double Q26 = -1.687457532149934;
static const double Q27 = 0.685876030975036;
static const double Q28 = 1.062705485878253;
static const double Q29 = 0.889410032226594;
static const double Q210 = -0.748653721318156;
static const double Q211 = 4.476930885144972;
static const double Q212 = 1.238627158758624;
static const double Q213 = -2.265085122438373;
static const double Q33 = 20.913330978638044;
static const double Q34 = -0.550970195191546;
static const double Q35 = 0.084683307964035;
static const double Q36 = -11.081165138240410;
static const double Q37 = 6.759813161622724;
static const double Q38 = -3.577680087179985;
static const double Q39 = 3.892042563763704;
static const double Q310 = -7.884618377331448;
static const double Q311 = -1.426698702226751;
static const double Q312 = 0.594825083698561;
static const double Q313 = -0.911007132599237;
static const double Q44 = 17.202979382057006;
static const double Q45 = -2.529064352252384;
static const double Q46 = 4.178679741744594;
static const double Q47 = -2.424886033999824;
static const double Q48 = 5.902681681060827;
static const double Q49 = 1.110651381476682;
static const double Q410 = 4.378022070760975;
static const double Q411 = -1.004104014050031;
static const double Q412 = -4.675738933157092;
static const double Q413 = -0.756496585647429;
static const double Q55 = 11.948859734619756;
static const double Q56 = 0.060540196968121;
static const double Q57 = 1.184998662485935;
static const double Q58 = 5.484059452340793;
static const double Q59 = 1.444842764065144;
static const double Q510 = -0.963489281145184;
static const double Q511 = -0.945300857661219;
static const double Q512 = 0.548882240816658;
static const double Q513 = 1.549377274182259;
static const double Q66 = 10.938120130217944;
static const double Q67 = -5.912704173767021;
static const double Q68 = 6.082547058131635;
static const double Q69 = 0.048923032982372;
static const double Q610 = 6.300465718774544;
static const double Q611 = -3.971683408002622;
static const double Q612 = 0.566122190552221;
static const double Q613 = 0.805923939266046;
static const double Q77 = 13.396901006335058;
static const double Q78 = -3.475380252001226;
static const double Q79 = 6.164185845361226;
static const double Q710 = -8.332808314178045;
static const double Q711 = 0.688131939732753;
static const double Q712 = -5.259859723681092;
static const double Q713 = -1.680436408120241;
static const double Q88 = 13.732360996499386;
static const double Q89 = 3.406982871611741;
static const double Q810 = 7.691748866926714;
static const double Q811 = 0.559492897496397;
static const double Q812 = -1.478730015990488;
static const double Q813 = 0.800756336752454;
static const double Q99 = 12.563794686029606;
static const double Q910 = -6.657036839460335;
static const double Q911 = -0.256113370499567;
static const double Q912 = 1.694690087200850;
static const double Q913 = 2.524378453263983;
static const double Q1010 = 16.473549339052219;
static const double Q1011 = 1.895800263207585;
static const double Q1012 = -2.901589542075326;
static const double Q1013 = -2.419173104938530;
static const double Q1111 = 11.135979927997703;
static const double Q1112 = -0.988284968267103;
static const double Q1113 = 0.840609669165132;
static const double Q1212 = 12.217116348452018;
static const double Q1213 = 0.078479395351397;
static const double Q1313 = 7.412977639301176;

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
    logic real normN(real a1, real a2, real a3, real a4, real a5, real a6, real a7, real a8, real a9, real a10, real a11, real a12, real a13) =
      sqr(a1) + sqr(a2) + sqr(a3) + sqr(a4) + sqr(a5) + sqr(a6) + sqr(a7) + sqr(a8) + sqr(a9) + sqr(a10) + sqr(a11) + sqr(a12) + sqr(a13);
*/

typedef struct { double x1; double x2; double x3; double x4; double x5; double x6; double x7; double x8; double x9; double x10; double x11; double x12; double x13; } vec13;

/*@
    logic real step1(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13) =
    e1 - ALPHA*(Q11*e1 + Q12*e2 + Q13*e3 + Q14*e4 + Q15*e5 + Q16*e6 + Q17*e7 + Q18*e8 + Q19*e9 + Q110*e10 + Q111*e11 + Q112*e12 + Q113*e13);
    logic real step2(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13) =
    e2 - ALPHA*(Q12*e1 + Q22*e2 + Q23*e3 + Q24*e4 + Q25*e5 + Q26*e6 + Q27*e7 + Q28*e8 + Q29*e9 + Q210*e10 + Q211*e11 + Q212*e12 + Q213*e13);
    logic real step3(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13) =
    e3 - ALPHA*(Q13*e1 + Q23*e2 + Q33*e3 + Q34*e4 + Q35*e5 + Q36*e6 + Q37*e7 + Q38*e8 + Q39*e9 + Q310*e10 + Q311*e11 + Q312*e12 + Q313*e13);
    logic real step4(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13) =
    e4 - ALPHA*(Q14*e1 + Q24*e2 + Q34*e3 + Q44*e4 + Q45*e5 + Q46*e6 + Q47*e7 + Q48*e8 + Q49*e9 + Q410*e10 + Q411*e11 + Q412*e12 + Q413*e13);
    logic real step5(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13) =
    e5 - ALPHA*(Q15*e1 + Q25*e2 + Q35*e3 + Q45*e4 + Q55*e5 + Q56*e6 + Q57*e7 + Q58*e8 + Q59*e9 + Q510*e10 + Q511*e11 + Q512*e12 + Q513*e13);
    logic real step6(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13) =
    e6 - ALPHA*(Q16*e1 + Q26*e2 + Q36*e3 + Q46*e4 + Q56*e5 + Q66*e6 + Q67*e7 + Q68*e8 + Q69*e9 + Q610*e10 + Q611*e11 + Q612*e12 + Q613*e13);
    logic real step7(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13) =
    e7 - ALPHA*(Q17*e1 + Q27*e2 + Q37*e3 + Q47*e4 + Q57*e5 + Q67*e6 + Q77*e7 + Q78*e8 + Q79*e9 + Q710*e10 + Q711*e11 + Q712*e12 + Q713*e13);
    logic real step8(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13) =
    e8 - ALPHA*(Q18*e1 + Q28*e2 + Q38*e3 + Q48*e4 + Q58*e5 + Q68*e6 + Q78*e7 + Q88*e8 + Q89*e9 + Q810*e10 + Q811*e11 + Q812*e12 + Q813*e13);
    logic real step9(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13) =
    e9 - ALPHA*(Q19*e1 + Q29*e2 + Q39*e3 + Q49*e4 + Q59*e5 + Q69*e6 + Q79*e7 + Q89*e8 + Q99*e9 + Q910*e10 + Q911*e11 + Q912*e12 + Q913*e13);
    logic real step10(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13) =
    e10 - ALPHA*(Q110*e1 + Q210*e2 + Q310*e3 + Q410*e4 + Q510*e5 + Q610*e6 + Q710*e7 + Q810*e8 + Q910*e9 + Q1010*e10 + Q1011*e11 + Q1012*e12 + Q1013*e13);
    logic real step11(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13) =
    e11 - ALPHA*(Q111*e1 + Q211*e2 + Q311*e3 + Q411*e4 + Q511*e5 + Q611*e6 + Q711*e7 + Q811*e8 + Q911*e9 + Q1011*e10 + Q1111*e11 + Q1112*e12 + Q1113*e13);
    logic real step12(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13) =
    e12 - ALPHA*(Q112*e1 + Q212*e2 + Q312*e3 + Q412*e4 + Q512*e5 + Q612*e6 + Q712*e7 + Q812*e8 + Q912*e9 + Q1012*e10 + Q1112*e11 + Q1212*e12 + Q1213*e13);
    logic real step13(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13) =
    e13 - ALPHA*(Q113*e1 + Q213*e2 + Q313*e3 + Q413*e4 + Q513*e5 + Q613*e6 + Q713*e7 + Q813*e8 + Q913*e9 + Q1013*e10 + Q1113*e11 + Q1213*e12 + Q1313*e13);
*/

/*@ axiomatic CoupledGDContraction {
  axiom one_step_contraction:
    \forall real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13;
      normN(step1(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13), step2(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13), step3(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13), step4(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13), step5(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13), step6(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13), step7(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13), step8(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13), step9(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13), step10(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13), step11(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13), step12(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13), step13(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13))
      <= (RHO*RHO) * normN(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13);
}
*/

/*@
  requires 0 <= i;
  requires lambda >= 0.0;

  // Optimality conditions: Q*x_opt + P == 0
  requires Q11*x1_opt + Q12*x2_opt + Q13*x3_opt + Q14*x4_opt + Q15*x5_opt + Q16*x6_opt + Q17*x7_opt + Q18*x8_opt + Q19*x9_opt + Q110*x10_opt + Q111*x11_opt + Q112*x12_opt + Q113*x13_opt + P1 == 0.0;
  requires Q12*x1_opt + Q22*x2_opt + Q23*x3_opt + Q24*x4_opt + Q25*x5_opt + Q26*x6_opt + Q27*x7_opt + Q28*x8_opt + Q29*x9_opt + Q210*x10_opt + Q211*x11_opt + Q212*x12_opt + Q213*x13_opt + P2 == 0.0;
  requires Q13*x1_opt + Q23*x2_opt + Q33*x3_opt + Q34*x4_opt + Q35*x5_opt + Q36*x6_opt + Q37*x7_opt + Q38*x8_opt + Q39*x9_opt + Q310*x10_opt + Q311*x11_opt + Q312*x12_opt + Q313*x13_opt + P3 == 0.0;
  requires Q14*x1_opt + Q24*x2_opt + Q34*x3_opt + Q44*x4_opt + Q45*x5_opt + Q46*x6_opt + Q47*x7_opt + Q48*x8_opt + Q49*x9_opt + Q410*x10_opt + Q411*x11_opt + Q412*x12_opt + Q413*x13_opt + P4 == 0.0;
  requires Q15*x1_opt + Q25*x2_opt + Q35*x3_opt + Q45*x4_opt + Q55*x5_opt + Q56*x6_opt + Q57*x7_opt + Q58*x8_opt + Q59*x9_opt + Q510*x10_opt + Q511*x11_opt + Q512*x12_opt + Q513*x13_opt + P5 == 0.0;
  requires Q16*x1_opt + Q26*x2_opt + Q36*x3_opt + Q46*x4_opt + Q56*x5_opt + Q66*x6_opt + Q67*x7_opt + Q68*x8_opt + Q69*x9_opt + Q610*x10_opt + Q611*x11_opt + Q612*x12_opt + Q613*x13_opt + P6 == 0.0;
  requires Q17*x1_opt + Q27*x2_opt + Q37*x3_opt + Q47*x4_opt + Q57*x5_opt + Q67*x6_opt + Q77*x7_opt + Q78*x8_opt + Q79*x9_opt + Q710*x10_opt + Q711*x11_opt + Q712*x12_opt + Q713*x13_opt + P7 == 0.0;
  requires Q18*x1_opt + Q28*x2_opt + Q38*x3_opt + Q48*x4_opt + Q58*x5_opt + Q68*x6_opt + Q78*x7_opt + Q88*x8_opt + Q89*x9_opt + Q810*x10_opt + Q811*x11_opt + Q812*x12_opt + Q813*x13_opt + P8 == 0.0;
  requires Q19*x1_opt + Q29*x2_opt + Q39*x3_opt + Q49*x4_opt + Q59*x5_opt + Q69*x6_opt + Q79*x7_opt + Q89*x8_opt + Q99*x9_opt + Q910*x10_opt + Q911*x11_opt + Q912*x12_opt + Q913*x13_opt + P9 == 0.0;
  requires Q110*x1_opt + Q210*x2_opt + Q310*x3_opt + Q410*x4_opt + Q510*x5_opt + Q610*x6_opt + Q710*x7_opt + Q810*x8_opt + Q910*x9_opt + Q1010*x10_opt + Q1011*x11_opt + Q1012*x12_opt + Q1013*x13_opt + P10 == 0.0;
  requires Q111*x1_opt + Q211*x2_opt + Q311*x3_opt + Q411*x4_opt + Q511*x5_opt + Q611*x6_opt + Q711*x7_opt + Q811*x8_opt + Q911*x9_opt + Q1011*x10_opt + Q1111*x11_opt + Q1112*x12_opt + Q1113*x13_opt + P11 == 0.0;
  requires Q112*x1_opt + Q212*x2_opt + Q312*x3_opt + Q412*x4_opt + Q512*x5_opt + Q612*x6_opt + Q712*x7_opt + Q812*x8_opt + Q912*x9_opt + Q1012*x10_opt + Q1112*x11_opt + Q1212*x12_opt + Q1213*x13_opt + P12 == 0.0;
  requires Q113*x1_opt + Q213*x2_opt + Q313*x3_opt + Q413*x4_opt + Q513*x5_opt + Q613*x6_opt + Q713*x7_opt + Q813*x8_opt + Q913*x9_opt + Q1013*x10_opt + Q1113*x11_opt + Q1213*x12_opt + Q1313*x13_opt + P13 == 0.0;

  requires normN(x1_init - x1_opt, x2_init - x2_opt, x3_init - x3_opt, x4_init - x4_opt, x5_init - x5_opt, x6_init - x6_opt, x7_init - x7_opt, x8_init - x8_opt, x9_init - x9_opt, x10_init - x10_opt, x11_init - x11_opt, x12_init - x12_opt, x13_init - x13_opt) <= lambda;

  assigns \nothing;

  ensures normN(\result.x1 - x1_opt, \result.x2 - x2_opt, \result.x3 - x3_opt, \result.x4 - x4_opt, \result.x5 - x5_opt, \result.x6 - x6_opt, \result.x7 - x7_opt, \result.x8 - x8_opt, \result.x9 - x9_opt, \result.x10 - x10_opt, \result.x11 - x11_opt, \result.x12 - x12_opt, \result.x13 - x13_opt) <= \pow(RHO*RHO, i) * lambda;
*/

vec13 gradient_descent_13x13(double x1_init, double x2_init, double x3_init, double x4_init, double x5_init, double x6_init, double x7_init, double x8_init, double x9_init, double x10_init, double x11_init, double x12_init, double x13_init, double P1, double P2, double P3, double P4, double P5, double P6, double P7, double P8, double P9, double P10, double P11, double P12, double P13, double lambda, int i) {
  vec13 out;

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
  double x13 = x13_init;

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
  double x13_prev = x13_init;

  /*@
    loop invariant 0 <= j <= i;

    // Main invariant in x-space:
    loop invariant normN(x1 - x1_opt, x2 - x2_opt, x3 - x3_opt, x4 - x4_opt, x5 - x5_opt, x6 - x6_opt, x7 - x7_opt, x8 - x8_opt, x9 - x9_opt, x10 - x10_opt, x11 - x11_opt, x12 - x12_opt, x13 - x13_opt) <= \pow(RHO*RHO, j) * lambda;

    loop assigns j, x1, x2, x3, x4, x5, x6, x7, x8, x9, x10, x11, x12, x13, x1_prev, x2_prev, x3_prev, x4_prev, x5_prev, x6_prev, x7_prev, x8_prev, x9_prev, x10_prev, x11_prev, x12_prev, x13_prev;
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
    x13_prev = x13;

    x1 = x1_prev - ALPHA * (Q11*x1_prev + Q12*x2_prev + Q13*x3_prev + Q14*x4_prev + Q15*x5_prev + Q16*x6_prev + Q17*x7_prev + Q18*x8_prev + Q19*x9_prev + Q110*x10_prev + Q111*x11_prev + Q112*x12_prev + Q113*x13_prev + P1);
    x2 = x2_prev - ALPHA * (Q12*x1_prev + Q22*x2_prev + Q23*x3_prev + Q24*x4_prev + Q25*x5_prev + Q26*x6_prev + Q27*x7_prev + Q28*x8_prev + Q29*x9_prev + Q210*x10_prev + Q211*x11_prev + Q212*x12_prev + Q213*x13_prev + P2);
    x3 = x3_prev - ALPHA * (Q13*x1_prev + Q23*x2_prev + Q33*x3_prev + Q34*x4_prev + Q35*x5_prev + Q36*x6_prev + Q37*x7_prev + Q38*x8_prev + Q39*x9_prev + Q310*x10_prev + Q311*x11_prev + Q312*x12_prev + Q313*x13_prev + P3);
    x4 = x4_prev - ALPHA * (Q14*x1_prev + Q24*x2_prev + Q34*x3_prev + Q44*x4_prev + Q45*x5_prev + Q46*x6_prev + Q47*x7_prev + Q48*x8_prev + Q49*x9_prev + Q410*x10_prev + Q411*x11_prev + Q412*x12_prev + Q413*x13_prev + P4);
    x5 = x5_prev - ALPHA * (Q15*x1_prev + Q25*x2_prev + Q35*x3_prev + Q45*x4_prev + Q55*x5_prev + Q56*x6_prev + Q57*x7_prev + Q58*x8_prev + Q59*x9_prev + Q510*x10_prev + Q511*x11_prev + Q512*x12_prev + Q513*x13_prev + P5);
    x6 = x6_prev - ALPHA * (Q16*x1_prev + Q26*x2_prev + Q36*x3_prev + Q46*x4_prev + Q56*x5_prev + Q66*x6_prev + Q67*x7_prev + Q68*x8_prev + Q69*x9_prev + Q610*x10_prev + Q611*x11_prev + Q612*x12_prev + Q613*x13_prev + P6);
    x7 = x7_prev - ALPHA * (Q17*x1_prev + Q27*x2_prev + Q37*x3_prev + Q47*x4_prev + Q57*x5_prev + Q67*x6_prev + Q77*x7_prev + Q78*x8_prev + Q79*x9_prev + Q710*x10_prev + Q711*x11_prev + Q712*x12_prev + Q713*x13_prev + P7);
    x8 = x8_prev - ALPHA * (Q18*x1_prev + Q28*x2_prev + Q38*x3_prev + Q48*x4_prev + Q58*x5_prev + Q68*x6_prev + Q78*x7_prev + Q88*x8_prev + Q89*x9_prev + Q810*x10_prev + Q811*x11_prev + Q812*x12_prev + Q813*x13_prev + P8);
    x9 = x9_prev - ALPHA * (Q19*x1_prev + Q29*x2_prev + Q39*x3_prev + Q49*x4_prev + Q59*x5_prev + Q69*x6_prev + Q79*x7_prev + Q89*x8_prev + Q99*x9_prev + Q910*x10_prev + Q911*x11_prev + Q912*x12_prev + Q913*x13_prev + P9);
    x10 = x10_prev - ALPHA * (Q110*x1_prev + Q210*x2_prev + Q310*x3_prev + Q410*x4_prev + Q510*x5_prev + Q610*x6_prev + Q710*x7_prev + Q810*x8_prev + Q910*x9_prev + Q1010*x10_prev + Q1011*x11_prev + Q1012*x12_prev + Q1013*x13_prev + P10);
    x11 = x11_prev - ALPHA * (Q111*x1_prev + Q211*x2_prev + Q311*x3_prev + Q411*x4_prev + Q511*x5_prev + Q611*x6_prev + Q711*x7_prev + Q811*x8_prev + Q911*x9_prev + Q1011*x10_prev + Q1111*x11_prev + Q1112*x12_prev + Q1113*x13_prev + P11);
    x12 = x12_prev - ALPHA * (Q112*x1_prev + Q212*x2_prev + Q312*x3_prev + Q412*x4_prev + Q512*x5_prev + Q612*x6_prev + Q712*x7_prev + Q812*x8_prev + Q912*x9_prev + Q1012*x10_prev + Q1112*x11_prev + Q1212*x12_prev + Q1213*x13_prev + P12);
    x13 = x13_prev - ALPHA * (Q113*x1_prev + Q213*x2_prev + Q313*x3_prev + Q413*x4_prev + Q513*x5_prev + Q613*x6_prev + Q713*x7_prev + Q813*x8_prev + Q913*x9_prev + Q1013*x10_prev + Q1113*x11_prev + Q1213*x12_prev + Q1313*x13_prev + P13);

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
    //@ ghost double e13  = x13_prev - x13_opt;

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
    //@ ghost double en13 = x13 - x13_opt;

    //@ assert en1 == step1(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13);
    //@ assert en2 == step2(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13);
    //@ assert en3 == step3(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13);
    //@ assert en4 == step4(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13);
    //@ assert en5 == step5(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13);
    //@ assert en6 == step6(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13);
    //@ assert en7 == step7(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13);
    //@ assert en8 == step8(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13);
    //@ assert en9 == step9(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13);
    //@ assert en10 == step10(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13);
    //@ assert en11 == step11(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13);
    //@ assert en12 == step12(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13);
    //@ assert en13 == step13(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13);

    //@ assert normN(en1, en2, en3, en4, en5, en6, en7, en8, en9, en10, en11, en12, en13) <= (RHO*RHO) * normN(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13);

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
  out.x13 = x13;
  return out;
}
