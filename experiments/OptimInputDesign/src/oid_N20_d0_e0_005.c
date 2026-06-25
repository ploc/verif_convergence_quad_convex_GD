#include <math.h>
#define SQRTN 4.5825756949558407

#define mu_max 13.417004627382113
#define EPS_FP 6.3938969999999999e-13
#define TOL 1.0000000000000001e-05
#define N_IT 810

#define Q_1_1 0.00047620452990106154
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
#define Q_1_12 0
#define Q_1_13 0
#define Q_1_14 0
#define Q_1_15 0
#define Q_1_16 0
#define Q_1_17 0
#define Q_1_18 0
#define Q_1_19 0
#define Q_1_20 0
#define Q_1_21 0
#define Q_2_2 0.00047623427686697652
#define Q_2_3 0
#define Q_2_4 0
#define Q_2_5 0
#define Q_2_6 0
#define Q_2_7 0
#define Q_2_8 0
#define Q_2_9 0
#define Q_2_10 0
#define Q_2_11 0
#define Q_2_12 0
#define Q_2_13 0
#define Q_2_14 0
#define Q_2_15 0
#define Q_2_16 0
#define Q_2_17 0
#define Q_2_18 0
#define Q_2_19 0
#define Q_2_20 0
#define Q_2_21 0
#define Q_3_3 0.00056798766849601359
#define Q_3_4 0
#define Q_3_5 0
#define Q_3_6 0
#define Q_3_7 0
#define Q_3_8 0
#define Q_3_9 0
#define Q_3_10 0
#define Q_3_11 0
#define Q_3_12 0
#define Q_3_13 0
#define Q_3_14 0
#define Q_3_15 0
#define Q_3_16 0
#define Q_3_17 0
#define Q_3_18 0
#define Q_3_19 0
#define Q_3_20 0
#define Q_3_21 0
#define Q_4_4 0.00056958865353752043
#define Q_4_5 0
#define Q_4_6 0
#define Q_4_7 0
#define Q_4_8 0
#define Q_4_9 0
#define Q_4_10 0
#define Q_4_11 0
#define Q_4_12 0
#define Q_4_13 0
#define Q_4_14 0
#define Q_4_15 0
#define Q_4_16 0
#define Q_4_17 0
#define Q_4_18 0
#define Q_4_19 0
#define Q_4_20 0
#define Q_4_21 0
#define Q_5_5 0.00057454984114433598
#define Q_5_6 0
#define Q_5_7 0
#define Q_5_8 0
#define Q_5_9 0
#define Q_5_10 0
#define Q_5_11 0
#define Q_5_12 0
#define Q_5_13 0
#define Q_5_14 0
#define Q_5_15 0
#define Q_5_16 0
#define Q_5_17 0
#define Q_5_18 0
#define Q_5_19 0
#define Q_5_20 0
#define Q_5_21 0
#define Q_6_6 0.0005773403512721537
#define Q_6_7 0
#define Q_6_8 0
#define Q_6_9 0
#define Q_6_10 0
#define Q_6_11 0
#define Q_6_12 0
#define Q_6_13 0
#define Q_6_14 0
#define Q_6_15 0
#define Q_6_16 0
#define Q_6_17 0
#define Q_6_18 0
#define Q_6_19 0
#define Q_6_20 0
#define Q_6_21 0
#define Q_7_7 0.00065086497028862323
#define Q_7_8 0
#define Q_7_9 0
#define Q_7_10 0
#define Q_7_11 0
#define Q_7_12 0
#define Q_7_13 0
#define Q_7_14 0
#define Q_7_15 0
#define Q_7_16 0
#define Q_7_17 0
#define Q_7_18 0
#define Q_7_19 0
#define Q_7_20 0
#define Q_7_21 0
#define Q_8_8 0.0010477205201829464
#define Q_8_9 0
#define Q_8_10 0
#define Q_8_11 0
#define Q_8_12 0
#define Q_8_13 0
#define Q_8_14 0
#define Q_8_15 0
#define Q_8_16 0
#define Q_8_17 0
#define Q_8_18 0
#define Q_8_19 0
#define Q_8_20 0
#define Q_8_21 0
#define Q_9_9 0.0016138720630778632
#define Q_9_10 0
#define Q_9_11 0
#define Q_9_12 0
#define Q_9_13 0
#define Q_9_14 0
#define Q_9_15 0
#define Q_9_16 0
#define Q_9_17 0
#define Q_9_18 0
#define Q_9_19 0
#define Q_9_20 0
#define Q_9_21 0
#define Q_10_10 0.001615364266474459
#define Q_10_11 0
#define Q_10_12 0
#define Q_10_13 0
#define Q_10_14 0
#define Q_10_15 0
#define Q_10_16 0
#define Q_10_17 0
#define Q_10_18 0
#define Q_10_19 0
#define Q_10_20 0
#define Q_10_21 0
#define Q_11_11 0.0016849232979487159
#define Q_11_12 0
#define Q_11_13 0
#define Q_11_14 0
#define Q_11_15 0
#define Q_11_16 0
#define Q_11_17 0
#define Q_11_18 0
#define Q_11_19 0
#define Q_11_20 0
#define Q_11_21 0
#define Q_12_12 0.0018137017678583989
#define Q_12_13 0
#define Q_12_14 0
#define Q_12_15 0
#define Q_12_16 0
#define Q_12_17 0
#define Q_12_18 0
#define Q_12_19 0
#define Q_12_20 0
#define Q_12_21 0
#define Q_13_13 0.0021184794907049723
#define Q_13_14 0
#define Q_13_15 0
#define Q_13_16 0
#define Q_13_17 0
#define Q_13_18 0
#define Q_13_19 0
#define Q_13_20 0
#define Q_13_21 0
#define Q_14_14 0.0022690496460739192
#define Q_14_15 0
#define Q_14_16 0
#define Q_14_17 0
#define Q_14_18 0
#define Q_14_19 0
#define Q_14_20 0
#define Q_14_21 0
#define Q_15_15 0.0022861165317466852
#define Q_15_16 0
#define Q_15_17 0
#define Q_15_18 0
#define Q_15_19 0
#define Q_15_20 0
#define Q_15_21 0
#define Q_16_16 0.0026772412338645817
#define Q_16_17 0
#define Q_16_18 0
#define Q_16_19 0
#define Q_16_20 0
#define Q_16_21 0
#define Q_17_17 0.003451534451397861
#define Q_17_18 0
#define Q_17_19 0
#define Q_17_20 0
#define Q_17_21 0
#define Q_18_18 0.0050945053191469537
#define Q_18_19 0
#define Q_18_20 0
#define Q_18_21 0
#define Q_19_19 0.0086891598959057022
#define Q_19_20 0
#define Q_19_21 0
#define Q_20_20 0.018802765447933089
#define Q_20_21 0
#define Q_21_21 0.054623292539073484

#define ALPHA 36.297971966901294
#define L 0.05462329253907354
#define m 0.00047620452990106458
#define RHO    0.98272606805419938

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
    logic real x12_opt;
    logic real x13_opt;
    logic real x14_opt;
    logic real x15_opt;
    logic real x16_opt;
    logic real x17_opt;
    logic real x18_opt;
    logic real x19_opt;
    logic real x20_opt;
    logic real x21_opt;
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
    logic real P12;
    logic real P13;
    logic real P14;
    logic real P15;
    logic real P16;
    logic real P17;
    logic real P18;
    logic real P19;
    logic real P20;
    logic real P21;
}
*/

