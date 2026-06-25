#include <math.h>
#define SQRTN 3.3166247903554003

#define mu_max 13.019540175664716
#define EPS_FP 4.1535800000000002e-13
#define TOL 1.0000000000000001e-05
#define N_IT 417

#define Q_1_1 0.00091209206808310218
#define Q_1_2 0
#define Q_1_3 0
#define Q_1_4 0
#define Q_1_5 0
#define Q_1_6 0
#define Q_1_7 0
#define Q_1_8 0
#define Q_1_9 0
#define Q_1_10 0
#define Q_1_11 0
#define Q_2_2 0.000915704179112936
#define Q_2_3 0
#define Q_2_4 0
#define Q_2_5 0
#define Q_2_6 0
#define Q_2_7 0
#define Q_2_8 0
#define Q_2_9 0
#define Q_2_10 0
#define Q_2_11 0
#define Q_3_3 0.0010951975417931247
#define Q_3_4 0
#define Q_3_5 0
#define Q_3_6 0
#define Q_3_7 0
#define Q_3_8 0
#define Q_3_9 0
#define Q_3_10 0
#define Q_3_11 0
#define Q_4_4 0.0011822875424968814
#define Q_4_5 0
#define Q_4_6 0
#define Q_4_7 0
#define Q_4_8 0
#define Q_4_9 0
#define Q_4_10 0
#define Q_4_11 0
#define Q_5_5 0.002391008562395369
#define Q_5_6 0
#define Q_5_7 0
#define Q_5_8 0
#define Q_5_9 0
#define Q_5_10 0
#define Q_5_11 0
#define Q_6_6 0.003326381142424408
#define Q_6_7 0
#define Q_6_8 0
#define Q_6_9 0
#define Q_6_10 0
#define Q_6_11 0
#define Q_7_7 0.0033493421979070709
#define Q_7_8 0
#define Q_7_9 0
#define Q_7_10 0
#define Q_7_11 0
#define Q_8_8 0.0041478307362635206
#define Q_8_9 0
#define Q_8_10 0
#define Q_8_11 0
#define Q_9_9 0.0060556650149018445
#define Q_9_10 0
#define Q_9_11 0
#define Q_10_10 0.013233888101651504
#define Q_10_11 0
#define Q_11_11 0.053850898930706034

#define ALPHA 36.521014713097415
#define L 0.053850898930706048
#define m 0.00091209206808310337
#define RHO    0.96673487310791018

/*@ lemma convergence_sound:
    0.0 <= RHO < 1.0;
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
    logic real x3_opt;
    logic real x4_opt;
    logic real x5_opt;
    logic real x6_opt;
    logic real x7_opt;
    logic real x8_opt;
    logic real x9_opt;
    logic real x10_opt;
    logic real x11_opt;
    logic real P1;
    logic real P2;
    logic real P3;
    logic real P4;
    logic real P5;
    logic real P6;
    logic real P7;
    logic real P8;
    logic real P9;
    logic real P10;
    logic real P11;
}
*/

