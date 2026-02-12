#include <math.h>

#define ALPHA 0.037666702212155  // from lessard_gd_params(m,L)
#define RHO   0.999739431541858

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
#define x14_opt 1.000000000000000
#define x15_opt 1.000000000000000

static const double Q11 = 17.785440248036558;
static const double Q12 = -9.054662773073465;
static const double Q13 = 6.438019788012655;
static const double Q14 = -5.253467206613256;
static const double Q15 = -6.120597914860703;
static const double Q16 = -4.133991109676080;
static const double Q17 = 11.041944645349902;
static const double Q18 = -1.943290973620035;
static const double Q19 = -0.893029301841520;
static const double Q110 = -1.617731401893416;
static const double Q111 = 4.864676944828031;
static const double Q112 = 0.780458440515953;
static const double Q113 = -0.954362541187742;
static const double Q114 = -3.963546977545739;
static const double Q115 = 0.170919762539691;
static const double Q22 = 26.701645640138498;
static const double Q23 = -0.217205953057506;
static const double Q24 = 3.793729451752782;
static const double Q25 = 3.441664231838469;
static const double Q26 = -1.682145540557183;
static const double Q27 = -4.127492124321659;
static const double Q28 = 1.551393221077045;
static const double Q29 = 5.101761996923001;
static const double Q210 = 3.968855530721288;
static const double Q211 = -9.187047614629355;
static const double Q212 = 5.037527644444257;
static const double Q213 = -3.279102090529557;
static const double Q214 = 8.232627040169799;
static const double Q215 = 1.043960824851905;
static const double Q33 = 16.717607168986284;
static const double Q34 = -7.929239516027565;
static const double Q35 = 1.674604584399994;
static const double Q36 = -5.172857211407616;
static const double Q37 = 7.238958633540704;
static const double Q38 = -1.638664238118957;
static const double Q39 = -7.104586601322103;
static const double Q310 = 0.022248356028502;
static const double Q311 = 4.380609350992446;
static const double Q312 = 6.853397891790933;
static const double Q313 = -0.124645820241625;
static const double Q314 = 0.437094335877957;
static const double Q315 = -1.474074126932196;
static const double Q44 = 14.372525288014691;
static const double Q45 = -3.635815365496713;
static const double Q46 = -0.167714386735877;
static const double Q47 = -5.822742258846506;
static const double Q48 = -0.520461321761902;
static const double Q49 = 1.058507540371628;
static const double Q410 = 1.821684915123764;
static const double Q411 = -3.418166230328690;
static const double Q412 = -1.176715748711042;
static const double Q413 = 0.596150276719388;
static const double Q414 = 5.506619872142791;
static const double Q415 = -1.880033717573675;
static const double Q55 = 9.074430871078576;
static const double Q56 = 5.004557326135024;
static const double Q57 = -3.916116587514390;
static const double Q58 = 1.763672405526610;
static const double Q59 = 1.728225762355432;
static const double Q510 = -0.664291284607777;
static const double Q511 = 3.091638585683057;
static const double Q512 = 2.819301934062651;
static const double Q513 = 1.222787190276085;
static const double Q514 = -1.804683363792061;
static const double Q515 = -1.333317299581285;
static const double Q66 = 18.202495652667466;
static const double Q67 = -4.774180119012898;
static const double Q68 = 3.156835692572597;
static const double Q69 = 3.006482679748840;
static const double Q610 = -3.103321533226046;
static const double Q611 = 5.472900922823997;
static const double Q612 = -7.188230698528992;
static const double Q613 = -2.626423986548488;
static const double Q614 = -5.219306334805258;
static const double Q615 = -8.625687718865485;
static const double Q77 = 14.276948185303526;
static const double Q78 = -2.360174520723295;
static const double Q79 = -3.830637066901868;
static const double Q710 = -3.188132413184873;
static const double Q711 = -0.141392343522809;
static const double Q712 = -3.255189050044125;
static const double Q713 = 1.472701926599084;
static const double Q714 = -4.527995052866816;
static const double Q715 = 5.643087297396027;
static const double Q88 = 5.803322833392042;
static const double Q89 = 2.433050807933726;
static const double Q810 = 0.058921028825484;
static const double Q811 = 0.492248266136828;
static const double Q812 = -0.428107621604030;
static const double Q813 = 0.692758264128023;
static const double Q814 = -2.250052252110320;
static const double Q815 = -5.818358543125458;
static const double Q99 = 17.742434358970300;
static const double Q910 = -3.266067800715667;
static const double Q911 = -0.059108949785822;
static const double Q912 = -3.756596684479121;
static const double Q913 = 1.407807001567040;
static const double Q914 = -3.185545495571938;
static const double Q915 = -0.326254245255711;
static const double Q1010 = 7.439154039009844;
static const double Q1011 = -1.705562290677584;
static const double Q1012 = 5.038338674114586;
static const double Q1013 = -3.591155641952305;
static const double Q1014 = 4.983517881647190;
static const double Q1015 = 0.389108906370722;
static const double Q1111 = 13.597002173408631;
static const double Q1112 = 2.737839988929820;
static const double Q1113 = 4.774828320865292;
static const double Q1114 = -7.011124726733871;
static const double Q1115 = -7.977477981910798;
static const double Q1212 = 15.618636349579743;
static const double Q1213 = -2.289107410603862;
static const double Q1214 = 4.956802163364685;
static const double Q1215 = -0.828301933335734;
static const double Q1313 = 16.802091068757182;
static const double Q1314 = -5.341655861182689;
static const double Q1315 = 0.132599956803237;
static const double Q1414 = 11.385100497055161;
static const double Q1415 = 2.406452214730392;
static const double Q1515 = 17.625226821094852;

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
    logic real normN(real a1, real a2, real a3, real a4, real a5, real a6, real a7, real a8, real a9, real a10, real a11, real a12, real a13, real a14, real a15) =
      sqr(a1) + sqr(a2) + sqr(a3) + sqr(a4) + sqr(a5) + sqr(a6) + sqr(a7) + sqr(a8) + sqr(a9) + sqr(a10) + sqr(a11) + sqr(a12) + sqr(a13) + sqr(a14) + sqr(a15);