/*@
    logic real sqr(real a) = a*a;
    logic real norm2(real a1, real a2, real a3, real a4, real a5, real a6, real a7, real a8, real a9, real a10, real a11, real a12, real a13, real a14, real a15, real a16, real a17, real a18, real a19, real a20, real a21) = sqr(a1) + sqr(a2) + sqr(a3) + sqr(a4) + sqr(a5) + sqr(a6) + sqr(a7) + sqr(a8) + sqr(a9) + sqr(a10) + sqr(a11) + sqr(a12) + sqr(a13) + sqr(a14) + sqr(a15) + sqr(a16) + sqr(a17) + sqr(a18) + sqr(a19) + sqr(a20) + sqr(a21);
    logic real norm (real a1, real a2, real a3, real a4, real a5, real a6, real a7, real a8, real a9, real a10, real a11, real a12, real a13, real a14, real a15, real a16, real a17, real a18, real a19, real a20, real a21) = \sqrt(norm2(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21));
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
    axiom pow_RHO_512: \pow(RHO, 512) == \pow(RHO, 256) * \pow(RHO, 256);
    axiom pow_RHO_514: \pow(RHO, 514) == \pow(RHO, 512) * \pow(RHO, 2);
    axiom pow_RHO_516: \pow(RHO, 516) == \pow(RHO, 514) * \pow(RHO, 2);
    axiom pow_RHO_518: \pow(RHO, 518) == \pow(RHO, 516) * \pow(RHO, 2);
    axiom pow_RHO_520: \pow(RHO, 520) == \pow(RHO, 518) * \pow(RHO, 2);
    axiom pow_RHO_522: \pow(RHO, 522) == \pow(RHO, 520) * \pow(RHO, 2);
    axiom pow_RHO_524: \pow(RHO, 524) == \pow(RHO, 522) * \pow(RHO, 2);
    axiom pow_RHO_526: \pow(RHO, 526) == \pow(RHO, 524) * \pow(RHO, 2);
    axiom pow_RHO_528: \pow(RHO, 528) == \pow(RHO, 526) * \pow(RHO, 2);
    axiom pow_RHO_530: \pow(RHO, 530) == \pow(RHO, 528) * \pow(RHO, 2);
    axiom pow_RHO_532: \pow(RHO, 532) == \pow(RHO, 530) * \pow(RHO, 2);
    axiom pow_RHO_534: \pow(RHO, 534) == \pow(RHO, 532) * \pow(RHO, 2);
    axiom pow_RHO_536: \pow(RHO, 536) == \pow(RHO, 534) * \pow(RHO, 2);
    axiom pow_RHO_538: \pow(RHO, 538) == \pow(RHO, 536) * \pow(RHO, 2);
    axiom pow_RHO_540: \pow(RHO, 540) == \pow(RHO, 538) * \pow(RHO, 2);
    axiom pow_RHO_542: \pow(RHO, 542) == \pow(RHO, 540) * \pow(RHO, 2);
    axiom pow_RHO_544: \pow(RHO, 544) == \pow(RHO, 542) * \pow(RHO, 2);
    axiom pow_RHO_546: \pow(RHO, 546) == \pow(RHO, 544) * \pow(RHO, 2);
    axiom pow_RHO_548: \pow(RHO, 548) == \pow(RHO, 546) * \pow(RHO, 2);
    axiom pow_RHO_550: \pow(RHO, 550) == \pow(RHO, 548) * \pow(RHO, 2);
    axiom pow_RHO_552: \pow(RHO, 552) == \pow(RHO, 550) * \pow(RHO, 2);
    axiom pow_RHO_554: \pow(RHO, 554) == \pow(RHO, 552) * \pow(RHO, 2);
    axiom pow_RHO_556: \pow(RHO, 556) == \pow(RHO, 554) * \pow(RHO, 2);
    axiom pow_RHO_558: \pow(RHO, 558) == \pow(RHO, 556) * \pow(RHO, 2);
    axiom pow_RHO_560: \pow(RHO, 560) == \pow(RHO, 558) * \pow(RHO, 2);
    axiom pow_RHO_562: \pow(RHO, 562) == \pow(RHO, 560) * \pow(RHO, 2);
    axiom pow_RHO_564: \pow(RHO, 564) == \pow(RHO, 562) * \pow(RHO, 2);
    axiom pow_RHO_566: \pow(RHO, 566) == \pow(RHO, 564) * \pow(RHO, 2);
    axiom pow_RHO_568: \pow(RHO, 568) == \pow(RHO, 566) * \pow(RHO, 2);
    axiom pow_RHO_570: \pow(RHO, 570) == \pow(RHO, 568) * \pow(RHO, 2);
    axiom pow_RHO_572: \pow(RHO, 572) == \pow(RHO, 570) * \pow(RHO, 2);
    axiom pow_RHO_574: \pow(RHO, 574) == \pow(RHO, 572) * \pow(RHO, 2);
    axiom pow_RHO_576: \pow(RHO, 576) == \pow(RHO, 574) * \pow(RHO, 2);
    axiom pow_RHO_578: \pow(RHO, 578) == \pow(RHO, 576) * \pow(RHO, 2);
    axiom pow_RHO_580: \pow(RHO, 580) == \pow(RHO, 578) * \pow(RHO, 2);
    axiom pow_RHO_582: \pow(RHO, 582) == \pow(RHO, 580) * \pow(RHO, 2);
    axiom pow_RHO_584: \pow(RHO, 584) == \pow(RHO, 582) * \pow(RHO, 2);
    axiom pow_RHO_586: \pow(RHO, 586) == \pow(RHO, 584) * \pow(RHO, 2);
    axiom pow_RHO_588: \pow(RHO, 588) == \pow(RHO, 586) * \pow(RHO, 2);
    axiom pow_RHO_590: \pow(RHO, 590) == \pow(RHO, 588) * \pow(RHO, 2);
    axiom pow_RHO_592: \pow(RHO, 592) == \pow(RHO, 590) * \pow(RHO, 2);
    axiom pow_RHO_594: \pow(RHO, 594) == \pow(RHO, 592) * \pow(RHO, 2);
    axiom pow_RHO_596: \pow(RHO, 596) == \pow(RHO, 594) * \pow(RHO, 2);
    axiom pow_RHO_598: \pow(RHO, 598) == \pow(RHO, 596) * \pow(RHO, 2);
    axiom pow_RHO_600: \pow(RHO, 600) == \pow(RHO, 598) * \pow(RHO, 2);
    axiom pow_RHO_602: \pow(RHO, 602) == \pow(RHO, 600) * \pow(RHO, 2);
    axiom pow_RHO_604: \pow(RHO, 604) == \pow(RHO, 602) * \pow(RHO, 2);
    axiom pow_RHO_606: \pow(RHO, 606) == \pow(RHO, 604) * \pow(RHO, 2);
    axiom pow_RHO_608: \pow(RHO, 608) == \pow(RHO, 606) * \pow(RHO, 2);
    axiom pow_RHO_610: \pow(RHO, 610) == \pow(RHO, 608) * \pow(RHO, 2);
    axiom pow_RHO_612: \pow(RHO, 612) == \pow(RHO, 610) * \pow(RHO, 2);
    axiom pow_RHO_614: \pow(RHO, 614) == \pow(RHO, 612) * \pow(RHO, 2);
    axiom pow_RHO_616: \pow(RHO, 616) == \pow(RHO, 614) * \pow(RHO, 2);
    axiom pow_RHO_618: \pow(RHO, 618) == \pow(RHO, 616) * \pow(RHO, 2);
    axiom pow_RHO_620: \pow(RHO, 620) == \pow(RHO, 618) * \pow(RHO, 2);
    axiom pow_RHO_622: \pow(RHO, 622) == \pow(RHO, 620) * \pow(RHO, 2);
    axiom pow_RHO_624: \pow(RHO, 624) == \pow(RHO, 622) * \pow(RHO, 2);
    axiom pow_RHO_626: \pow(RHO, 626) == \pow(RHO, 624) * \pow(RHO, 2);
    axiom pow_RHO_628: \pow(RHO, 628) == \pow(RHO, 626) * \pow(RHO, 2);
    axiom pow_RHO_630: \pow(RHO, 630) == \pow(RHO, 628) * \pow(RHO, 2);
    axiom pow_RHO_632: \pow(RHO, 632) == \pow(RHO, 630) * \pow(RHO, 2);
    axiom pow_RHO_634: \pow(RHO, 634) == \pow(RHO, 632) * \pow(RHO, 2);
    axiom pow_RHO_636: \pow(RHO, 636) == \pow(RHO, 634) * \pow(RHO, 2);
    axiom pow_RHO_638: \pow(RHO, 638) == \pow(RHO, 636) * \pow(RHO, 2);
    axiom pow_RHO_640: \pow(RHO, 640) == \pow(RHO, 638) * \pow(RHO, 2);
    axiom pow_RHO_642: \pow(RHO, 642) == \pow(RHO, 640) * \pow(RHO, 2);
    axiom pow_RHO_644: \pow(RHO, 644) == \pow(RHO, 642) * \pow(RHO, 2);
    axiom pow_RHO_646: \pow(RHO, 646) == \pow(RHO, 644) * \pow(RHO, 2);
    axiom pow_RHO_648: \pow(RHO, 648) == \pow(RHO, 646) * \pow(RHO, 2);
    axiom pow_RHO_650: \pow(RHO, 650) == \pow(RHO, 648) * \pow(RHO, 2);
    axiom pow_RHO_652: \pow(RHO, 652) == \pow(RHO, 650) * \pow(RHO, 2);
    axiom pow_RHO_654: \pow(RHO, 654) == \pow(RHO, 652) * \pow(RHO, 2);
    axiom pow_RHO_656: \pow(RHO, 656) == \pow(RHO, 654) * \pow(RHO, 2);
    axiom pow_RHO_658: \pow(RHO, 658) == \pow(RHO, 656) * \pow(RHO, 2);
    axiom pow_RHO_660: \pow(RHO, 660) == \pow(RHO, 658) * \pow(RHO, 2);
    axiom pow_RHO_662: \pow(RHO, 662) == \pow(RHO, 660) * \pow(RHO, 2);
    axiom pow_RHO_664: \pow(RHO, 664) == \pow(RHO, 662) * \pow(RHO, 2);
    axiom pow_RHO_666: \pow(RHO, 666) == \pow(RHO, 664) * \pow(RHO, 2);
    axiom pow_RHO_668: \pow(RHO, 668) == \pow(RHO, 666) * \pow(RHO, 2);
    axiom pow_RHO_670: \pow(RHO, 670) == \pow(RHO, 668) * \pow(RHO, 2);
    axiom pow_RHO_672: \pow(RHO, 672) == \pow(RHO, 670) * \pow(RHO, 2);
    axiom pow_RHO_674: \pow(RHO, 674) == \pow(RHO, 672) * \pow(RHO, 2);
    axiom pow_RHO_676: \pow(RHO, 676) == \pow(RHO, 674) * \pow(RHO, 2);
    axiom pow_RHO_678: \pow(RHO, 678) == \pow(RHO, 676) * \pow(RHO, 2);
    axiom pow_RHO_680: \pow(RHO, 680) == \pow(RHO, 678) * \pow(RHO, 2);
    axiom pow_RHO_682: \pow(RHO, 682) == \pow(RHO, 680) * \pow(RHO, 2);
    axiom pow_RHO_684: \pow(RHO, 684) == \pow(RHO, 682) * \pow(RHO, 2);
    axiom pow_RHO_686: \pow(RHO, 686) == \pow(RHO, 684) * \pow(RHO, 2);
    axiom pow_RHO_688: \pow(RHO, 688) == \pow(RHO, 686) * \pow(RHO, 2);
    axiom pow_RHO_690: \pow(RHO, 690) == \pow(RHO, 688) * \pow(RHO, 2);
    axiom pow_RHO_692: \pow(RHO, 692) == \pow(RHO, 690) * \pow(RHO, 2);
    axiom pow_RHO_694: \pow(RHO, 694) == \pow(RHO, 692) * \pow(RHO, 2);
    axiom pow_RHO_696: \pow(RHO, 696) == \pow(RHO, 694) * \pow(RHO, 2);
    axiom pow_RHO_698: \pow(RHO, 698) == \pow(RHO, 696) * \pow(RHO, 2);
    axiom pow_RHO_700: \pow(RHO, 700) == \pow(RHO, 698) * \pow(RHO, 2);
    axiom pow_RHO_702: \pow(RHO, 702) == \pow(RHO, 700) * \pow(RHO, 2);
    axiom pow_RHO_704: \pow(RHO, 704) == \pow(RHO, 702) * \pow(RHO, 2);
    axiom pow_RHO_706: \pow(RHO, 706) == \pow(RHO, 704) * \pow(RHO, 2);
    axiom pow_RHO_708: \pow(RHO, 708) == \pow(RHO, 706) * \pow(RHO, 2);
    axiom pow_RHO_710: \pow(RHO, 710) == \pow(RHO, 708) * \pow(RHO, 2);
    axiom pow_RHO_712: \pow(RHO, 712) == \pow(RHO, 710) * \pow(RHO, 2);
    axiom pow_RHO_714: \pow(RHO, 714) == \pow(RHO, 712) * \pow(RHO, 2);
    axiom pow_RHO_716: \pow(RHO, 716) == \pow(RHO, 714) * \pow(RHO, 2);
    axiom pow_RHO_718: \pow(RHO, 718) == \pow(RHO, 716) * \pow(RHO, 2);
    axiom pow_RHO_720: \pow(RHO, 720) == \pow(RHO, 718) * \pow(RHO, 2);
    axiom pow_RHO_722: \pow(RHO, 722) == \pow(RHO, 720) * \pow(RHO, 2);
    axiom pow_RHO_724: \pow(RHO, 724) == \pow(RHO, 722) * \pow(RHO, 2);
    axiom pow_RHO_726: \pow(RHO, 726) == \pow(RHO, 724) * \pow(RHO, 2);
    axiom pow_RHO_728: \pow(RHO, 728) == \pow(RHO, 726) * \pow(RHO, 2);
    axiom pow_RHO_730: \pow(RHO, 730) == \pow(RHO, 728) * \pow(RHO, 2);
    axiom pow_RHO_732: \pow(RHO, 732) == \pow(RHO, 730) * \pow(RHO, 2);
    axiom pow_RHO_734: \pow(RHO, 734) == \pow(RHO, 732) * \pow(RHO, 2);
    axiom pow_RHO_736: \pow(RHO, 736) == \pow(RHO, 734) * \pow(RHO, 2);
    axiom pow_RHO_738: \pow(RHO, 738) == \pow(RHO, 736) * \pow(RHO, 2);
    axiom pow_RHO_740: \pow(RHO, 740) == \pow(RHO, 738) * \pow(RHO, 2);
    axiom pow_RHO_742: \pow(RHO, 742) == \pow(RHO, 740) * \pow(RHO, 2);
    axiom pow_RHO_744: \pow(RHO, 744) == \pow(RHO, 742) * \pow(RHO, 2);
    axiom pow_RHO_746: \pow(RHO, 746) == \pow(RHO, 744) * \pow(RHO, 2);
    axiom pow_RHO_748: \pow(RHO, 748) == \pow(RHO, 746) * \pow(RHO, 2);
    axiom pow_RHO_750: \pow(RHO, 750) == \pow(RHO, 748) * \pow(RHO, 2);
    axiom pow_RHO_752: \pow(RHO, 752) == \pow(RHO, 750) * \pow(RHO, 2);
    axiom pow_RHO_754: \pow(RHO, 754) == \pow(RHO, 752) * \pow(RHO, 2);
    axiom pow_RHO_756: \pow(RHO, 756) == \pow(RHO, 754) * \pow(RHO, 2);
    axiom pow_RHO_758: \pow(RHO, 758) == \pow(RHO, 756) * \pow(RHO, 2);
    axiom pow_RHO_760: \pow(RHO, 760) == \pow(RHO, 758) * \pow(RHO, 2);
    axiom pow_RHO_762: \pow(RHO, 762) == \pow(RHO, 760) * \pow(RHO, 2);
    axiom pow_RHO_764: \pow(RHO, 764) == \pow(RHO, 762) * \pow(RHO, 2);
    axiom pow_RHO_766: \pow(RHO, 766) == \pow(RHO, 764) * \pow(RHO, 2);
    axiom pow_RHO_768: \pow(RHO, 768) == \pow(RHO, 766) * \pow(RHO, 2);
    axiom pow_RHO_770: \pow(RHO, 770) == \pow(RHO, 768) * \pow(RHO, 2);
    axiom pow_RHO_772: \pow(RHO, 772) == \pow(RHO, 770) * \pow(RHO, 2);
    axiom pow_RHO_774: \pow(RHO, 774) == \pow(RHO, 772) * \pow(RHO, 2);
    axiom pow_RHO_776: \pow(RHO, 776) == \pow(RHO, 774) * \pow(RHO, 2);
    axiom pow_RHO_778: \pow(RHO, 778) == \pow(RHO, 776) * \pow(RHO, 2);
    axiom pow_RHO_780: \pow(RHO, 780) == \pow(RHO, 778) * \pow(RHO, 2);
    axiom pow_RHO_782: \pow(RHO, 782) == \pow(RHO, 780) * \pow(RHO, 2);
    axiom pow_RHO_784: \pow(RHO, 784) == \pow(RHO, 782) * \pow(RHO, 2);
    axiom pow_RHO_786: \pow(RHO, 786) == \pow(RHO, 784) * \pow(RHO, 2);
    axiom pow_RHO_788: \pow(RHO, 788) == \pow(RHO, 786) * \pow(RHO, 2);
    axiom pow_RHO_790: \pow(RHO, 790) == \pow(RHO, 788) * \pow(RHO, 2);
    axiom pow_RHO_792: \pow(RHO, 792) == \pow(RHO, 790) * \pow(RHO, 2);
    axiom pow_RHO_794: \pow(RHO, 794) == \pow(RHO, 792) * \pow(RHO, 2);
    axiom pow_RHO_796: \pow(RHO, 796) == \pow(RHO, 794) * \pow(RHO, 2);
    axiom pow_RHO_798: \pow(RHO, 798) == \pow(RHO, 796) * \pow(RHO, 2);
    axiom pow_RHO_800: \pow(RHO, 800) == \pow(RHO, 798) * \pow(RHO, 2);
    axiom pow_RHO_802: \pow(RHO, 802) == \pow(RHO, 800) * \pow(RHO, 2);
    axiom pow_RHO_804: \pow(RHO, 804) == \pow(RHO, 802) * \pow(RHO, 2);
    axiom pow_RHO_806: \pow(RHO, 806) == \pow(RHO, 804) * \pow(RHO, 2);
    axiom pow_RHO_808: \pow(RHO, 808) == \pow(RHO, 806) * \pow(RHO, 2);
    axiom pow_RHO_810: \pow(RHO, 810) == \pow(RHO, 808) * \pow(RHO, 2);
}
*/