/*@
    logic real sqr(real a) = a*a;
    logic real norm2(real a1, real a2, real a3, real a4, real a5, real a6, real a7, real a8, real a9, real a10, real a11) = sqr(a1) + sqr(a2) + sqr(a3) + sqr(a4) + sqr(a5) + sqr(a6) + sqr(a7) + sqr(a8) + sqr(a9) + sqr(a10) + sqr(a11);
    logic real norm (real a1, real a2, real a3, real a4, real a5, real a6, real a7, real a8, real a9, real a10, real a11) = \sqrt(norm2(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11));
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
    axiom pow_RHO_256: \pow(RHO, 256) == \pow(RHO, 128) * \pow(RHO, 128);
    axiom pow_RHO_258: \pow(RHO, 258) == \pow(RHO, 256) * \pow(RHO, 2);
    axiom pow_RHO_260: \pow(RHO, 260) == \pow(RHO, 258) * \pow(RHO, 2);
    axiom pow_RHO_262: \pow(RHO, 262) == \pow(RHO, 260) * \pow(RHO, 2);
    axiom pow_RHO_264: \pow(RHO, 264) == \pow(RHO, 262) * \pow(RHO, 2);
    axiom pow_RHO_266: \pow(RHO, 266) == \pow(RHO, 264) * \pow(RHO, 2);
    axiom pow_RHO_268: \pow(RHO, 268) == \pow(RHO, 266) * \pow(RHO, 2);
    axiom pow_RHO_270: \pow(RHO, 270) == \pow(RHO, 268) * \pow(RHO, 2);
    axiom pow_RHO_272: \pow(RHO, 272) == \pow(RHO, 270) * \pow(RHO, 2);
    axiom pow_RHO_274: \pow(RHO, 274) == \pow(RHO, 272) * \pow(RHO, 2);
    axiom pow_RHO_276: \pow(RHO, 276) == \pow(RHO, 274) * \pow(RHO, 2);
    axiom pow_RHO_278: \pow(RHO, 278) == \pow(RHO, 276) * \pow(RHO, 2);
    axiom pow_RHO_280: \pow(RHO, 280) == \pow(RHO, 278) * \pow(RHO, 2);
    axiom pow_RHO_282: \pow(RHO, 282) == \pow(RHO, 280) * \pow(RHO, 2);
    axiom pow_RHO_284: \pow(RHO, 284) == \pow(RHO, 282) * \pow(RHO, 2);
    axiom pow_RHO_286: \pow(RHO, 286) == \pow(RHO, 284) * \pow(RHO, 2);
    axiom pow_RHO_288: \pow(RHO, 288) == \pow(RHO, 286) * \pow(RHO, 2);
    axiom pow_RHO_290: \pow(RHO, 290) == \pow(RHO, 288) * \pow(RHO, 2);
    axiom pow_RHO_292: \pow(RHO, 292) == \pow(RHO, 290) * \pow(RHO, 2);
    axiom pow_RHO_294: \pow(RHO, 294) == \pow(RHO, 292) * \pow(RHO, 2);
    axiom pow_RHO_296: \pow(RHO, 296) == \pow(RHO, 294) * \pow(RHO, 2);
    axiom pow_RHO_298: \pow(RHO, 298) == \pow(RHO, 296) * \pow(RHO, 2);
    axiom pow_RHO_300: \pow(RHO, 300) == \pow(RHO, 298) * \pow(RHO, 2);
    axiom pow_RHO_302: \pow(RHO, 302) == \pow(RHO, 300) * \pow(RHO, 2);
    axiom pow_RHO_304: \pow(RHO, 304) == \pow(RHO, 302) * \pow(RHO, 2);
    axiom pow_RHO_306: \pow(RHO, 306) == \pow(RHO, 304) * \pow(RHO, 2);
    axiom pow_RHO_308: \pow(RHO, 308) == \pow(RHO, 306) * \pow(RHO, 2);
    axiom pow_RHO_310: \pow(RHO, 310) == \pow(RHO, 308) * \pow(RHO, 2);
    axiom pow_RHO_312: \pow(RHO, 312) == \pow(RHO, 310) * \pow(RHO, 2);
    axiom pow_RHO_314: \pow(RHO, 314) == \pow(RHO, 312) * \pow(RHO, 2);
    axiom pow_RHO_316: \pow(RHO, 316) == \pow(RHO, 314) * \pow(RHO, 2);
    axiom pow_RHO_318: \pow(RHO, 318) == \pow(RHO, 316) * \pow(RHO, 2);
    axiom pow_RHO_320: \pow(RHO, 320) == \pow(RHO, 318) * \pow(RHO, 2);
    axiom pow_RHO_322: \pow(RHO, 322) == \pow(RHO, 320) * \pow(RHO, 2);
    axiom pow_RHO_324: \pow(RHO, 324) == \pow(RHO, 322) * \pow(RHO, 2);
    axiom pow_RHO_326: \pow(RHO, 326) == \pow(RHO, 324) * \pow(RHO, 2);
    axiom pow_RHO_328: \pow(RHO, 328) == \pow(RHO, 326) * \pow(RHO, 2);
    axiom pow_RHO_330: \pow(RHO, 330) == \pow(RHO, 328) * \pow(RHO, 2);
    axiom pow_RHO_332: \pow(RHO, 332) == \pow(RHO, 330) * \pow(RHO, 2);
    axiom pow_RHO_334: \pow(RHO, 334) == \pow(RHO, 332) * \pow(RHO, 2);
    axiom pow_RHO_336: \pow(RHO, 336) == \pow(RHO, 334) * \pow(RHO, 2);
    axiom pow_RHO_338: \pow(RHO, 338) == \pow(RHO, 336) * \pow(RHO, 2);
    axiom pow_RHO_340: \pow(RHO, 340) == \pow(RHO, 338) * \pow(RHO, 2);
    axiom pow_RHO_342: \pow(RHO, 342) == \pow(RHO, 340) * \pow(RHO, 2);
    axiom pow_RHO_344: \pow(RHO, 344) == \pow(RHO, 342) * \pow(RHO, 2);
    axiom pow_RHO_346: \pow(RHO, 346) == \pow(RHO, 344) * \pow(RHO, 2);
    axiom pow_RHO_348: \pow(RHO, 348) == \pow(RHO, 346) * \pow(RHO, 2);
    axiom pow_RHO_350: \pow(RHO, 350) == \pow(RHO, 348) * \pow(RHO, 2);
    axiom pow_RHO_352: \pow(RHO, 352) == \pow(RHO, 350) * \pow(RHO, 2);
    axiom pow_RHO_354: \pow(RHO, 354) == \pow(RHO, 352) * \pow(RHO, 2);
    axiom pow_RHO_356: \pow(RHO, 356) == \pow(RHO, 354) * \pow(RHO, 2);
    axiom pow_RHO_358: \pow(RHO, 358) == \pow(RHO, 356) * \pow(RHO, 2);
    axiom pow_RHO_360: \pow(RHO, 360) == \pow(RHO, 358) * \pow(RHO, 2);
    axiom pow_RHO_362: \pow(RHO, 362) == \pow(RHO, 360) * \pow(RHO, 2);
    axiom pow_RHO_364: \pow(RHO, 364) == \pow(RHO, 362) * \pow(RHO, 2);
    axiom pow_RHO_366: \pow(RHO, 366) == \pow(RHO, 364) * \pow(RHO, 2);
    axiom pow_RHO_368: \pow(RHO, 368) == \pow(RHO, 366) * \pow(RHO, 2);
    axiom pow_RHO_370: \pow(RHO, 370) == \pow(RHO, 368) * \pow(RHO, 2);
    axiom pow_RHO_372: \pow(RHO, 372) == \pow(RHO, 370) * \pow(RHO, 2);
    axiom pow_RHO_374: \pow(RHO, 374) == \pow(RHO, 372) * \pow(RHO, 2);
    axiom pow_RHO_376: \pow(RHO, 376) == \pow(RHO, 374) * \pow(RHO, 2);
    axiom pow_RHO_378: \pow(RHO, 378) == \pow(RHO, 376) * \pow(RHO, 2);
    axiom pow_RHO_380: \pow(RHO, 380) == \pow(RHO, 378) * \pow(RHO, 2);
    axiom pow_RHO_382: \pow(RHO, 382) == \pow(RHO, 380) * \pow(RHO, 2);
    axiom pow_RHO_384: \pow(RHO, 384) == \pow(RHO, 382) * \pow(RHO, 2);
    axiom pow_RHO_386: \pow(RHO, 386) == \pow(RHO, 384) * \pow(RHO, 2);
    axiom pow_RHO_388: \pow(RHO, 388) == \pow(RHO, 386) * \pow(RHO, 2);
    axiom pow_RHO_390: \pow(RHO, 390) == \pow(RHO, 388) * \pow(RHO, 2);
    axiom pow_RHO_392: \pow(RHO, 392) == \pow(RHO, 390) * \pow(RHO, 2);
    axiom pow_RHO_394: \pow(RHO, 394) == \pow(RHO, 392) * \pow(RHO, 2);
    axiom pow_RHO_396: \pow(RHO, 396) == \pow(RHO, 394) * \pow(RHO, 2);
    axiom pow_RHO_398: \pow(RHO, 398) == \pow(RHO, 396) * \pow(RHO, 2);
    axiom pow_RHO_400: \pow(RHO, 400) == \pow(RHO, 398) * \pow(RHO, 2);
    axiom pow_RHO_402: \pow(RHO, 402) == \pow(RHO, 400) * \pow(RHO, 2);
    axiom pow_RHO_404: \pow(RHO, 404) == \pow(RHO, 402) * \pow(RHO, 2);
    axiom pow_RHO_406: \pow(RHO, 406) == \pow(RHO, 404) * \pow(RHO, 2);
    axiom pow_RHO_408: \pow(RHO, 408) == \pow(RHO, 406) * \pow(RHO, 2);
    axiom pow_RHO_410: \pow(RHO, 410) == \pow(RHO, 408) * \pow(RHO, 2);
    axiom pow_RHO_412: \pow(RHO, 412) == \pow(RHO, 410) * \pow(RHO, 2);
    axiom pow_RHO_414: \pow(RHO, 414) == \pow(RHO, 412) * \pow(RHO, 2);
    axiom pow_RHO_416: \pow(RHO, 416) == \pow(RHO, 414) * \pow(RHO, 2);
    axiom pow_RHO_417: \pow(RHO, 417) == \pow(RHO, 416) * RHO;
}
*/