*/

typedef struct { double x1; double x2; double x3; double x4; double x5; double x6; double x7; double x8; double x9; double x10; double x11; double x12; double x13; double x14; double x15; } vec15;

/*@
    logic real step1(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15) =
    e1 - ALPHA*(Q11*e1 + Q12*e2 + Q13*e3 + Q14*e4 + Q15*e5 + Q16*e6 + Q17*e7 + Q18*e8 + Q19*e9 + Q110*e10 + Q111*e11 + Q112*e12 + Q113*e13 + Q114*e14 + Q115*e15);
    logic real step2(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15) =
    e2 - ALPHA*(Q12*e1 + Q22*e2 + Q23*e3 + Q24*e4 + Q25*e5 + Q26*e6 + Q27*e7 + Q28*e8 + Q29*e9 + Q210*e10 + Q211*e11 + Q212*e12 + Q213*e13 + Q214*e14 + Q215*e15);
    logic real step3(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15) =
    e3 - ALPHA*(Q13*e1 + Q23*e2 + Q33*e3 + Q34*e4 + Q35*e5 + Q36*e6 + Q37*e7 + Q38*e8 + Q39*e9 + Q310*e10 + Q311*e11 + Q312*e12 + Q313*e13 + Q314*e14 + Q315*e15);
    logic real step4(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15) =
    e4 - ALPHA*(Q14*e1 + Q24*e2 + Q34*e3 + Q44*e4 + Q45*e5 + Q46*e6 + Q47*e7 + Q48*e8 + Q49*e9 + Q410*e10 + Q411*e11 + Q412*e12 + Q413*e13 + Q414*e14 + Q415*e15);
    logic real step5(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15) =
    e5 - ALPHA*(Q15*e1 + Q25*e2 + Q35*e3 + Q45*e4 + Q55*e5 + Q56*e6 + Q57*e7 + Q58*e8 + Q59*e9 + Q510*e10 + Q511*e11 + Q512*e12 + Q513*e13 + Q514*e14 + Q515*e15);
    logic real step6(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15) =
    e6 - ALPHA*(Q16*e1 + Q26*e2 + Q36*e3 + Q46*e4 + Q56*e5 + Q66*e6 + Q67*e7 + Q68*e8 + Q69*e9 + Q610*e10 + Q611*e11 + Q612*e12 + Q613*e13 + Q614*e14 + Q615*e15);
    logic real step7(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15) =
    e7 - ALPHA*(Q17*e1 + Q27*e2 + Q37*e3 + Q47*e4 + Q57*e5 + Q67*e6 + Q77*e7 + Q78*e8 + Q79*e9 + Q710*e10 + Q711*e11 + Q712*e12 + Q713*e13 + Q714*e14 + Q715*e15);
    logic real step8(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15) =
    e8 - ALPHA*(Q18*e1 + Q28*e2 + Q38*e3 + Q48*e4 + Q58*e5 + Q68*e6 + Q78*e7 + Q88*e8 + Q89*e9 + Q810*e10 + Q811*e11 + Q812*e12 + Q813*e13 + Q814*e14 + Q815*e15);
    logic real step9(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15) =
    e9 - ALPHA*(Q19*e1 + Q29*e2 + Q39*e3 + Q49*e4 + Q59*e5 + Q69*e6 + Q79*e7 + Q89*e8 + Q99*e9 + Q910*e10 + Q911*e11 + Q912*e12 + Q913*e13 + Q914*e14 + Q915*e15);
    logic real step10(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15) =
    e10 - ALPHA*(Q110*e1 + Q210*e2 + Q310*e3 + Q410*e4 + Q510*e5 + Q610*e6 + Q710*e7 + Q810*e8 + Q910*e9 + Q1010*e10 + Q1011*e11 + Q1012*e12 + Q1013*e13 + Q1014*e14 + Q1015*e15);
    logic real step11(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15) =
    e11 - ALPHA*(Q111*e1 + Q211*e2 + Q311*e3 + Q411*e4 + Q511*e5 + Q611*e6 + Q711*e7 + Q811*e8 + Q911*e9 + Q1011*e10 + Q1111*e11 + Q1112*e12 + Q1113*e13 + Q1114*e14 + Q1115*e15);
    logic real step12(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15) =
    e12 - ALPHA*(Q112*e1 + Q212*e2 + Q312*e3 + Q412*e4 + Q512*e5 + Q612*e6 + Q712*e7 + Q812*e8 + Q912*e9 + Q1012*e10 + Q1112*e11 + Q1212*e12 + Q1213*e13 + Q1214*e14 + Q1215*e15);
    logic real step13(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15) =
    e13 - ALPHA*(Q113*e1 + Q213*e2 + Q313*e3 + Q413*e4 + Q513*e5 + Q613*e6 + Q713*e7 + Q813*e8 + Q913*e9 + Q1013*e10 + Q1113*e11 + Q1213*e12 + Q1313*e13 + Q1314*e14 + Q1315*e15);
    logic real step14(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15) =
    e14 - ALPHA*(Q114*e1 + Q214*e2 + Q314*e3 + Q414*e4 + Q514*e5 + Q614*e6 + Q714*e7 + Q814*e8 + Q914*e9 + Q1014*e10 + Q1114*e11 + Q1214*e12 + Q1314*e13 + Q1414*e14 + Q1415*e15);
    logic real step15(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15) =
    e15 - ALPHA*(Q115*e1 + Q215*e2 + Q315*e3 + Q415*e4 + Q515*e5 + Q615*e6 + Q715*e7 + Q815*e8 + Q915*e9 + Q1015*e10 + Q1115*e11 + Q1215*e12 + Q1315*e13 + Q1415*e14 + Q1515*e15);
*/