/*@ lemma N_IT_sufficient:
    \pow(RHO, N_IT) * mu_max
    + SQRTN * EPS_FP * (1 - \pow(RHO, N_IT)) / (1 - RHO)
    <= TOL;
*/

typedef struct { double x1; double x2; double x3; double x4; double x5; double x6; double x7; double x8; double x9; double x10; double x11; double x12; double x13; double x14; double x15; double x16; double x17; double x18; double x19; double x20; double x21; } vec21;

/*@
    logic real step1(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15, real e16, real e17, real e18, real e19, real e20, real e21)
        = e1 - ALPHA*(Q_1_1*e1 + Q_1_2*e2 + Q_1_3*e3 + Q_1_4*e4 + Q_1_5*e5 + Q_1_6*e6 + Q_1_7*e7 + Q_1_8*e8 + Q_1_9*e9 + Q_1_10*e10 + Q_1_11*e11 + Q_1_12*e12 + Q_1_13*e13 + Q_1_14*e14 + Q_1_15*e15 + Q_1_16*e16 + Q_1_17*e17 + Q_1_18*e18 + Q_1_19*e19 + Q_1_20*e20 + Q_1_21*e21);
    logic real step2(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15, real e16, real e17, real e18, real e19, real e20, real e21)
        = e2 - ALPHA*(Q_1_2*e1 + Q_2_2*e2 + Q_2_3*e3 + Q_2_4*e4 + Q_2_5*e5 + Q_2_6*e6 + Q_2_7*e7 + Q_2_8*e8 + Q_2_9*e9 + Q_2_10*e10 + Q_2_11*e11 + Q_2_12*e12 + Q_2_13*e13 + Q_2_14*e14 + Q_2_15*e15 + Q_2_16*e16 + Q_2_17*e17 + Q_2_18*e18 + Q_2_19*e19 + Q_2_20*e20 + Q_2_21*e21);
    logic real step3(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15, real e16, real e17, real e18, real e19, real e20, real e21)
        = e3 - ALPHA*(Q_1_3*e1 + Q_2_3*e2 + Q_3_3*e3 + Q_3_4*e4 + Q_3_5*e5 + Q_3_6*e6 + Q_3_7*e7 + Q_3_8*e8 + Q_3_9*e9 + Q_3_10*e10 + Q_3_11*e11 + Q_3_12*e12 + Q_3_13*e13 + Q_3_14*e14 + Q_3_15*e15 + Q_3_16*e16 + Q_3_17*e17 + Q_3_18*e18 + Q_3_19*e19 + Q_3_20*e20 + Q_3_21*e21);
    logic real step4(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15, real e16, real e17, real e18, real e19, real e20, real e21)
        = e4 - ALPHA*(Q_1_4*e1 + Q_2_4*e2 + Q_3_4*e3 + Q_4_4*e4 + Q_4_5*e5 + Q_4_6*e6 + Q_4_7*e7 + Q_4_8*e8 + Q_4_9*e9 + Q_4_10*e10 + Q_4_11*e11 + Q_4_12*e12 + Q_4_13*e13 + Q_4_14*e14 + Q_4_15*e15 + Q_4_16*e16 + Q_4_17*e17 + Q_4_18*e18 + Q_4_19*e19 + Q_4_20*e20 + Q_4_21*e21);
    logic real step5(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15, real e16, real e17, real e18, real e19, real e20, real e21)
        = e5 - ALPHA*(Q_1_5*e1 + Q_2_5*e2 + Q_3_5*e3 + Q_4_5*e4 + Q_5_5*e5 + Q_5_6*e6 + Q_5_7*e7 + Q_5_8*e8 + Q_5_9*e9 + Q_5_10*e10 + Q_5_11*e11 + Q_5_12*e12 + Q_5_13*e13 + Q_5_14*e14 + Q_5_15*e15 + Q_5_16*e16 + Q_5_17*e17 + Q_5_18*e18 + Q_5_19*e19 + Q_5_20*e20 + Q_5_21*e21);
    logic real step6(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15, real e16, real e17, real e18, real e19, real e20, real e21)
        = e6 - ALPHA*(Q_1_6*e1 + Q_2_6*e2 + Q_3_6*e3 + Q_4_6*e4 + Q_5_6*e5 + Q_6_6*e6 + Q_6_7*e7 + Q_6_8*e8 + Q_6_9*e9 + Q_6_10*e10 + Q_6_11*e11 + Q_6_12*e12 + Q_6_13*e13 + Q_6_14*e14 + Q_6_15*e15 + Q_6_16*e16 + Q_6_17*e17 + Q_6_18*e18 + Q_6_19*e19 + Q_6_20*e20 + Q_6_21*e21);
    logic real step7(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15, real e16, real e17, real e18, real e19, real e20, real e21)
        = e7 - ALPHA*(Q_1_7*e1 + Q_2_7*e2 + Q_3_7*e3 + Q_4_7*e4 + Q_5_7*e5 + Q_6_7*e6 + Q_7_7*e7 + Q_7_8*e8 + Q_7_9*e9 + Q_7_10*e10 + Q_7_11*e11 + Q_7_12*e12 + Q_7_13*e13 + Q_7_14*e14 + Q_7_15*e15 + Q_7_16*e16 + Q_7_17*e17 + Q_7_18*e18 + Q_7_19*e19 + Q_7_20*e20 + Q_7_21*e21);
    logic real step8(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15, real e16, real e17, real e18, real e19, real e20, real e21)
        = e8 - ALPHA*(Q_1_8*e1 + Q_2_8*e2 + Q_3_8*e3 + Q_4_8*e4 + Q_5_8*e5 + Q_6_8*e6 + Q_7_8*e7 + Q_8_8*e8 + Q_8_9*e9 + Q_8_10*e10 + Q_8_11*e11 + Q_8_12*e12 + Q_8_13*e13 + Q_8_14*e14 + Q_8_15*e15 + Q_8_16*e16 + Q_8_17*e17 + Q_8_18*e18 + Q_8_19*e19 + Q_8_20*e20 + Q_8_21*e21);
    logic real step9(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15, real e16, real e17, real e18, real e19, real e20, real e21)
        = e9 - ALPHA*(Q_1_9*e1 + Q_2_9*e2 + Q_3_9*e3 + Q_4_9*e4 + Q_5_9*e5 + Q_6_9*e6 + Q_7_9*e7 + Q_8_9*e8 + Q_9_9*e9 + Q_9_10*e10 + Q_9_11*e11 + Q_9_12*e12 + Q_9_13*e13 + Q_9_14*e14 + Q_9_15*e15 + Q_9_16*e16 + Q_9_17*e17 + Q_9_18*e18 + Q_9_19*e19 + Q_9_20*e20 + Q_9_21*e21);
    logic real step10(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15, real e16, real e17, real e18, real e19, real e20, real e21)
        = e10 - ALPHA*(Q_1_10*e1 + Q_2_10*e2 + Q_3_10*e3 + Q_4_10*e4 + Q_5_10*e5 + Q_6_10*e6 + Q_7_10*e7 + Q_8_10*e8 + Q_9_10*e9 + Q_10_10*e10 + Q_10_11*e11 + Q_10_12*e12 + Q_10_13*e13 + Q_10_14*e14 + Q_10_15*e15 + Q_10_16*e16 + Q_10_17*e17 + Q_10_18*e18 + Q_10_19*e19 + Q_10_20*e20 + Q_10_21*e21);
    logic real step11(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15, real e16, real e17, real e18, real e19, real e20, real e21)
        = e11 - ALPHA*(Q_1_11*e1 + Q_2_11*e2 + Q_3_11*e3 + Q_4_11*e4 + Q_5_11*e5 + Q_6_11*e6 + Q_7_11*e7 + Q_8_11*e8 + Q_9_11*e9 + Q_10_11*e10 + Q_11_11*e11 + Q_11_12*e12 + Q_11_13*e13 + Q_11_14*e14 + Q_11_15*e15 + Q_11_16*e16 + Q_11_17*e17 + Q_11_18*e18 + Q_11_19*e19 + Q_11_20*e20 + Q_11_21*e21);
    logic real step12(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15, real e16, real e17, real e18, real e19, real e20, real e21)
        = e12 - ALPHA*(Q_1_12*e1 + Q_2_12*e2 + Q_3_12*e3 + Q_4_12*e4 + Q_5_12*e5 + Q_6_12*e6 + Q_7_12*e7 + Q_8_12*e8 + Q_9_12*e9 + Q_10_12*e10 + Q_11_12*e11 + Q_12_12*e12 + Q_12_13*e13 + Q_12_14*e14 + Q_12_15*e15 + Q_12_16*e16 + Q_12_17*e17 + Q_12_18*e18 + Q_12_19*e19 + Q_12_20*e20 + Q_12_21*e21);
    logic real step13(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15, real e16, real e17, real e18, real e19, real e20, real e21)
        = e13 - ALPHA*(Q_1_13*e1 + Q_2_13*e2 + Q_3_13*e3 + Q_4_13*e4 + Q_5_13*e5 + Q_6_13*e6 + Q_7_13*e7 + Q_8_13*e8 + Q_9_13*e9 + Q_10_13*e10 + Q_11_13*e11 + Q_12_13*e12 + Q_13_13*e13 + Q_13_14*e14 + Q_13_15*e15 + Q_13_16*e16 + Q_13_17*e17 + Q_13_18*e18 + Q_13_19*e19 + Q_13_20*e20 + Q_13_21*e21);
    logic real step14(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15, real e16, real e17, real e18, real e19, real e20, real e21)
        = e14 - ALPHA*(Q_1_14*e1 + Q_2_14*e2 + Q_3_14*e3 + Q_4_14*e4 + Q_5_14*e5 + Q_6_14*e6 + Q_7_14*e7 + Q_8_14*e8 + Q_9_14*e9 + Q_10_14*e10 + Q_11_14*e11 + Q_12_14*e12 + Q_13_14*e13 + Q_14_14*e14 + Q_14_15*e15 + Q_14_16*e16 + Q_14_17*e17 + Q_14_18*e18 + Q_14_19*e19 + Q_14_20*e20 + Q_14_21*e21);
    logic real step15(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15, real e16, real e17, real e18, real e19, real e20, real e21)
        = e15 - ALPHA*(Q_1_15*e1 + Q_2_15*e2 + Q_3_15*e3 + Q_4_15*e4 + Q_5_15*e5 + Q_6_15*e6 + Q_7_15*e7 + Q_8_15*e8 + Q_9_15*e9 + Q_10_15*e10 + Q_11_15*e11 + Q_12_15*e12 + Q_13_15*e13 + Q_14_15*e14 + Q_15_15*e15 + Q_15_16*e16 + Q_15_17*e17 + Q_15_18*e18 + Q_15_19*e19 + Q_15_20*e20 + Q_15_21*e21);
    logic real step16(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15, real e16, real e17, real e18, real e19, real e20, real e21)
        = e16 - ALPHA*(Q_1_16*e1 + Q_2_16*e2 + Q_3_16*e3 + Q_4_16*e4 + Q_5_16*e5 + Q_6_16*e6 + Q_7_16*e7 + Q_8_16*e8 + Q_9_16*e9 + Q_10_16*e10 + Q_11_16*e11 + Q_12_16*e12 + Q_13_16*e13 + Q_14_16*e14 + Q_15_16*e15 + Q_16_16*e16 + Q_16_17*e17 + Q_16_18*e18 + Q_16_19*e19 + Q_16_20*e20 + Q_16_21*e21);
    logic real step17(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15, real e16, real e17, real e18, real e19, real e20, real e21)
        = e17 - ALPHA*(Q_1_17*e1 + Q_2_17*e2 + Q_3_17*e3 + Q_4_17*e4 + Q_5_17*e5 + Q_6_17*e6 + Q_7_17*e7 + Q_8_17*e8 + Q_9_17*e9 + Q_10_17*e10 + Q_11_17*e11 + Q_12_17*e12 + Q_13_17*e13 + Q_14_17*e14 + Q_15_17*e15 + Q_16_17*e16 + Q_17_17*e17 + Q_17_18*e18 + Q_17_19*e19 + Q_17_20*e20 + Q_17_21*e21);
    logic real step18(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15, real e16, real e17, real e18, real e19, real e20, real e21)
        = e18 - ALPHA*(Q_1_18*e1 + Q_2_18*e2 + Q_3_18*e3 + Q_4_18*e4 + Q_5_18*e5 + Q_6_18*e6 + Q_7_18*e7 + Q_8_18*e8 + Q_9_18*e9 + Q_10_18*e10 + Q_11_18*e11 + Q_12_18*e12 + Q_13_18*e13 + Q_14_18*e14 + Q_15_18*e15 + Q_16_18*e16 + Q_17_18*e17 + Q_18_18*e18 + Q_18_19*e19 + Q_18_20*e20 + Q_18_21*e21);
    logic real step19(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15, real e16, real e17, real e18, real e19, real e20, real e21)
        = e19 - ALPHA*(Q_1_19*e1 + Q_2_19*e2 + Q_3_19*e3 + Q_4_19*e4 + Q_5_19*e5 + Q_6_19*e6 + Q_7_19*e7 + Q_8_19*e8 + Q_9_19*e9 + Q_10_19*e10 + Q_11_19*e11 + Q_12_19*e12 + Q_13_19*e13 + Q_14_19*e14 + Q_15_19*e15 + Q_16_19*e16 + Q_17_19*e17 + Q_18_19*e18 + Q_19_19*e19 + Q_19_20*e20 + Q_19_21*e21);
    logic real step20(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15, real e16, real e17, real e18, real e19, real e20, real e21)
        = e20 - ALPHA*(Q_1_20*e1 + Q_2_20*e2 + Q_3_20*e3 + Q_4_20*e4 + Q_5_20*e5 + Q_6_20*e6 + Q_7_20*e7 + Q_8_20*e8 + Q_9_20*e9 + Q_10_20*e10 + Q_11_20*e11 + Q_12_20*e12 + Q_13_20*e13 + Q_14_20*e14 + Q_15_20*e15 + Q_16_20*e16 + Q_17_20*e17 + Q_18_20*e18 + Q_19_20*e19 + Q_20_20*e20 + Q_20_21*e21);
    logic real step21(real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15, real e16, real e17, real e18, real e19, real e20, real e21)
        = e21 - ALPHA*(Q_1_21*e1 + Q_2_21*e2 + Q_3_21*e3 + Q_4_21*e4 + Q_5_21*e5 + Q_6_21*e6 + Q_7_21*e7 + Q_8_21*e8 + Q_9_21*e9 + Q_10_21*e10 + Q_11_21*e11 + Q_12_21*e12 + Q_13_21*e13 + Q_14_21*e14 + Q_15_21*e15 + Q_16_21*e16 + Q_17_21*e17 + Q_18_21*e18 + Q_19_21*e19 + Q_20_21*e20 + Q_21_21*e21);
*/