/*@ lemma N_IT_sufficient:
    \pow(RHO, N_IT) * mu_max
    + SQRTN * EPS_FP * (1 - \pow(RHO, N_IT)) / (1 - RHO)
    <= TOL;
*/

typedef struct { double x1; double x2; double x3; double x4; double x5; double x6; double x7; double x8; double x9; double x10; double x11; } vec11;

/*@
    logic real step1(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11)
        = e1 - ALPHA*(Q_1_1*e1 + Q_1_2*e2 + Q_1_3*e3 + Q_1_4*e4 + Q_1_5*e5 + Q_1_6*e6 + Q_1_7*e7 + Q_1_8*e8 + Q_1_9*e9 + Q_1_10*e10 + Q_1_11*e11);
    logic real step2(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11)
        = e2 - ALPHA*(Q_1_2*e1 + Q_2_2*e2 + Q_2_3*e3 + Q_2_4*e4 + Q_2_5*e5 + Q_2_6*e6 + Q_2_7*e7 + Q_2_8*e8 + Q_2_9*e9 + Q_2_10*e10 + Q_2_11*e11);
    logic real step3(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11)
        = e3 - ALPHA*(Q_1_3*e1 + Q_2_3*e2 + Q_3_3*e3 + Q_3_4*e4 + Q_3_5*e5 + Q_3_6*e6 + Q_3_7*e7 + Q_3_8*e8 + Q_3_9*e9 + Q_3_10*e10 + Q_3_11*e11);
    logic real step4(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11)
        = e4 - ALPHA*(Q_1_4*e1 + Q_2_4*e2 + Q_3_4*e3 + Q_4_4*e4 + Q_4_5*e5 + Q_4_6*e6 + Q_4_7*e7 + Q_4_8*e8 + Q_4_9*e9 + Q_4_10*e10 + Q_4_11*e11);
    logic real step5(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11)
        = e5 - ALPHA*(Q_1_5*e1 + Q_2_5*e2 + Q_3_5*e3 + Q_4_5*e4 + Q_5_5*e5 + Q_5_6*e6 + Q_5_7*e7 + Q_5_8*e8 + Q_5_9*e9 + Q_5_10*e10 + Q_5_11*e11);
    logic real step6(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11)
        = e6 - ALPHA*(Q_1_6*e1 + Q_2_6*e2 + Q_3_6*e3 + Q_4_6*e4 + Q_5_6*e5 + Q_6_6*e6 + Q_6_7*e7 + Q_6_8*e8 + Q_6_9*e9 + Q_6_10*e10 + Q_6_11*e11);
    logic real step7(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11)
        = e7 - ALPHA*(Q_1_7*e1 + Q_2_7*e2 + Q_3_7*e3 + Q_4_7*e4 + Q_5_7*e5 + Q_6_7*e6 + Q_7_7*e7 + Q_7_8*e8 + Q_7_9*e9 + Q_7_10*e10 + Q_7_11*e11);
    logic real step8(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11)
        = e8 - ALPHA*(Q_1_8*e1 + Q_2_8*e2 + Q_3_8*e3 + Q_4_8*e4 + Q_5_8*e5 + Q_6_8*e6 + Q_7_8*e7 + Q_8_8*e8 + Q_8_9*e9 + Q_8_10*e10 + Q_8_11*e11);
    logic real step9(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11)
        = e9 - ALPHA*(Q_1_9*e1 + Q_2_9*e2 + Q_3_9*e3 + Q_4_9*e4 + Q_5_9*e5 + Q_6_9*e6 + Q_7_9*e7 + Q_8_9*e8 + Q_9_9*e9 + Q_9_10*e10 + Q_9_11*e11);
    logic real step10(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11)
        = e10 - ALPHA*(Q_1_10*e1 + Q_2_10*e2 + Q_3_10*e3 + Q_4_10*e4 + Q_5_10*e5 + Q_6_10*e6 + Q_7_10*e7 + Q_8_10*e8 + Q_9_10*e9 + Q_10_10*e10 + Q_10_11*e11);
    logic real step11(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11)
        = e11 - ALPHA*(Q_1_11*e1 + Q_2_11*e2 + Q_3_11*e3 + Q_4_11*e4 + Q_5_11*e5 + Q_6_11*e6 + Q_7_11*e7 + Q_8_11*e8 + Q_9_11*e9 + Q_10_11*e10 + Q_11_11*e11);
*/