/*@ axiomatic CoupledGDContraction {
  axiom one_step_contraction:
    \forall real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15;
      normN(step1(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15), step2(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15), step3(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15), step4(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15), step5(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15), step6(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15), step7(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15), step8(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15), step9(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15), step10(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15), step11(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15), step12(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15), step13(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15), step14(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15), step15(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15))
      <= (RHO*RHO) * normN(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15);
}
*/

/*@
  requires 0 <= i;
  requires lambda >= 0.0;

  // Optimality conditions: Q*x_opt + P == 0
  requires Q11*x1_opt + Q12*x2_opt + Q13*x3_opt + Q14*x4_opt + Q15*x5_opt + Q16*x6_opt + Q17*x7_opt + Q18*x8_opt + Q19*x9_opt + Q110*x10_opt + Q111*x11_opt + Q112*x12_opt + Q113*x13_opt + Q114*x14_opt + Q115*x15_opt + P1 == 0.0;
  requires Q12*x1_opt + Q22*x2_opt + Q23*x3_opt + Q24*x4_opt + Q25*x5_opt + Q26*x6_opt + Q27*x7_opt + Q28*x8_opt + Q29*x9_opt + Q210*x10_opt + Q211*x11_opt + Q212*x12_opt + Q213*x13_opt + Q214*x14_opt + Q215*x15_opt + P2 == 0.0;
  requires Q13*x1_opt + Q23*x2_opt + Q33*x3_opt + Q34*x4_opt + Q35*x5_opt + Q36*x6_opt + Q37*x7_opt + Q38*x8_opt + Q39*x9_opt + Q310*x10_opt + Q311*x11_opt + Q312*x12_opt + Q313*x13_opt + Q314*x14_opt + Q315*x15_opt + P3 == 0.0;
  requires Q14*x1_opt + Q24*x2_opt + Q34*x3_opt + Q44*x4_opt + Q45*x5_opt + Q46*x6_opt + Q47*x7_opt + Q48*x8_opt + Q49*x9_opt + Q410*x10_opt + Q411*x11_opt + Q412*x12_opt + Q413*x13_opt + Q414*x14_opt + Q415*x15_opt + P4 == 0.0;
  requires Q15*x1_opt + Q25*x2_opt + Q35*x3_opt + Q45*x4_opt + Q55*x5_opt + Q56*x6_opt + Q57*x7_opt + Q58*x8_opt + Q59*x9_opt + Q510*x10_opt + Q511*x11_opt + Q512*x12_opt + Q513*x13_opt + Q514*x14_opt + Q515*x15_opt + P5 == 0.0;
  requires Q16*x1_opt + Q26*x2_opt + Q36*x3_opt + Q46*x4_opt + Q56*x5_opt + Q66*x6_opt + Q67*x7_opt + Q68*x8_opt + Q69*x9_opt + Q610*x10_opt + Q611*x11_opt + Q612*x12_opt + Q613*x13_opt + Q614*x14_opt + Q615*x15_opt + P6 == 0.0;
  requires Q17*x1_opt + Q27*x2_opt + Q37*x3_opt + Q47*x4_opt + Q57*x5_opt + Q67*x6_opt + Q77*x7_opt + Q78*x8_opt + Q79*x9_opt + Q710*x10_opt + Q711*x11_opt + Q712*x12_opt + Q713*x13_opt + Q714*x14_opt + Q715*x15_opt + P7 == 0.0;
  requires Q18*x1_opt + Q28*x2_opt + Q38*x3_opt + Q48*x4_opt + Q58*x5_opt + Q68*x6_opt + Q78*x7_opt + Q88*x8_opt + Q89*x9_opt + Q810*x10_opt + Q811*x11_opt + Q812*x12_opt + Q813*x13_opt + Q814*x14_opt + Q815*x15_opt + P8 == 0.0;
  requires Q19*x1_opt + Q29*x2_opt + Q39*x3_opt + Q49*x4_opt + Q59*x5_opt + Q69*x6_opt + Q79*x7_opt + Q89*x8_opt + Q99*x9_opt + Q910*x10_opt + Q911*x11_opt + Q912*x12_opt + Q913*x13_opt + Q914*x14_opt + Q915*x15_opt + P9 == 0.0;
  requires Q110*x1_opt + Q210*x2_opt + Q310*x3_opt + Q410*x4_opt + Q510*x5_opt + Q610*x6_opt + Q710*x7_opt + Q810*x8_opt + Q910*x9_opt + Q1010*x10_opt + Q1011*x11_opt + Q1012*x12_opt + Q1013*x13_opt + Q1014*x14_opt + Q1015*x15_opt + P10 == 0.0;
  requires Q111*x1_opt + Q211*x2_opt + Q311*x3_opt + Q411*x4_opt + Q511*x5_opt + Q611*x6_opt + Q711*x7_opt + Q811*x8_opt + Q911*x9_opt + Q1011*x10_opt + Q1111*x11_opt + Q1112*x12_opt + Q1113*x13_opt + Q1114*x14_opt + Q1115*x15_opt + P11 == 0.0;
  requires Q112*x1_opt + Q212*x2_opt + Q312*x3_opt + Q412*x4_opt + Q512*x5_opt + Q612*x6_opt + Q712*x7_opt + Q812*x8_opt + Q912*x9_opt + Q1012*x10_opt + Q1112*x11_opt + Q1212*x12_opt + Q1213*x13_opt + Q1214*x14_opt + Q1215*x15_opt + P12 == 0.0;
  requires Q113*x1_opt + Q213*x2_opt + Q313*x3_opt + Q413*x4_opt + Q513*x5_opt + Q613*x6_opt + Q713*x7_opt + Q813*x8_opt + Q913*x9_opt + Q1013*x10_opt + Q1113*x11_opt + Q1213*x12_opt + Q1313*x13_opt + Q1314*x14_opt + Q1315*x15_opt + P13 == 0.0;
  requires Q114*x1_opt + Q214*x2_opt + Q314*x3_opt + Q414*x4_opt + Q514*x5_opt + Q614*x6_opt + Q714*x7_opt + Q814*x8_opt + Q914*x9_opt + Q1014*x10_opt + Q1114*x11_opt + Q1214*x12_opt + Q1314*x13_opt + Q1414*x14_opt + Q1415*x15_opt + P14 == 0.0;
  requires Q115*x1_opt + Q215*x2_opt + Q315*x3_opt + Q415*x4_opt + Q515*x5_opt + Q615*x6_opt + Q715*x7_opt + Q815*x8_opt + Q915*x9_opt + Q1015*x10_opt + Q1115*x11_opt + Q1215*x12_opt + Q1315*x13_opt + Q1415*x14_opt + Q1515*x15_opt + P15 == 0.0;

  requires normN(x1_init - x1_opt, x2_init - x2_opt, x3_init - x3_opt, x4_init - x4_opt, x5_init - x5_opt, x6_init - x6_opt, x7_init - x7_opt, x8_init - x8_opt, x9_init - x9_opt, x10_init - x10_opt, x11_init - x11_opt, x12_init - x12_opt, x13_init - x13_opt, x14_init - x14_opt, x15_init - x15_opt) <= lambda;

  assigns \nothing;

  ensures normN(\result.x1 - x1_opt, \result.x2 - x2_opt, \result.x3 - x3_opt, \result.x4 - x4_opt, \result.x5 - x5_opt, \result.x6 - x6_opt, \result.x7 - x7_opt, \result.x8 - x8_opt, \result.x9 - x9_opt, \result.x10 - x10_opt, \result.x11 - x11_opt, \result.x12 - x12_opt, \result.x13 - x13_opt, \result.x14 - x14_opt, \result.x15 - x15_opt) <= \pow(RHO*RHO, i) * lambda;
*/