/*@ axiomatic CoupledGDContraction {
  lemma one_step_contraction_norm:
    \forall real e1, real e2, real e3, real e4, real e5, real e6, real e7, real e8, real e9, real e10, real e11, real e12, real e13, real e14, real e15, real e16, real e17, real e18, real e19, real e20, real e21;
      norm(step1(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15, e16, e17, e18, e19, e20, e21), step2(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15, e16, e17, e18, e19, e20, e21), step3(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15, e16, e17, e18, e19, e20, e21), step4(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15, e16, e17, e18, e19, e20, e21), step5(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15, e16, e17, e18, e19, e20, e21), step6(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15, e16, e17, e18, e19, e20, e21), step7(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15, e16, e17, e18, e19, e20, e21), step8(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15, e16, e17, e18, e19, e20, e21), step9(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15, e16, e17, e18, e19, e20, e21), step10(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15, e16, e17, e18, e19, e20, e21), step11(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15, e16, e17, e18, e19, e20, e21), step12(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15, e16, e17, e18, e19, e20, e21), step13(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15, e16, e17, e18, e19, e20, e21), step14(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15, e16, e17, e18, e19, e20, e21), step15(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15, e16, e17, e18, e19, e20, e21), step16(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15, e16, e17, e18, e19, e20, e21), step17(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15, e16, e17, e18, e19, e20, e21), step18(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15, e16, e17, e18, e19, e20, e21), step19(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15, e16, e17, e18, e19, e20, e21), step20(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15, e16, e17, e18, e19, e20, e21), step21(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15, e16, e17, e18, e19, e20, e21))
        <= RHO * norm(e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15, e16, e17, e18, e19, e20, e21);
}
*/