/*@ axiomatic CoupledGDContraction {
  lemma one_step_contraction_norm:
    \forall real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11;
      norm(step1(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11), step2(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11), step3(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11), step4(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11), step5(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11), step6(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11), step7(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11), step8(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11), step9(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11), step10(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11), step11(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11))
        <= RHO * norm(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11);
}
*/

/*@
  requires mu >= 0.0;
  requires 0 <= N_IT;
  requires mu <= mu_max;
  requires Q_1_1*x1_opt + Q_1_2*x2_opt + Q_1_3*x3_opt + Q_1_4*x4_opt + Q_1_5*x5_opt + Q_1_6*x6_opt + Q_1_7*x7_opt + Q_1_8*x8_opt + Q_1_9*x9_opt + Q_1_10*x10_opt + Q_1_11*x11_opt + P1 == 0.0;
  requires Q_1_2*x1_opt + Q_2_2*x2_opt + Q_2_3*x3_opt + Q_2_4*x4_opt + Q_2_5*x5_opt + Q_2_6*x6_opt + Q_2_7*x7_opt + Q_2_8*x8_opt + Q_2_9*x9_opt + Q_2_10*x10_opt + Q_2_11*x11_opt + P2 == 0.0;
  requires Q_1_3*x1_opt + Q_2_3*x2_opt + Q_3_3*x3_opt + Q_3_4*x4_opt + Q_3_5*x5_opt + Q_3_6*x6_opt + Q_3_7*x7_opt + Q_3_8*x8_opt + Q_3_9*x9_opt + Q_3_10*x10_opt + Q_3_11*x11_opt + P3 == 0.0;
  requires Q_1_4*x1_opt + Q_2_4*x2_opt + Q_3_4*x3_opt + Q_4_4*x4_opt + Q_4_5*x5_opt + Q_4_6*x6_opt + Q_4_7*x7_opt + Q_4_8*x8_opt + Q_4_9*x9_opt + Q_4_10*x10_opt + Q_4_11*x11_opt + P4 == 0.0;
  requires Q_1_5*x1_opt + Q_2_5*x2_opt + Q_3_5*x3_opt + Q_4_5*x4_opt + Q_5_5*x5_opt + Q_5_6*x6_opt + Q_5_7*x7_opt + Q_5_8*x8_opt + Q_5_9*x9_opt + Q_5_10*x10_opt + Q_5_11*x11_opt + P5 == 0.0;
  requires Q_1_6*x1_opt + Q_2_6*x2_opt + Q_3_6*x3_opt + Q_4_6*x4_opt + Q_5_6*x5_opt + Q_6_6*x6_opt + Q_6_7*x7_opt + Q_6_8*x8_opt + Q_6_9*x9_opt + Q_6_10*x10_opt + Q_6_11*x11_opt + P6 == 0.0;
  requires Q_1_7*x1_opt + Q_2_7*x2_opt + Q_3_7*x3_opt + Q_4_7*x4_opt + Q_5_7*x5_opt + Q_6_7*x6_opt + Q_7_7*x7_opt + Q_7_8*x8_opt + Q_7_9*x9_opt + Q_7_10*x10_opt + Q_7_11*x11_opt + P7 == 0.0;
  requires Q_1_8*x1_opt + Q_2_8*x2_opt + Q_3_8*x3_opt + Q_4_8*x4_opt + Q_5_8*x5_opt + Q_6_8*x6_opt + Q_7_8*x7_opt + Q_8_8*x8_opt + Q_8_9*x9_opt + Q_8_10*x10_opt + Q_8_11*x11_opt + P8 == 0.0;
  requires Q_1_9*x1_opt + Q_2_9*x2_opt + Q_3_9*x3_opt + Q_4_9*x4_opt + Q_5_9*x5_opt + Q_6_9*x6_opt + Q_7_9*x7_opt + Q_8_9*x8_opt + Q_9_9*x9_opt + Q_9_10*x10_opt + Q_9_11*x11_opt + P9 == 0.0;
  requires Q_1_10*x1_opt + Q_2_10*x2_opt + Q_3_10*x3_opt + Q_4_10*x4_opt + Q_5_10*x5_opt + Q_6_10*x6_opt + Q_7_10*x7_opt + Q_8_10*x8_opt + Q_9_10*x9_opt + Q_10_10*x10_opt + Q_10_11*x11_opt + P10 == 0.0;
  requires Q_1_11*x1_opt + Q_2_11*x2_opt + Q_3_11*x3_opt + Q_4_11*x4_opt + Q_5_11*x5_opt + Q_6_11*x6_opt + Q_7_11*x7_opt + Q_8_11*x8_opt + Q_9_11*x9_opt + Q_10_11*x10_opt + Q_11_11*x11_opt + P11 == 0.0;
  requires norm(x1_init - x1_opt, x2_init - x2_opt, x3_init - x3_opt, x4_init - x4_opt, x5_init - x5_opt, x6_init - x6_opt, x7_init - x7_opt, x8_init - x8_opt, x9_init - x9_opt, x10_init - x10_opt, x11_init - x11_opt) <= mu;
  assigns  \nothing;
  ensures norm(\result.x1 - x1_opt, \result.x2 - x2_opt, \result.x3 - x3_opt, \result.x4 - x4_opt, \result.x5 - x5_opt, \result.x6 - x6_opt, \result.x7 - x7_opt, \result.x8 - x8_opt, \result.x9 - x9_opt, \result.x10 - x10_opt, \result.x11 - x11_opt) <= TOL;
*/
vec11 gradient_descent_11x11(double x1_init, double x2_init, double x3_init, double x4_init, double x5_init, double x6_init, double x7_init, double x8_init, double x9_init, double x10_init, double x11_init,
                          double P1, double P2, double P3, double P4, double P5, double P6, double P7, double P8, double P9, double P10, double P11,
                          double mu) {
  vec11 out;
  double x1 = x1_init, x1_prev = x1_init;
  double x2 = x2_init, x2_prev = x2_init;
  double x3 = x3_init, x3_prev = x3_init;
  double x4 = x4_init, x4_prev = x4_init;
  double x5 = x5_init, x5_prev = x5_init;
  double x6 = x6_init, x6_prev = x6_init;
  double x7 = x7_init, x7_prev = x7_init;
  double x8 = x8_init, x8_prev = x8_init;
  double x9 = x9_init, x9_prev = x9_init;
  double x10 = x10_init, x10_prev = x10_init;
  double x11 = x11_init, x11_prev = x11_init;
  //@ ghost double B = mu;

  /*@
    loop invariant 0 <= j <= N_IT;
    loop invariant B >= 0;
    loop invariant B == \pow(RHO, j) * mu + SQRTN * EPS_FP * (1 - \pow(RHO, j)) / (1 - RHO);
    loop invariant norm(x1 - x1_opt, x2 - x2_opt, x3 - x3_opt, x4 - x4_opt, x5 - x5_opt, x6 - x6_opt, x7 - x7_opt, x8 - x8_opt, x9 - x9_opt, x10 - x10_opt, x11 - x11_opt) <= B;
    loop assigns j, x1, x2, x3, x4, x5, x6, x7, x8, x9, x10, x11, x1_prev, x2_prev, x3_prev, x4_prev, x5_prev, x6_prev, x7_prev, x8_prev, x9_prev, x10_prev, x11_prev, B;
    loop variant N_IT - j;
  */
  for (int j = 0; j < N_IT; j++) {
    x1_prev = x1; x2_prev = x2; x3_prev = x3; x4_prev = x4; x5_prev = x5; x6_prev = x6; x7_prev = x7; x8_prev = x8; x9_prev = x9; x10_prev = x10; x11_prev = x11;
    x1 = x1_prev - ALPHA*(Q_1_1*x1_prev + Q_1_2*x2_prev + Q_1_3*x3_prev + Q_1_4*x4_prev + Q_1_5*x5_prev + Q_1_6*x6_prev + Q_1_7*x7_prev + Q_1_8*x8_prev + Q_1_9*x9_prev + Q_1_10*x10_prev + Q_1_11*x11_prev + P1);
    x2 = x2_prev - ALPHA*(Q_1_2*x1_prev + Q_2_2*x2_prev + Q_2_3*x3_prev + Q_2_4*x4_prev + Q_2_5*x5_prev + Q_2_6*x6_prev + Q_2_7*x7_prev + Q_2_8*x8_prev + Q_2_9*x9_prev + Q_2_10*x10_prev + Q_2_11*x11_prev + P2);
    x3 = x3_prev - ALPHA*(Q_1_3*x1_prev + Q_2_3*x2_prev + Q_3_3*x3_prev + Q_3_4*x4_prev + Q_3_5*x5_prev + Q_3_6*x6_prev + Q_3_7*x7_prev + Q_3_8*x8_prev + Q_3_9*x9_prev + Q_3_10*x10_prev + Q_3_11*x11_prev + P3);
    x4 = x4_prev - ALPHA*(Q_1_4*x1_prev + Q_2_4*x2_prev + Q_3_4*x3_prev + Q_4_4*x4_prev + Q_4_5*x5_prev + Q_4_6*x6_prev + Q_4_7*x7_prev + Q_4_8*x8_prev + Q_4_9*x9_prev + Q_4_10*x10_prev + Q_4_11*x11_prev + P4);
    x5 = x5_prev - ALPHA*(Q_1_5*x1_prev + Q_2_5*x2_prev + Q_3_5*x3_prev + Q_4_5*x4_prev + Q_5_5*x5_prev + Q_5_6*x6_prev + Q_5_7*x7_prev + Q_5_8*x8_prev + Q_5_9*x9_prev + Q_5_10*x10_prev + Q_5_11*x11_prev + P5);
    x6 = x6_prev - ALPHA*(Q_1_6*x1_prev + Q_2_6*x2_prev + Q_3_6*x3_prev + Q_4_6*x4_prev + Q_5_6*x5_prev + Q_6_6*x6_prev + Q_6_7*x7_prev + Q_6_8*x8_prev + Q_6_9*x9_prev + Q_6_10*x10_prev + Q_6_11*x11_prev + P6);
    x7 = x7_prev - ALPHA*(Q_1_7*x1_prev + Q_2_7*x2_prev + Q_3_7*x3_prev + Q_4_7*x4_prev + Q_5_7*x5_prev + Q_6_7*x6_prev + Q_7_7*x7_prev + Q_7_8*x8_prev + Q_7_9*x9_prev + Q_7_10*x10_prev + Q_7_11*x11_prev + P7);
    x8 = x8_prev - ALPHA*(Q_1_8*x1_prev + Q_2_8*x2_prev + Q_3_8*x3_prev + Q_4_8*x4_prev + Q_5_8*x5_prev + Q_6_8*x6_prev + Q_7_8*x7_prev + Q_8_8*x8_prev + Q_8_9*x9_prev + Q_8_10*x10_prev + Q_8_11*x11_prev + P8);
    x9 = x9_prev - ALPHA*(Q_1_9*x1_prev + Q_2_9*x2_prev + Q_3_9*x3_prev + Q_4_9*x4_prev + Q_5_9*x5_prev + Q_6_9*x6_prev + Q_7_9*x7_prev + Q_8_9*x8_prev + Q_9_9*x9_prev + Q_9_10*x10_prev + Q_9_11*x11_prev + P9);
    x10 = x10_prev - ALPHA*(Q_1_10*x1_prev + Q_2_10*x2_prev + Q_3_10*x3_prev + Q_4_10*x4_prev + Q_5_10*x5_prev + Q_6_10*x6_prev + Q_7_10*x7_prev + Q_8_10*x8_prev + Q_9_10*x9_prev + Q_10_10*x10_prev + Q_10_11*x11_prev + P10);
    x11 = x11_prev - ALPHA*(Q_1_11*x1_prev + Q_2_11*x2_prev + Q_3_11*x3_prev + Q_4_11*x4_prev + Q_5_11*x5_prev + Q_6_11*x6_prev + Q_7_11*x7_prev + Q_8_11*x8_prev + Q_9_11*x9_prev + Q_10_11*x10_prev + Q_11_11*x11_prev + P11);


    //@ ghost B = RHO * B + SQRTN * EPS_FP;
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
  return out;
}