vec15 gradient_descent_15x15(double x1_init, double x2_init, double x3_init, double x4_init, double x5_init, double x6_init, double x7_init, double x8_init, double x9_init, double x10_init, double x11_init, double x12_init, double x13_init, double x14_init, double x15_init, double P1, double P2, double P3, double P4, double P5, double P6, double P7, double P8, double P9, double P10, double P11, double P12, double P13, double P14, double P15, double lambda, int i) {
  vec15 out;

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
  double x14 = x14_init;
  double x15 = x15_init;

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
  double x14_prev = x14_init;
  double x15_prev = x15_init;

  /*@
    loop invariant 0 <= j <= i;

    // Main invariant in x-space:
    loop invariant normN(x1 - x1_opt, x2 - x2_opt, x3 - x3_opt, x4 - x4_opt, x5 - x5_opt, x6 - x6_opt, x7 - x7_opt, x8 - x8_opt, x9 - x9_opt, x10 - x10_opt, x11 - x11_opt, x12 - x12_opt, x13 - x13_opt, x14 - x14_opt, x15 - x15_opt) <= \pow(RHO*RHO, j) * lambda;

    loop assigns j, x1, x2, x3, x4, x5, x6, x7, x8, x9, x10, x11, x12, x13, x14, x15, x1_prev, x2_prev, x3_prev, x4_prev, x5_prev, x6_prev, x7_prev, x8_prev, x9_prev, x10_prev, x11_prev, x12_prev, x13_prev, x14_prev, x15_prev;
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
    x14_prev = x14;
    x15_prev = x15;

    x1 = x1_prev - ALPHA * (Q11*x1_prev + Q12*x2_prev + Q13*x3_prev + Q14*x4_prev + Q15*x5_prev + Q16*x6_prev + Q17*x7_prev + Q18*x8_prev + Q19*x9_prev + Q110*x10_prev + Q111*x11_prev + Q112*x12_prev + Q113*x13_prev + Q114*x14_prev + Q115*x15_prev + P1);
    x2 = x2_prev - ALPHA * (Q12*x1_prev + Q22*x2_prev + Q23*x3_prev + Q24*x4_prev + Q25*x5_prev + Q26*x6_prev + Q27*x7_prev + Q28*x8_prev + Q29*x9_prev + Q210*x10_prev + Q211*x11_prev + Q212*x12_prev + Q213*x13_prev + Q214*x14_prev + Q215*x15_prev + P2);
    x3 = x3_prev - ALPHA * (Q13*x1_prev + Q23*x2_prev + Q33*x3_prev + Q34*x4_prev + Q35*x5_prev + Q36*x6_prev + Q37*x7_prev + Q38*x8_prev + Q39*x9_prev + Q310*x10_prev + Q311*x11_prev + Q312*x12_prev + Q313*x13_prev + Q314*x14_prev + Q315*x15_prev + P3);
    x4 = x4_prev - ALPHA * (Q14*x1_prev + Q24*x2_prev + Q34*x3_prev + Q44*x4_prev + Q45*x5_prev + Q46*x6_prev + Q47*x7_prev + Q48*x8_prev + Q49*x9_prev + Q410*x10_prev + Q411*x11_prev + Q412*x12_prev + Q413*x13_prev + Q414*x14_prev + Q415*x15_prev + P4);
    x5 = x5_prev - ALPHA * (Q15*x1_prev + Q25*x2_prev + Q35*x3_prev + Q45*x4_prev + Q55*x5_prev + Q56*x6_prev + Q57*x7_prev + Q58*x8_prev + Q59*x9_prev + Q510*x10_prev + Q511*x11_prev + Q512*x12_prev + Q513*x13_prev + Q514*x14_prev + Q515*x15_prev + P5);
    x6 = x6_prev - ALPHA * (Q16*x1_prev + Q26*x2_prev + Q36*x3_prev + Q46*x4_prev + Q56*x5_prev + Q66*x6_prev + Q67*x7_prev + Q68*x8_prev + Q69*x9_prev + Q610*x10_prev + Q611*x11_prev + Q612*x12_prev + Q613*x13_prev + Q614*x14_prev + Q615*x15_prev + P6);
    x7 = x7_prev - ALPHA * (Q17*x1_prev + Q27*x2_prev + Q37*x3_prev + Q47*x4_prev + Q57*x5_prev + Q67*x6_prev + Q77*x7_prev + Q78*x8_prev + Q79*x9_prev + Q710*x10_prev + Q711*x11_prev + Q712*x12_prev + Q713*x13_prev + Q714*x14_prev + Q715*x15_prev + P7);
    x8 = x8_prev - ALPHA * (Q18*x1_prev + Q28*x2_prev + Q38*x3_prev + Q48*x4_prev + Q58*x5_prev + Q68*x6_prev + Q78*x7_prev + Q88*x8_prev + Q89*x9_prev + Q810*x10_prev + Q811*x11_prev + Q812*x12_prev + Q813*x13_prev + Q814*x14_prev + Q815*x15_prev + P8);
    x9 = x9_prev - ALPHA * (Q19*x1_prev + Q29*x2_prev + Q39*x3_prev + Q49*x4_prev + Q59*x5_prev + Q69*x6_prev + Q79*x7_prev + Q89*x8_prev + Q99*x9_prev + Q910*x10_prev + Q911*x11_prev + Q912*x12_prev + Q913*x13_prev + Q914*x14_prev + Q915*x15_prev + P9);
    x10 = x10_prev - ALPHA * (Q110*x1_prev + Q210*x2_prev + Q310*x3_prev + Q410*x4_prev + Q510*x5_prev + Q610*x6_prev + Q710*x7_prev + Q810*x8_prev + Q910*x9_prev + Q1010*x10_prev + Q1011*x11_prev + Q1012*x12_prev + Q1013*x13_prev + Q1014*x14_prev + Q1015*x15_prev + P10);
    x11 = x11_prev - ALPHA * (Q111*x1_prev + Q211*x2_prev + Q311*x3_prev + Q411*x4_prev + Q511*x5_prev + Q611*x6_prev + Q711*x7_prev + Q811*x8_prev + Q911*x9_prev + Q1011*x10_prev + Q1111*x11_prev + Q1112*x12_prev + Q1113*x13_prev + Q1114*x14_prev + Q1115*x15_prev + P11);
    x12 = x12_prev - ALPHA * (Q112*x1_prev + Q212*x2_prev + Q312*x3_prev + Q412*x4_prev + Q512*x5_prev + Q612*x6_prev + Q712*x7_prev + Q812*x8_prev + Q912*x9_prev + Q1012*x10_prev + Q1112*x11_prev + Q1212*x12_prev + Q1213*x13_prev + Q1214*x14_prev + Q1215*x15_prev + P12);
    x13 = x13_prev - ALPHA * (Q113*x1_prev + Q213*x2_prev + Q313*x3_prev + Q413*x4_prev + Q513*x5_prev + Q613*x6_prev + Q713*x7_prev + Q813*x8_prev + Q913*x9_prev + Q1013*x10_prev + Q1113*x11_prev + Q1213*x12_prev + Q1313*x13_prev + Q1314*x14_prev + Q1315*x15_prev + P13);
    x14 = x14_prev - ALPHA * (Q114*x1_prev + Q214*x2_prev + Q314*x3_prev + Q414*x4_prev + Q514*x5_prev + Q614*x6_prev + Q714*x7_prev + Q814*x8_prev + Q914*x9_prev + Q1014*x10_prev + Q1114*x11_prev + Q1214*x12_prev + Q1314*x13_prev + Q1414*x14_prev + Q1415*x15_prev + P14);
    x15 = x15_prev - ALPHA * (Q115*x1_prev + Q215*x2_prev + Q315*x3_prev + Q415*x4_prev + Q515*x5_prev + Q615*x6_prev + Q715*x7_prev + Q815*x8_prev + Q915*x9_prev + Q1015*x10_prev + Q1115*x11_prev + Q1215*x12_prev + Q1315*x13_prev + Q1415*x14_prev + Q1515*x15_prev + P15);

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
    //@ ghost double e14  = x14_prev - x14_opt;
    //@ ghost double e15  = x15_prev - x15_opt;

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
    //@ ghost double en14 = x14 - x14_opt;
    //@ ghost double en15 = x15 - x15_opt;

    //@ assert en1 == step1(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15);
    //@ assert en2 == step2(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15);
    //@ assert en3 == step3(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15);
    //@ assert en4 == step4(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15);
    //@ assert en5 == step5(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15);
    //@ assert en6 == step6(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15);
    //@ assert en7 == step7(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15);
    //@ assert en8 == step8(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15);
    //@ assert en9 == step9(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15);
    //@ assert en10 == step10(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15);
    //@ assert en11 == step11(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15);
    //@ assert en12 == step12(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15);
    //@ assert en13 == step13(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15);
    //@ assert en14 == step14(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15);
    //@ assert en15 == step15(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15);

    //@ assert normN(en1, en2, en3, en4, en5, en6, en7, en8, en9, en10, en11, en12, en13, en14, en15) <= (RHO*RHO) * normN(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15);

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
  out.x14 = x14;
  out.x15 = x15;
  return out;
}