/*@
  requires mu >= 0.0;
  requires 0 <= N_IT;
  requires mu <= mu_max;
  requires Q_1_1*x1_opt + Q_1_2*x2_opt + Q_1_3*x3_opt + Q_1_4*x4_opt + Q_1_5*x5_opt + Q_1_6*x6_opt + Q_1_7*x7_opt + Q_1_8*x8_opt + Q_1_9*x9_opt + Q_1_10*x10_opt + Q_1_11*x11_opt + Q_1_12*x12_opt + Q_1_13*x13_opt + Q_1_14*x14_opt + Q_1_15*x15_opt + Q_1_16*x16_opt + Q_1_17*x17_opt + Q_1_18*x18_opt + Q_1_19*x19_opt + Q_1_20*x20_opt + Q_1_21*x21_opt + P1 == 0.0;
  requires Q_1_2*x1_opt + Q_2_2*x2_opt + Q_2_3*x3_opt + Q_2_4*x4_opt + Q_2_5*x5_opt + Q_2_6*x6_opt + Q_2_7*x7_opt + Q_2_8*x8_opt + Q_2_9*x9_opt + Q_2_10*x10_opt + Q_2_11*x11_opt + Q_2_12*x12_opt + Q_2_13*x13_opt + Q_2_14*x14_opt + Q_2_15*x15_opt + Q_2_16*x16_opt + Q_2_17*x17_opt + Q_2_18*x18_opt + Q_2_19*x19_opt + Q_2_20*x20_opt + Q_2_21*x21_opt + P2 == 0.0;
  requires Q_1_3*x1_opt + Q_2_3*x2_opt + Q_3_3*x3_opt + Q_3_4*x4_opt + Q_3_5*x5_opt + Q_3_6*x6_opt + Q_3_7*x7_opt + Q_3_8*x8_opt + Q_3_9*x9_opt + Q_3_10*x10_opt + Q_3_11*x11_opt + Q_3_12*x12_opt + Q_3_13*x13_opt + Q_3_14*x14_opt + Q_3_15*x15_opt + Q_3_16*x16_opt + Q_3_17*x17_opt + Q_3_18*x18_opt + Q_3_19*x19_opt + Q_3_20*x20_opt + Q_3_21*x21_opt + P3 == 0.0;
  requires Q_1_4*x1_opt + Q_2_4*x2_opt + Q_3_4*x3_opt + Q_4_4*x4_opt + Q_4_5*x5_opt + Q_4_6*x6_opt + Q_4_7*x7_opt + Q_4_8*x8_opt + Q_4_9*x9_opt + Q_4_10*x10_opt + Q_4_11*x11_opt + Q_4_12*x12_opt + Q_4_13*x13_opt + Q_4_14*x14_opt + Q_4_15*x15_opt + Q_4_16*x16_opt + Q_4_17*x17_opt + Q_4_18*x18_opt + Q_4_19*x19_opt + Q_4_20*x20_opt + Q_4_21*x21_opt + P4 == 0.0;
  requires Q_1_5*x1_opt + Q_2_5*x2_opt + Q_3_5*x3_opt + Q_4_5*x4_opt + Q_5_5*x5_opt + Q_5_6*x6_opt + Q_5_7*x7_opt + Q_5_8*x8_opt + Q_5_9*x9_opt + Q_5_10*x10_opt + Q_5_11*x11_opt + Q_5_12*x12_opt + Q_5_13*x13_opt + Q_5_14*x14_opt + Q_5_15*x15_opt + Q_5_16*x16_opt + Q_5_17*x17_opt + Q_5_18*x18_opt + Q_5_19*x19_opt + Q_5_20*x20_opt + Q_5_21*x21_opt + P5 == 0.0;
  requires Q_1_6*x1_opt + Q_2_6*x2_opt + Q_3_6*x3_opt + Q_4_6*x4_opt + Q_5_6*x5_opt + Q_6_6*x6_opt + Q_6_7*x7_opt + Q_6_8*x8_opt + Q_6_9*x9_opt + Q_6_10*x10_opt + Q_6_11*x11_opt + Q_6_12*x12_opt + Q_6_13*x13_opt + Q_6_14*x14_opt + Q_6_15*x15_opt + Q_6_16*x16_opt + Q_6_17*x17_opt + Q_6_18*x18_opt + Q_6_19*x19_opt + Q_6_20*x20_opt + Q_6_21*x21_opt + P6 == 0.0;
  requires Q_1_7*x1_opt + Q_2_7*x2_opt + Q_3_7*x3_opt + Q_4_7*x4_opt + Q_5_7*x5_opt + Q_6_7*x6_opt + Q_7_7*x7_opt + Q_7_8*x8_opt + Q_7_9*x9_opt + Q_7_10*x10_opt + Q_7_11*x11_opt + Q_7_12*x12_opt + Q_7_13*x13_opt + Q_7_14*x14_opt + Q_7_15*x15_opt + Q_7_16*x16_opt + Q_7_17*x17_opt + Q_7_18*x18_opt + Q_7_19*x19_opt + Q_7_20*x20_opt + Q_7_21*x21_opt + P7 == 0.0;
  requires Q_1_8*x1_opt + Q_2_8*x2_opt + Q_3_8*x3_opt + Q_4_8*x4_opt + Q_5_8*x5_opt + Q_6_8*x6_opt + Q_7_8*x7_opt + Q_8_8*x8_opt + Q_8_9*x9_opt + Q_8_10*x10_opt + Q_8_11*x11_opt + Q_8_12*x12_opt + Q_8_13*x13_opt + Q_8_14*x14_opt + Q_8_15*x15_opt + Q_8_16*x16_opt + Q_8_17*x17_opt + Q_8_18*x18_opt + Q_8_19*x19_opt + Q_8_20*x20_opt + Q_8_21*x21_opt + P8 == 0.0;
  requires Q_1_9*x1_opt + Q_2_9*x2_opt + Q_3_9*x3_opt + Q_4_9*x4_opt + Q_5_9*x5_opt + Q_6_9*x6_opt + Q_7_9*x7_opt + Q_8_9*x8_opt + Q_9_9*x9_opt + Q_9_10*x10_opt + Q_9_11*x11_opt + Q_9_12*x12_opt + Q_9_13*x13_opt + Q_9_14*x14_opt + Q_9_15*x15_opt + Q_9_16*x16_opt + Q_9_17*x17_opt + Q_9_18*x18_opt + Q_9_19*x19_opt + Q_9_20*x20_opt + Q_9_21*x21_opt + P9 == 0.0;
  requires Q_1_10*x1_opt + Q_2_10*x2_opt + Q_3_10*x3_opt + Q_4_10*x4_opt + Q_5_10*x5_opt + Q_6_10*x6_opt + Q_7_10*x7_opt + Q_8_10*x8_opt + Q_9_10*x9_opt + Q_10_10*x10_opt + Q_10_11*x11_opt + Q_10_12*x12_opt + Q_10_13*x13_opt + Q_10_14*x14_opt + Q_10_15*x15_opt + Q_10_16*x16_opt + Q_10_17*x17_opt + Q_10_18*x18_opt + Q_10_19*x19_opt + Q_10_20*x20_opt + Q_10_21*x21_opt + P10 == 0.0;
  requires Q_1_11*x1_opt + Q_2_11*x2_opt + Q_3_11*x3_opt + Q_4_11*x4_opt + Q_5_11*x5_opt + Q_6_11*x6_opt + Q_7_11*x7_opt + Q_8_11*x8_opt + Q_9_11*x9_opt + Q_10_11*x10_opt + Q_11_11*x11_opt + Q_11_12*x12_opt + Q_11_13*x13_opt + Q_11_14*x14_opt + Q_11_15*x15_opt + Q_11_16*x16_opt + Q_11_17*x17_opt + Q_11_18*x18_opt + Q_11_19*x19_opt + Q_11_20*x20_opt + Q_11_21*x21_opt + P11 == 0.0;
  requires Q_1_12*x1_opt + Q_2_12*x2_opt + Q_3_12*x3_opt + Q_4_12*x4_opt + Q_5_12*x5_opt + Q_6_12*x6_opt + Q_7_12*x7_opt + Q_8_12*x8_opt + Q_9_12*x9_opt + Q_10_12*x10_opt + Q_11_12*x11_opt + Q_12_12*x12_opt + Q_12_13*x13_opt + Q_12_14*x14_opt + Q_12_15*x15_opt + Q_12_16*x16_opt + Q_12_17*x17_opt + Q_12_18*x18_opt + Q_12_19*x19_opt + Q_12_20*x20_opt + Q_12_21*x21_opt + P12 == 0.0;
  requires Q_1_13*x1_opt + Q_2_13*x2_opt + Q_3_13*x3_opt + Q_4_13*x4_opt + Q_5_13*x5_opt + Q_6_13*x6_opt + Q_7_13*x7_opt + Q_8_13*x8_opt + Q_9_13*x9_opt + Q_10_13*x10_opt + Q_11_13*x11_opt + Q_12_13*x12_opt + Q_13_13*x13_opt + Q_13_14*x14_opt + Q_13_15*x15_opt + Q_13_16*x16_opt + Q_13_17*x17_opt + Q_13_18*x18_opt + Q_13_19*x19_opt + Q_13_20*x20_opt + Q_13_21*x21_opt + P13 == 0.0;
  requires Q_1_14*x1_opt + Q_2_14*x2_opt + Q_3_14*x3_opt + Q_4_14*x4_opt + Q_5_14*x5_opt + Q_6_14*x6_opt + Q_7_14*x7_opt + Q_8_14*x8_opt + Q_9_14*x9_opt + Q_10_14*x10_opt + Q_11_14*x11_opt + Q_12_14*x12_opt + Q_13_14*x13_opt + Q_14_14*x14_opt + Q_14_15*x15_opt + Q_14_16*x16_opt + Q_14_17*x17_opt + Q_14_18*x18_opt + Q_14_19*x19_opt + Q_14_20*x20_opt + Q_14_21*x21_opt + P14 == 0.0;
  requires Q_1_15*x1_opt + Q_2_15*x2_opt + Q_3_15*x3_opt + Q_4_15*x4_opt + Q_5_15*x5_opt + Q_6_15*x6_opt + Q_7_15*x7_opt + Q_8_15*x8_opt + Q_9_15*x9_opt + Q_10_15*x10_opt + Q_11_15*x11_opt + Q_12_15*x12_opt + Q_13_15*x13_opt + Q_14_15*x14_opt + Q_15_15*x15_opt + Q_15_16*x16_opt + Q_15_17*x17_opt + Q_15_18*x18_opt + Q_15_19*x19_opt + Q_15_20*x20_opt + Q_15_21*x21_opt + P15 == 0.0;
  requires Q_1_16*x1_opt + Q_2_16*x2_opt + Q_3_16*x3_opt + Q_4_16*x4_opt + Q_5_16*x5_opt + Q_6_16*x6_opt + Q_7_16*x7_opt + Q_8_16*x8_opt + Q_9_16*x9_opt + Q_10_16*x10_opt + Q_11_16*x11_opt + Q_12_16*x12_opt + Q_13_16*x13_opt + Q_14_16*x14_opt + Q_15_16*x15_opt + Q_16_16*x16_opt + Q_16_17*x17_opt + Q_16_18*x18_opt + Q_16_19*x19_opt + Q_16_20*x20_opt + Q_16_21*x21_opt + P16 == 0.0;
  requires Q_1_17*x1_opt + Q_2_17*x2_opt + Q_3_17*x3_opt + Q_4_17*x4_opt + Q_5_17*x5_opt + Q_6_17*x6_opt + Q_7_17*x7_opt + Q_8_17*x8_opt + Q_9_17*x9_opt + Q_10_17*x10_opt + Q_11_17*x11_opt + Q_12_17*x12_opt + Q_13_17*x13_opt + Q_14_17*x14_opt + Q_15_17*x15_opt + Q_16_17*x16_opt + Q_17_17*x17_opt + Q_17_18*x18_opt + Q_17_19*x19_opt + Q_17_20*x20_opt + Q_17_21*x21_opt + P17 == 0.0;
  requires Q_1_18*x1_opt + Q_2_18*x2_opt + Q_3_18*x3_opt + Q_4_18*x4_opt + Q_5_18*x5_opt + Q_6_18*x6_opt + Q_7_18*x7_opt + Q_8_18*x8_opt + Q_9_18*x9_opt + Q_10_18*x10_opt + Q_11_18*x11_opt + Q_12_18*x12_opt + Q_13_18*x13_opt + Q_14_18*x14_opt + Q_15_18*x15_opt + Q_16_18*x16_opt + Q_17_18*x17_opt + Q_18_18*x18_opt + Q_18_19*x19_opt + Q_18_20*x20_opt + Q_18_21*x21_opt + P18 == 0.0;
  requires Q_1_19*x1_opt + Q_2_19*x2_opt + Q_3_19*x3_opt + Q_4_19*x4_opt + Q_5_19*x5_opt + Q_6_19*x6_opt + Q_7_19*x7_opt + Q_8_19*x8_opt + Q_9_19*x9_opt + Q_10_19*x10_opt + Q_11_19*x11_opt + Q_12_19*x12_opt + Q_13_19*x13_opt + Q_14_19*x14_opt + Q_15_19*x15_opt + Q_16_19*x16_opt + Q_17_19*x17_opt + Q_18_19*x18_opt + Q_19_19*x19_opt + Q_19_20*x20_opt + Q_19_21*x21_opt + P19 == 0.0;
  requires Q_1_20*x1_opt + Q_2_20*x2_opt + Q_3_20*x3_opt + Q_4_20*x4_opt + Q_5_20*x5_opt + Q_6_20*x6_opt + Q_7_20*x7_opt + Q_8_20*x8_opt + Q_9_20*x9_opt + Q_10_20*x10_opt + Q_11_20*x11_opt + Q_12_20*x12_opt + Q_13_20*x13_opt + Q_14_20*x14_opt + Q_15_20*x15_opt + Q_16_20*x16_opt + Q_17_20*x17_opt + Q_18_20*x18_opt + Q_19_20*x19_opt + Q_20_20*x20_opt + Q_20_21*x21_opt + P20 == 0.0;
  requires Q_1_21*x1_opt + Q_2_21*x2_opt + Q_3_21*x3_opt + Q_4_21*x4_opt + Q_5_21*x5_opt + Q_6_21*x6_opt + Q_7_21*x7_opt + Q_8_21*x8_opt + Q_9_21*x9_opt + Q_10_21*x10_opt + Q_11_21*x11_opt + Q_12_21*x12_opt + Q_13_21*x13_opt + Q_14_21*x14_opt + Q_15_21*x15_opt + Q_16_21*x16_opt + Q_17_21*x17_opt + Q_18_21*x18_opt + Q_19_21*x19_opt + Q_20_21*x20_opt + Q_21_21*x21_opt + P21 == 0.0;
  requires norm(x1_init - x1_opt, x2_init - x2_opt, x3_init - x3_opt, x4_init - x4_opt, x5_init - x5_opt, x6_init - x6_opt, x7_init - x7_opt, x8_init - x8_opt, x9_init - x9_opt, x10_init - x10_opt, x11_init - x11_opt, x12_init - x12_opt, x13_init - x13_opt, x14_init - x14_opt, x15_init - x15_opt, x16_init - x16_opt, x17_init - x17_opt, x18_init - x18_opt, x19_init - x19_opt, x20_init - x20_opt, x21_init - x21_opt) <= mu;
  assigns  \nothing;
  ensures norm(\result.x1 - x1_opt, \result.x2 - x2_opt, \result.x3 - x3_opt, \result.x4 - x4_opt, \result.x5 - x5_opt, \result.x6 - x6_opt, \result.x7 - x7_opt, \result.x8 - x8_opt, \result.x9 - x9_opt, \result.x10 - x10_opt, \result.x11 - x11_opt, \result.x12 - x12_opt, \result.x13 - x13_opt, \result.x14 - x14_opt, \result.x15 - x15_opt, \result.x16 - x16_opt, \result.x17 - x17_opt, \result.x18 - x18_opt, \result.x19 - x19_opt, \result.x20 - x20_opt, \result.x21 - x21_opt) <= TOL;
*/
vec21 gradient_descent_21x21(double x1_init, double x2_init, double x3_init, double x4_init, double x5_init, double x6_init, double x7_init, double x8_init, double x9_init, double x10_init, double x11_init, double x12_init, double x13_init, double x14_init, double x15_init, double x16_init, double x17_init, double x18_init, double x19_init, double x20_init, double x21_init,
                          double P1, double P2, double P3, double P4, double P5, double P6, double P7, double P8, double P9, double P10, double P11, double P12, double P13, double P14, double P15, double P16, double P17, double P18, double P19, double P20, double P21,
                          double mu) {
  vec21 out;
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
  double x12 = x12_init, x12_prev = x12_init;
  double x13 = x13_init, x13_prev = x13_init;
  double x14 = x14_init, x14_prev = x14_init;
  double x15 = x15_init, x15_prev = x15_init;
  double x16 = x16_init, x16_prev = x16_init;
  double x17 = x17_init, x17_prev = x17_init;
  double x18 = x18_init, x18_prev = x18_init;
  double x19 = x19_init, x19_prev = x19_init;
  double x20 = x20_init, x20_prev = x20_init;
  double x21 = x21_init, x21_prev = x21_init;
  //@ ghost double B = mu;

  /*@
    loop invariant 0 <= j <= N_IT;
    loop invariant B >= 0;
    loop invariant B == \pow(RHO, j) * mu + SQRTN * EPS_FP * (1 - \pow(RHO, j)) / (1 - RHO);
    loop invariant norm(x1 - x1_opt, x2 - x2_opt, x3 - x3_opt, x4 - x4_opt, x5 - x5_opt, x6 - x6_opt, x7 - x7_opt, x8 - x8_opt, x9 - x9_opt, x10 - x10_opt, x11 - x11_opt, x12 - x12_opt, x13 - x13_opt, x14 - x14_opt, x15 - x15_opt, x16 - x16_opt, x17 - x17_opt, x18 - x18_opt, x19 - x19_opt, x20 - x20_opt, x21 - x21_opt) <= B;
    loop assigns j, x1, x2, x3, x4, x5, x6, x7, x8, x9, x10, x11, x12, x13, x14, x15, x16, x17, x18, x19, x20, x21, x1_prev, x2_prev, x3_prev, x4_prev, x5_prev, x6_prev, x7_prev, x8_prev, x9_prev, x10_prev, x11_prev, x12_prev, x13_prev, x14_prev, x15_prev, x16_prev, x17_prev, x18_prev, x19_prev, x20_prev, x21_prev, B;
    loop variant N_IT - j;
  */
  for (int j = 0; j < N_IT; j++) {
    x1_prev = x1; x2_prev = x2; x3_prev = x3; x4_prev = x4; x5_prev = x5; x6_prev = x6; x7_prev = x7; x8_prev = x8; x9_prev = x9; x10_prev = x10; x11_prev = x11; x12_prev = x12; x13_prev = x13; x14_prev = x14; x15_prev = x15; x16_prev = x16; x17_prev = x17; x18_prev = x18; x19_prev = x19; x20_prev = x20; x21_prev = x21;
    x1 = x1_prev - ALPHA*(Q_1_1*x1_prev + Q_1_2*x2_prev + Q_1_3*x3_prev + Q_1_4*x4_prev + Q_1_5*x5_prev + Q_1_6*x6_prev + Q_1_7*x7_prev + Q_1_8*x8_prev + Q_1_9*x9_prev + Q_1_10*x10_prev + Q_1_11*x11_prev + Q_1_12*x12_prev + Q_1_13*x13_prev + Q_1_14*x14_prev + Q_1_15*x15_prev + Q_1_16*x16_prev + Q_1_17*x17_prev + Q_1_18*x18_prev + Q_1_19*x19_prev + Q_1_20*x20_prev + Q_1_21*x21_prev + P1);
    x2 = x2_prev - ALPHA*(Q_1_2*x1_prev + Q_2_2*x2_prev + Q_2_3*x3_prev + Q_2_4*x4_prev + Q_2_5*x5_prev + Q_2_6*x6_prev + Q_2_7*x7_prev + Q_2_8*x8_prev + Q_2_9*x9_prev + Q_2_10*x10_prev + Q_2_11*x11_prev + Q_2_12*x12_prev + Q_2_13*x13_prev + Q_2_14*x14_prev + Q_2_15*x15_prev + Q_2_16*x16_prev + Q_2_17*x17_prev + Q_2_18*x18_prev + Q_2_19*x19_prev + Q_2_20*x20_prev + Q_2_21*x21_prev + P2);
    x3 = x3_prev - ALPHA*(Q_1_3*x1_prev + Q_2_3*x2_prev + Q_3_3*x3_prev + Q_3_4*x4_prev + Q_3_5*x5_prev + Q_3_6*x6_prev + Q_3_7*x7_prev + Q_3_8*x8_prev + Q_3_9*x9_prev + Q_3_10*x10_prev + Q_3_11*x11_prev + Q_3_12*x12_prev + Q_3_13*x13_prev + Q_3_14*x14_prev + Q_3_15*x15_prev + Q_3_16*x16_prev + Q_3_17*x17_prev + Q_3_18*x18_prev + Q_3_19*x19_prev + Q_3_20*x20_prev + Q_3_21*x21_prev + P3);
    x4 = x4_prev - ALPHA*(Q_1_4*x1_prev + Q_2_4*x2_prev + Q_3_4*x3_prev + Q_4_4*x4_prev + Q_4_5*x5_prev + Q_4_6*x6_prev + Q_4_7*x7_prev + Q_4_8*x8_prev + Q_4_9*x9_prev + Q_4_10*x10_prev + Q_4_11*x11_prev + Q_4_12*x12_prev + Q_4_13*x13_prev + Q_4_14*x14_prev + Q_4_15*x15_prev + Q_4_16*x16_prev + Q_4_17*x17_prev + Q_4_18*x18_prev + Q_4_19*x19_prev + Q_4_20*x20_prev + Q_4_21*x21_prev + P4);
    x5 = x5_prev - ALPHA*(Q_1_5*x1_prev + Q_2_5*x2_prev + Q_3_5*x3_prev + Q_4_5*x4_prev + Q_5_5*x5_prev + Q_5_6*x6_prev + Q_5_7*x7_prev + Q_5_8*x8_prev + Q_5_9*x9_prev + Q_5_10*x10_prev + Q_5_11*x11_prev + Q_5_12*x12_prev + Q_5_13*x13_prev + Q_5_14*x14_prev + Q_5_15*x15_prev + Q_5_16*x16_prev + Q_5_17*x17_prev + Q_5_18*x18_prev + Q_5_19*x19_prev + Q_5_20*x20_prev + Q_5_21*x21_prev + P5);
    x6 = x6_prev - ALPHA*(Q_1_6*x1_prev + Q_2_6*x2_prev + Q_3_6*x3_prev + Q_4_6*x4_prev + Q_5_6*x5_prev + Q_6_6*x6_prev + Q_6_7*x7_prev + Q_6_8*x8_prev + Q_6_9*x9_prev + Q_6_10*x10_prev + Q_6_11*x11_prev + Q_6_12*x12_prev + Q_6_13*x13_prev + Q_6_14*x14_prev + Q_6_15*x15_prev + Q_6_16*x16_prev + Q_6_17*x17_prev + Q_6_18*x18_prev + Q_6_19*x19_prev + Q_6_20*x20_prev + Q_6_21*x21_prev + P6);
    x7 = x7_prev - ALPHA*(Q_1_7*x1_prev + Q_2_7*x2_prev + Q_3_7*x3_prev + Q_4_7*x4_prev + Q_5_7*x5_prev + Q_6_7*x6_prev + Q_7_7*x7_prev + Q_7_8*x8_prev + Q_7_9*x9_prev + Q_7_10*x10_prev + Q_7_11*x11_prev + Q_7_12*x12_prev + Q_7_13*x13_prev + Q_7_14*x14_prev + Q_7_15*x15_prev + Q_7_16*x16_prev + Q_7_17*x17_prev + Q_7_18*x18_prev + Q_7_19*x19_prev + Q_7_20*x20_prev + Q_7_21*x21_prev + P7);
    x8 = x8_prev - ALPHA*(Q_1_8*x1_prev + Q_2_8*x2_prev + Q_3_8*x3_prev + Q_4_8*x4_prev + Q_5_8*x5_prev + Q_6_8*x6_prev + Q_7_8*x7_prev + Q_8_8*x8_prev + Q_8_9*x9_prev + Q_8_10*x10_prev + Q_8_11*x11_prev + Q_8_12*x12_prev + Q_8_13*x13_prev + Q_8_14*x14_prev + Q_8_15*x15_prev + Q_8_16*x16_prev + Q_8_17*x17_prev + Q_8_18*x18_prev + Q_8_19*x19_prev + Q_8_20*x20_prev + Q_8_21*x21_prev + P8);
    x9 = x9_prev - ALPHA*(Q_1_9*x1_prev + Q_2_9*x2_prev + Q_3_9*x3_prev + Q_4_9*x4_prev + Q_5_9*x5_prev + Q_6_9*x6_prev + Q_7_9*x7_prev + Q_8_9*x8_prev + Q_9_9*x9_prev + Q_9_10*x10_prev + Q_9_11*x11_prev + Q_9_12*x12_prev + Q_9_13*x13_prev + Q_9_14*x14_prev + Q_9_15*x15_prev + Q_9_16*x16_prev + Q_9_17*x17_prev + Q_9_18*x18_prev + Q_9_19*x19_prev + Q_9_20*x20_prev + Q_9_21*x21_prev + P9);
    x10 = x10_prev - ALPHA*(Q_1_10*x1_prev + Q_2_10*x2_prev + Q_3_10*x3_prev + Q_4_10*x4_prev + Q_5_10*x5_prev + Q_6_10*x6_prev + Q_7_10*x7_prev + Q_8_10*x8_prev + Q_9_10*x9_prev + Q_10_10*x10_prev + Q_10_11*x11_prev + Q_10_12*x12_prev + Q_10_13*x13_prev + Q_10_14*x14_prev + Q_10_15*x15_prev + Q_10_16*x16_prev + Q_10_17*x17_prev + Q_10_18*x18_prev + Q_10_19*x19_prev + Q_10_20*x20_prev + Q_10_21*x21_prev + P10);
    x11 = x11_prev - ALPHA*(Q_1_11*x1_prev + Q_2_11*x2_prev + Q_3_11*x3_prev + Q_4_11*x4_prev + Q_5_11*x5_prev + Q_6_11*x6_prev + Q_7_11*x7_prev + Q_8_11*x8_prev + Q_9_11*x9_prev + Q_10_11*x10_prev + Q_11_11*x11_prev + Q_11_12*x12_prev + Q_11_13*x13_prev + Q_11_14*x14_prev + Q_11_15*x15_prev + Q_11_16*x16_prev + Q_11_17*x17_prev + Q_11_18*x18_prev + Q_11_19*x19_prev + Q_11_20*x20_prev + Q_11_21*x21_prev + P11);
    x12 = x12_prev - ALPHA*(Q_1_12*x1_prev + Q_2_12*x2_prev + Q_3_12*x3_prev + Q_4_12*x4_prev + Q_5_12*x5_prev + Q_6_12*x6_prev + Q_7_12*x7_prev + Q_8_12*x8_prev + Q_9_12*x9_prev + Q_10_12*x10_prev + Q_11_12*x11_prev + Q_12_12*x12_prev + Q_12_13*x13_prev + Q_12_14*x14_prev + Q_12_15*x15_prev + Q_12_16*x16_prev + Q_12_17*x17_prev + Q_12_18*x18_prev + Q_12_19*x19_prev + Q_12_20*x20_prev + Q_12_21*x21_prev + P12);
    x13 = x13_prev - ALPHA*(Q_1_13*x1_prev + Q_2_13*x2_prev + Q_3_13*x3_prev + Q_4_13*x4_prev + Q_5_13*x5_prev + Q_6_13*x6_prev + Q_7_13*x7_prev + Q_8_13*x8_prev + Q_9_13*x9_prev + Q_10_13*x10_prev + Q_11_13*x11_prev + Q_12_13*x12_prev + Q_13_13*x13_prev + Q_13_14*x14_prev + Q_13_15*x15_prev + Q_13_16*x16_prev + Q_13_17*x17_prev + Q_13_18*x18_prev + Q_13_19*x19_prev + Q_13_20*x20_prev + Q_13_21*x21_prev + P13);
    x14 = x14_prev - ALPHA*(Q_1_14*x1_prev + Q_2_14*x2_prev + Q_3_14*x3_prev + Q_4_14*x4_prev + Q_5_14*x5_prev + Q_6_14*x6_prev + Q_7_14*x7_prev + Q_8_14*x8_prev + Q_9_14*x9_prev + Q_10_14*x10_prev + Q_11_14*x11_prev + Q_12_14*x12_prev + Q_13_14*x13_prev + Q_14_14*x14_prev + Q_14_15*x15_prev + Q_14_16*x16_prev + Q_14_17*x17_prev + Q_14_18*x18_prev + Q_14_19*x19_prev + Q_14_20*x20_prev + Q_14_21*x21_prev + P14);
    x15 = x15_prev - ALPHA*(Q_1_15*x1_prev + Q_2_15*x2_prev + Q_3_15*x3_prev + Q_4_15*x4_prev + Q_5_15*x5_prev + Q_6_15*x6_prev + Q_7_15*x7_prev + Q_8_15*x8_prev + Q_9_15*x9_prev + Q_10_15*x10_prev + Q_11_15*x11_prev + Q_12_15*x12_prev + Q_13_15*x13_prev + Q_14_15*x14_prev + Q_15_15*x15_prev + Q_15_16*x16_prev + Q_15_17*x17_prev + Q_15_18*x18_prev + Q_15_19*x19_prev + Q_15_20*x20_prev + Q_15_21*x21_prev + P15);
    x16 = x16_prev - ALPHA*(Q_1_16*x1_prev + Q_2_16*x2_prev + Q_3_16*x3_prev + Q_4_16*x4_prev + Q_5_16*x5_prev + Q_6_16*x6_prev + Q_7_16*x7_prev + Q_8_16*x8_prev + Q_9_16*x9_prev + Q_10_16*x10_prev + Q_11_16*x11_prev + Q_12_16*x12_prev + Q_13_16*x13_prev + Q_14_16*x14_prev + Q_15_16*x15_prev + Q_16_16*x16_prev + Q_16_17*x17_prev + Q_16_18*x18_prev + Q_16_19*x19_prev + Q_16_20*x20_prev + Q_16_21*x21_prev + P16);
    x17 = x17_prev - ALPHA*(Q_1_17*x1_prev + Q_2_17*x2_prev + Q_3_17*x3_prev + Q_4_17*x4_prev + Q_5_17*x5_prev + Q_6_17*x6_prev + Q_7_17*x7_prev + Q_8_17*x8_prev + Q_9_17*x9_prev + Q_10_17*x10_prev + Q_11_17*x11_prev + Q_12_17*x12_prev + Q_13_17*x13_prev + Q_14_17*x14_prev + Q_15_17*x15_prev + Q_16_17*x16_prev + Q_17_17*x17_prev + Q_17_18*x18_prev + Q_17_19*x19_prev + Q_17_20*x20_prev + Q_17_21*x21_prev + P17);
    x18 = x18_prev - ALPHA*(Q_1_18*x1_prev + Q_2_18*x2_prev + Q_3_18*x3_prev + Q_4_18*x4_prev + Q_5_18*x5_prev + Q_6_18*x6_prev + Q_7_18*x7_prev + Q_8_18*x8_prev + Q_9_18*x9_prev + Q_10_18*x10_prev + Q_11_18*x11_prev + Q_12_18*x12_prev + Q_13_18*x13_prev + Q_14_18*x14_prev + Q_15_18*x15_prev + Q_16_18*x16_prev + Q_17_18*x17_prev + Q_18_18*x18_prev + Q_18_19*x19_prev + Q_18_20*x20_prev + Q_18_21*x21_prev + P18);
    x19 = x19_prev - ALPHA*(Q_1_19*x1_prev + Q_2_19*x2_prev + Q_3_19*x3_prev + Q_4_19*x4_prev + Q_5_19*x5_prev + Q_6_19*x6_prev + Q_7_19*x7_prev + Q_8_19*x8_prev + Q_9_19*x9_prev + Q_10_19*x10_prev + Q_11_19*x11_prev + Q_12_19*x12_prev + Q_13_19*x13_prev + Q_14_19*x14_prev + Q_15_19*x15_prev + Q_16_19*x16_prev + Q_17_19*x17_prev + Q_18_19*x18_prev + Q_19_19*x19_prev + Q_19_20*x20_prev + Q_19_21*x21_prev + P19);
    x20 = x20_prev - ALPHA*(Q_1_20*x1_prev + Q_2_20*x2_prev + Q_3_20*x3_prev + Q_4_20*x4_prev + Q_5_20*x5_prev + Q_6_20*x6_prev + Q_7_20*x7_prev + Q_8_20*x8_prev + Q_9_20*x9_prev + Q_10_20*x10_prev + Q_11_20*x11_prev + Q_12_20*x12_prev + Q_13_20*x13_prev + Q_14_20*x14_prev + Q_15_20*x15_prev + Q_16_20*x16_prev + Q_17_20*x17_prev + Q_18_20*x18_prev + Q_19_20*x19_prev + Q_20_20*x20_prev + Q_20_21*x21_prev + P20);
    x21 = x21_prev - ALPHA*(Q_1_21*x1_prev + Q_2_21*x2_prev + Q_3_21*x3_prev + Q_4_21*x4_prev + Q_5_21*x5_prev + Q_6_21*x6_prev + Q_7_21*x7_prev + Q_8_21*x8_prev + Q_9_21*x9_prev + Q_10_21*x10_prev + Q_11_21*x11_prev + Q_12_21*x12_prev + Q_13_21*x13_prev + Q_14_21*x14_prev + Q_15_21*x15_prev + Q_16_21*x16_prev + Q_17_21*x17_prev + Q_18_21*x18_prev + Q_19_21*x19_prev + Q_20_21*x20_prev + Q_21_21*x21_prev + P21);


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
  out.x12 = x12;
  out.x13 = x13;
  out.x14 = x14;
  out.x15 = x15;
  out.x16 = x16;
  out.x17 = x17;
  out.x18 = x18;
  out.x19 = x19;
  out.x20 = x20;
  out.x21 = x21;
  return out;
}
