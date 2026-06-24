#include <math.h>
#define SQRTN 1.7320508075688774

#define mu_max 10
#define EPS_FP 5.0253379999999999e-10
#define TOL 1.0000000000000001e-05
#define N_IT 5394

#define Q_1_1 0.07472346292087588
#define Q_1_2 0
#define Q_1_3 0
#define Q_2_2 4.596778070527801
#define Q_2_3 0
#define Q_3_3 58.162155520517359

#define ALPHA 0.034342499716867946
#define L 58.162155520517345
#define m 0.074723462920878114
#define RHO_best 0.99743552600097662
#define RHO    0.99743552600097662

/*@ lemma convergence_sound:
    0.0 <= RHO_best <= RHO < 1.0;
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
    logic real P1;
    logic real P2;
    logic real P3;
}
*/

/*@
    logic real sqr(real a) = a*a;
    logic real norm2(real a1, real a2, real a3) = sqr(a1) + sqr(a2) + sqr(a3);
    logic real norm (real a1, real a2, real a3) = \sqrt(norm2(a1, a2, a3));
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
    axiom pow_RHO_1024: \pow(RHO, 1024) == \pow(RHO, 512) * \pow(RHO, 512);
    axiom pow_RHO_2048: \pow(RHO, 2048) == \pow(RHO, 1024) * \pow(RHO, 1024);
    axiom pow_RHO_4096: \pow(RHO, 4096) == \pow(RHO, 2048) * \pow(RHO, 2048);
    axiom pow_RHO_4098: \pow(RHO, 4098) == \pow(RHO, 4096) * \pow(RHO, 2);
    axiom pow_RHO_4100: \pow(RHO, 4100) == \pow(RHO, 4098) * \pow(RHO, 2);
    axiom pow_RHO_4102: \pow(RHO, 4102) == \pow(RHO, 4100) * \pow(RHO, 2);
    axiom pow_RHO_4104: \pow(RHO, 4104) == \pow(RHO, 4102) * \pow(RHO, 2);
    axiom pow_RHO_4106: \pow(RHO, 4106) == \pow(RHO, 4104) * \pow(RHO, 2);
    axiom pow_RHO_4108: \pow(RHO, 4108) == \pow(RHO, 4106) * \pow(RHO, 2);
    axiom pow_RHO_4110: \pow(RHO, 4110) == \pow(RHO, 4108) * \pow(RHO, 2);
    axiom pow_RHO_4112: \pow(RHO, 4112) == \pow(RHO, 4110) * \pow(RHO, 2);
    axiom pow_RHO_4114: \pow(RHO, 4114) == \pow(RHO, 4112) * \pow(RHO, 2);
    axiom pow_RHO_4116: \pow(RHO, 4116) == \pow(RHO, 4114) * \pow(RHO, 2);
    axiom pow_RHO_4118: \pow(RHO, 4118) == \pow(RHO, 4116) * \pow(RHO, 2);
    axiom pow_RHO_4120: \pow(RHO, 4120) == \pow(RHO, 4118) * \pow(RHO, 2);
    axiom pow_RHO_4122: \pow(RHO, 4122) == \pow(RHO, 4120) * \pow(RHO, 2);
    axiom pow_RHO_4124: \pow(RHO, 4124) == \pow(RHO, 4122) * \pow(RHO, 2);
    axiom pow_RHO_4126: \pow(RHO, 4126) == \pow(RHO, 4124) * \pow(RHO, 2);
    axiom pow_RHO_4128: \pow(RHO, 4128) == \pow(RHO, 4126) * \pow(RHO, 2);
    axiom pow_RHO_4130: \pow(RHO, 4130) == \pow(RHO, 4128) * \pow(RHO, 2);
    axiom pow_RHO_4132: \pow(RHO, 4132) == \pow(RHO, 4130) * \pow(RHO, 2);
    axiom pow_RHO_4134: \pow(RHO, 4134) == \pow(RHO, 4132) * \pow(RHO, 2);
    axiom pow_RHO_4136: \pow(RHO, 4136) == \pow(RHO, 4134) * \pow(RHO, 2);
    axiom pow_RHO_4138: \pow(RHO, 4138) == \pow(RHO, 4136) * \pow(RHO, 2);
    axiom pow_RHO_4140: \pow(RHO, 4140) == \pow(RHO, 4138) * \pow(RHO, 2);
    axiom pow_RHO_4142: \pow(RHO, 4142) == \pow(RHO, 4140) * \pow(RHO, 2);
    axiom pow_RHO_4144: \pow(RHO, 4144) == \pow(RHO, 4142) * \pow(RHO, 2);
    axiom pow_RHO_4146: \pow(RHO, 4146) == \pow(RHO, 4144) * \pow(RHO, 2);
    axiom pow_RHO_4148: \pow(RHO, 4148) == \pow(RHO, 4146) * \pow(RHO, 2);
    axiom pow_RHO_4150: \pow(RHO, 4150) == \pow(RHO, 4148) * \pow(RHO, 2);
    axiom pow_RHO_4152: \pow(RHO, 4152) == \pow(RHO, 4150) * \pow(RHO, 2);
    axiom pow_RHO_4154: \pow(RHO, 4154) == \pow(RHO, 4152) * \pow(RHO, 2);
    axiom pow_RHO_4156: \pow(RHO, 4156) == \pow(RHO, 4154) * \pow(RHO, 2);
    axiom pow_RHO_4158: \pow(RHO, 4158) == \pow(RHO, 4156) * \pow(RHO, 2);
    axiom pow_RHO_4160: \pow(RHO, 4160) == \pow(RHO, 4158) * \pow(RHO, 2);
    axiom pow_RHO_4162: \pow(RHO, 4162) == \pow(RHO, 4160) * \pow(RHO, 2);
    axiom pow_RHO_4164: \pow(RHO, 4164) == \pow(RHO, 4162) * \pow(RHO, 2);
    axiom pow_RHO_4166: \pow(RHO, 4166) == \pow(RHO, 4164) * \pow(RHO, 2);
    axiom pow_RHO_4168: \pow(RHO, 4168) == \pow(RHO, 4166) * \pow(RHO, 2);
    axiom pow_RHO_4170: \pow(RHO, 4170) == \pow(RHO, 4168) * \pow(RHO, 2);
    axiom pow_RHO_4172: \pow(RHO, 4172) == \pow(RHO, 4170) * \pow(RHO, 2);
    axiom pow_RHO_4174: \pow(RHO, 4174) == \pow(RHO, 4172) * \pow(RHO, 2);
    axiom pow_RHO_4176: \pow(RHO, 4176) == \pow(RHO, 4174) * \pow(RHO, 2);
    axiom pow_RHO_4178: \pow(RHO, 4178) == \pow(RHO, 4176) * \pow(RHO, 2);
    axiom pow_RHO_4180: \pow(RHO, 4180) == \pow(RHO, 4178) * \pow(RHO, 2);
    axiom pow_RHO_4182: \pow(RHO, 4182) == \pow(RHO, 4180) * \pow(RHO, 2);
    axiom pow_RHO_4184: \pow(RHO, 4184) == \pow(RHO, 4182) * \pow(RHO, 2);
    axiom pow_RHO_4186: \pow(RHO, 4186) == \pow(RHO, 4184) * \pow(RHO, 2);
    axiom pow_RHO_4188: \pow(RHO, 4188) == \pow(RHO, 4186) * \pow(RHO, 2);
    axiom pow_RHO_4190: \pow(RHO, 4190) == \pow(RHO, 4188) * \pow(RHO, 2);
    axiom pow_RHO_4192: \pow(RHO, 4192) == \pow(RHO, 4190) * \pow(RHO, 2);
    axiom pow_RHO_4194: \pow(RHO, 4194) == \pow(RHO, 4192) * \pow(RHO, 2);
    axiom pow_RHO_4196: \pow(RHO, 4196) == \pow(RHO, 4194) * \pow(RHO, 2);
    axiom pow_RHO_4198: \pow(RHO, 4198) == \pow(RHO, 4196) * \pow(RHO, 2);
    axiom pow_RHO_4200: \pow(RHO, 4200) == \pow(RHO, 4198) * \pow(RHO, 2);
    axiom pow_RHO_4202: \pow(RHO, 4202) == \pow(RHO, 4200) * \pow(RHO, 2);
    axiom pow_RHO_4204: \pow(RHO, 4204) == \pow(RHO, 4202) * \pow(RHO, 2);
    axiom pow_RHO_4206: \pow(RHO, 4206) == \pow(RHO, 4204) * \pow(RHO, 2);
    axiom pow_RHO_4208: \pow(RHO, 4208) == \pow(RHO, 4206) * \pow(RHO, 2);
    axiom pow_RHO_4210: \pow(RHO, 4210) == \pow(RHO, 4208) * \pow(RHO, 2);
    axiom pow_RHO_4212: \pow(RHO, 4212) == \pow(RHO, 4210) * \pow(RHO, 2);
    axiom pow_RHO_4214: \pow(RHO, 4214) == \pow(RHO, 4212) * \pow(RHO, 2);
    axiom pow_RHO_4216: \pow(RHO, 4216) == \pow(RHO, 4214) * \pow(RHO, 2);
    axiom pow_RHO_4218: \pow(RHO, 4218) == \pow(RHO, 4216) * \pow(RHO, 2);
    axiom pow_RHO_4220: \pow(RHO, 4220) == \pow(RHO, 4218) * \pow(RHO, 2);
    axiom pow_RHO_4222: \pow(RHO, 4222) == \pow(RHO, 4220) * \pow(RHO, 2);
    axiom pow_RHO_4224: \pow(RHO, 4224) == \pow(RHO, 4222) * \pow(RHO, 2);
    axiom pow_RHO_4226: \pow(RHO, 4226) == \pow(RHO, 4224) * \pow(RHO, 2);
    axiom pow_RHO_4228: \pow(RHO, 4228) == \pow(RHO, 4226) * \pow(RHO, 2);
    axiom pow_RHO_4230: \pow(RHO, 4230) == \pow(RHO, 4228) * \pow(RHO, 2);
    axiom pow_RHO_4232: \pow(RHO, 4232) == \pow(RHO, 4230) * \pow(RHO, 2);
    axiom pow_RHO_4234: \pow(RHO, 4234) == \pow(RHO, 4232) * \pow(RHO, 2);
    axiom pow_RHO_4236: \pow(RHO, 4236) == \pow(RHO, 4234) * \pow(RHO, 2);
    axiom pow_RHO_4238: \pow(RHO, 4238) == \pow(RHO, 4236) * \pow(RHO, 2);
    axiom pow_RHO_4240: \pow(RHO, 4240) == \pow(RHO, 4238) * \pow(RHO, 2);
    axiom pow_RHO_4242: \pow(RHO, 4242) == \pow(RHO, 4240) * \pow(RHO, 2);
    axiom pow_RHO_4244: \pow(RHO, 4244) == \pow(RHO, 4242) * \pow(RHO, 2);
    axiom pow_RHO_4246: \pow(RHO, 4246) == \pow(RHO, 4244) * \pow(RHO, 2);
    axiom pow_RHO_4248: \pow(RHO, 4248) == \pow(RHO, 4246) * \pow(RHO, 2);
    axiom pow_RHO_4250: \pow(RHO, 4250) == \pow(RHO, 4248) * \pow(RHO, 2);
    axiom pow_RHO_4252: \pow(RHO, 4252) == \pow(RHO, 4250) * \pow(RHO, 2);
    axiom pow_RHO_4254: \pow(RHO, 4254) == \pow(RHO, 4252) * \pow(RHO, 2);
    axiom pow_RHO_4256: \pow(RHO, 4256) == \pow(RHO, 4254) * \pow(RHO, 2);
    axiom pow_RHO_4258: \pow(RHO, 4258) == \pow(RHO, 4256) * \pow(RHO, 2);
    axiom pow_RHO_4260: \pow(RHO, 4260) == \pow(RHO, 4258) * \pow(RHO, 2);
    axiom pow_RHO_4262: \pow(RHO, 4262) == \pow(RHO, 4260) * \pow(RHO, 2);
    axiom pow_RHO_4264: \pow(RHO, 4264) == \pow(RHO, 4262) * \pow(RHO, 2);
    axiom pow_RHO_4266: \pow(RHO, 4266) == \pow(RHO, 4264) * \pow(RHO, 2);
    axiom pow_RHO_4268: \pow(RHO, 4268) == \pow(RHO, 4266) * \pow(RHO, 2);
    axiom pow_RHO_4270: \pow(RHO, 4270) == \pow(RHO, 4268) * \pow(RHO, 2);
    axiom pow_RHO_4272: \pow(RHO, 4272) == \pow(RHO, 4270) * \pow(RHO, 2);
    axiom pow_RHO_4274: \pow(RHO, 4274) == \pow(RHO, 4272) * \pow(RHO, 2);
    axiom pow_RHO_4276: \pow(RHO, 4276) == \pow(RHO, 4274) * \pow(RHO, 2);
    axiom pow_RHO_4278: \pow(RHO, 4278) == \pow(RHO, 4276) * \pow(RHO, 2);
    axiom pow_RHO_4280: \pow(RHO, 4280) == \pow(RHO, 4278) * \pow(RHO, 2);
    axiom pow_RHO_4282: \pow(RHO, 4282) == \pow(RHO, 4280) * \pow(RHO, 2);
    axiom pow_RHO_4284: \pow(RHO, 4284) == \pow(RHO, 4282) * \pow(RHO, 2);
    axiom pow_RHO_4286: \pow(RHO, 4286) == \pow(RHO, 4284) * \pow(RHO, 2);
    axiom pow_RHO_4288: \pow(RHO, 4288) == \pow(RHO, 4286) * \pow(RHO, 2);
    axiom pow_RHO_4290: \pow(RHO, 4290) == \pow(RHO, 4288) * \pow(RHO, 2);
    axiom pow_RHO_4292: \pow(RHO, 4292) == \pow(RHO, 4290) * \pow(RHO, 2);
    axiom pow_RHO_4294: \pow(RHO, 4294) == \pow(RHO, 4292) * \pow(RHO, 2);
    axiom pow_RHO_4296: \pow(RHO, 4296) == \pow(RHO, 4294) * \pow(RHO, 2);
    axiom pow_RHO_4298: \pow(RHO, 4298) == \pow(RHO, 4296) * \pow(RHO, 2);
    axiom pow_RHO_4300: \pow(RHO, 4300) == \pow(RHO, 4298) * \pow(RHO, 2);
    axiom pow_RHO_4302: \pow(RHO, 4302) == \pow(RHO, 4300) * \pow(RHO, 2);
    axiom pow_RHO_4304: \pow(RHO, 4304) == \pow(RHO, 4302) * \pow(RHO, 2);
    axiom pow_RHO_4306: \pow(RHO, 4306) == \pow(RHO, 4304) * \pow(RHO, 2);
    axiom pow_RHO_4308: \pow(RHO, 4308) == \pow(RHO, 4306) * \pow(RHO, 2);
    axiom pow_RHO_4310: \pow(RHO, 4310) == \pow(RHO, 4308) * \pow(RHO, 2);
    axiom pow_RHO_4312: \pow(RHO, 4312) == \pow(RHO, 4310) * \pow(RHO, 2);
    axiom pow_RHO_4314: \pow(RHO, 4314) == \pow(RHO, 4312) * \pow(RHO, 2);
    axiom pow_RHO_4316: \pow(RHO, 4316) == \pow(RHO, 4314) * \pow(RHO, 2);
    axiom pow_RHO_4318: \pow(RHO, 4318) == \pow(RHO, 4316) * \pow(RHO, 2);
    axiom pow_RHO_4320: \pow(RHO, 4320) == \pow(RHO, 4318) * \pow(RHO, 2);
    axiom pow_RHO_4322: \pow(RHO, 4322) == \pow(RHO, 4320) * \pow(RHO, 2);
    axiom pow_RHO_4324: \pow(RHO, 4324) == \pow(RHO, 4322) * \pow(RHO, 2);
    axiom pow_RHO_4326: \pow(RHO, 4326) == \pow(RHO, 4324) * \pow(RHO, 2);
    axiom pow_RHO_4328: \pow(RHO, 4328) == \pow(RHO, 4326) * \pow(RHO, 2);
    axiom pow_RHO_4330: \pow(RHO, 4330) == \pow(RHO, 4328) * \pow(RHO, 2);
    axiom pow_RHO_4332: \pow(RHO, 4332) == \pow(RHO, 4330) * \pow(RHO, 2);
    axiom pow_RHO_4334: \pow(RHO, 4334) == \pow(RHO, 4332) * \pow(RHO, 2);
    axiom pow_RHO_4336: \pow(RHO, 4336) == \pow(RHO, 4334) * \pow(RHO, 2);
    axiom pow_RHO_4338: \pow(RHO, 4338) == \pow(RHO, 4336) * \pow(RHO, 2);
    axiom pow_RHO_4340: \pow(RHO, 4340) == \pow(RHO, 4338) * \pow(RHO, 2);
    axiom pow_RHO_4342: \pow(RHO, 4342) == \pow(RHO, 4340) * \pow(RHO, 2);
    axiom pow_RHO_4344: \pow(RHO, 4344) == \pow(RHO, 4342) * \pow(RHO, 2);
    axiom pow_RHO_4346: \pow(RHO, 4346) == \pow(RHO, 4344) * \pow(RHO, 2);
    axiom pow_RHO_4348: \pow(RHO, 4348) == \pow(RHO, 4346) * \pow(RHO, 2);
    axiom pow_RHO_4350: \pow(RHO, 4350) == \pow(RHO, 4348) * \pow(RHO, 2);
    axiom pow_RHO_4352: \pow(RHO, 4352) == \pow(RHO, 4350) * \pow(RHO, 2);
    axiom pow_RHO_4354: \pow(RHO, 4354) == \pow(RHO, 4352) * \pow(RHO, 2);
    axiom pow_RHO_4356: \pow(RHO, 4356) == \pow(RHO, 4354) * \pow(RHO, 2);
    axiom pow_RHO_4358: \pow(RHO, 4358) == \pow(RHO, 4356) * \pow(RHO, 2);
    axiom pow_RHO_4360: \pow(RHO, 4360) == \pow(RHO, 4358) * \pow(RHO, 2);
    axiom pow_RHO_4362: \pow(RHO, 4362) == \pow(RHO, 4360) * \pow(RHO, 2);
    axiom pow_RHO_4364: \pow(RHO, 4364) == \pow(RHO, 4362) * \pow(RHO, 2);
    axiom pow_RHO_4366: \pow(RHO, 4366) == \pow(RHO, 4364) * \pow(RHO, 2);
    axiom pow_RHO_4368: \pow(RHO, 4368) == \pow(RHO, 4366) * \pow(RHO, 2);
    axiom pow_RHO_4370: \pow(RHO, 4370) == \pow(RHO, 4368) * \pow(RHO, 2);
    axiom pow_RHO_4372: \pow(RHO, 4372) == \pow(RHO, 4370) * \pow(RHO, 2);
    axiom pow_RHO_4374: \pow(RHO, 4374) == \pow(RHO, 4372) * \pow(RHO, 2);
    axiom pow_RHO_4376: \pow(RHO, 4376) == \pow(RHO, 4374) * \pow(RHO, 2);
    axiom pow_RHO_4378: \pow(RHO, 4378) == \pow(RHO, 4376) * \pow(RHO, 2);
    axiom pow_RHO_4380: \pow(RHO, 4380) == \pow(RHO, 4378) * \pow(RHO, 2);
    axiom pow_RHO_4382: \pow(RHO, 4382) == \pow(RHO, 4380) * \pow(RHO, 2);
    axiom pow_RHO_4384: \pow(RHO, 4384) == \pow(RHO, 4382) * \pow(RHO, 2);
    axiom pow_RHO_4386: \pow(RHO, 4386) == \pow(RHO, 4384) * \pow(RHO, 2);
    axiom pow_RHO_4388: \pow(RHO, 4388) == \pow(RHO, 4386) * \pow(RHO, 2);
    axiom pow_RHO_4390: \pow(RHO, 4390) == \pow(RHO, 4388) * \pow(RHO, 2);
    axiom pow_RHO_4392: \pow(RHO, 4392) == \pow(RHO, 4390) * \pow(RHO, 2);
    axiom pow_RHO_4394: \pow(RHO, 4394) == \pow(RHO, 4392) * \pow(RHO, 2);
    axiom pow_RHO_4396: \pow(RHO, 4396) == \pow(RHO, 4394) * \pow(RHO, 2);
    axiom pow_RHO_4398: \pow(RHO, 4398) == \pow(RHO, 4396) * \pow(RHO, 2);
    axiom pow_RHO_4400: \pow(RHO, 4400) == \pow(RHO, 4398) * \pow(RHO, 2);
    axiom pow_RHO_4402: \pow(RHO, 4402) == \pow(RHO, 4400) * \pow(RHO, 2);
    axiom pow_RHO_4404: \pow(RHO, 4404) == \pow(RHO, 4402) * \pow(RHO, 2);
    axiom pow_RHO_4406: \pow(RHO, 4406) == \pow(RHO, 4404) * \pow(RHO, 2);
    axiom pow_RHO_4408: \pow(RHO, 4408) == \pow(RHO, 4406) * \pow(RHO, 2);
    axiom pow_RHO_4410: \pow(RHO, 4410) == \pow(RHO, 4408) * \pow(RHO, 2);
    axiom pow_RHO_4412: \pow(RHO, 4412) == \pow(RHO, 4410) * \pow(RHO, 2);
    axiom pow_RHO_4414: \pow(RHO, 4414) == \pow(RHO, 4412) * \pow(RHO, 2);
    axiom pow_RHO_4416: \pow(RHO, 4416) == \pow(RHO, 4414) * \pow(RHO, 2);
    axiom pow_RHO_4418: \pow(RHO, 4418) == \pow(RHO, 4416) * \pow(RHO, 2);
    axiom pow_RHO_4420: \pow(RHO, 4420) == \pow(RHO, 4418) * \pow(RHO, 2);
    axiom pow_RHO_4422: \pow(RHO, 4422) == \pow(RHO, 4420) * \pow(RHO, 2);
    axiom pow_RHO_4424: \pow(RHO, 4424) == \pow(RHO, 4422) * \pow(RHO, 2);
    axiom pow_RHO_4426: \pow(RHO, 4426) == \pow(RHO, 4424) * \pow(RHO, 2);
    axiom pow_RHO_4428: \pow(RHO, 4428) == \pow(RHO, 4426) * \pow(RHO, 2);
    axiom pow_RHO_4430: \pow(RHO, 4430) == \pow(RHO, 4428) * \pow(RHO, 2);
    axiom pow_RHO_4432: \pow(RHO, 4432) == \pow(RHO, 4430) * \pow(RHO, 2);
    axiom pow_RHO_4434: \pow(RHO, 4434) == \pow(RHO, 4432) * \pow(RHO, 2);
    axiom pow_RHO_4436: \pow(RHO, 4436) == \pow(RHO, 4434) * \pow(RHO, 2);
    axiom pow_RHO_4438: \pow(RHO, 4438) == \pow(RHO, 4436) * \pow(RHO, 2);
    axiom pow_RHO_4440: \pow(RHO, 4440) == \pow(RHO, 4438) * \pow(RHO, 2);
    axiom pow_RHO_4442: \pow(RHO, 4442) == \pow(RHO, 4440) * \pow(RHO, 2);
    axiom pow_RHO_4444: \pow(RHO, 4444) == \pow(RHO, 4442) * \pow(RHO, 2);
    axiom pow_RHO_4446: \pow(RHO, 4446) == \pow(RHO, 4444) * \pow(RHO, 2);
    axiom pow_RHO_4448: \pow(RHO, 4448) == \pow(RHO, 4446) * \pow(RHO, 2);
    axiom pow_RHO_4450: \pow(RHO, 4450) == \pow(RHO, 4448) * \pow(RHO, 2);
    axiom pow_RHO_4452: \pow(RHO, 4452) == \pow(RHO, 4450) * \pow(RHO, 2);
    axiom pow_RHO_4454: \pow(RHO, 4454) == \pow(RHO, 4452) * \pow(RHO, 2);
    axiom pow_RHO_4456: \pow(RHO, 4456) == \pow(RHO, 4454) * \pow(RHO, 2);
    axiom pow_RHO_4458: \pow(RHO, 4458) == \pow(RHO, 4456) * \pow(RHO, 2);
    axiom pow_RHO_4460: \pow(RHO, 4460) == \pow(RHO, 4458) * \pow(RHO, 2);
    axiom pow_RHO_4462: \pow(RHO, 4462) == \pow(RHO, 4460) * \pow(RHO, 2);
    axiom pow_RHO_4464: \pow(RHO, 4464) == \pow(RHO, 4462) * \pow(RHO, 2);
    axiom pow_RHO_4466: \pow(RHO, 4466) == \pow(RHO, 4464) * \pow(RHO, 2);
    axiom pow_RHO_4468: \pow(RHO, 4468) == \pow(RHO, 4466) * \pow(RHO, 2);
    axiom pow_RHO_4470: \pow(RHO, 4470) == \pow(RHO, 4468) * \pow(RHO, 2);
    axiom pow_RHO_4472: \pow(RHO, 4472) == \pow(RHO, 4470) * \pow(RHO, 2);
    axiom pow_RHO_4474: \pow(RHO, 4474) == \pow(RHO, 4472) * \pow(RHO, 2);
    axiom pow_RHO_4476: \pow(RHO, 4476) == \pow(RHO, 4474) * \pow(RHO, 2);
    axiom pow_RHO_4478: \pow(RHO, 4478) == \pow(RHO, 4476) * \pow(RHO, 2);
    axiom pow_RHO_4480: \pow(RHO, 4480) == \pow(RHO, 4478) * \pow(RHO, 2);
    axiom pow_RHO_4482: \pow(RHO, 4482) == \pow(RHO, 4480) * \pow(RHO, 2);
    axiom pow_RHO_4484: \pow(RHO, 4484) == \pow(RHO, 4482) * \pow(RHO, 2);
    axiom pow_RHO_4486: \pow(RHO, 4486) == \pow(RHO, 4484) * \pow(RHO, 2);
    axiom pow_RHO_4488: \pow(RHO, 4488) == \pow(RHO, 4486) * \pow(RHO, 2);
    axiom pow_RHO_4490: \pow(RHO, 4490) == \pow(RHO, 4488) * \pow(RHO, 2);
    axiom pow_RHO_4492: \pow(RHO, 4492) == \pow(RHO, 4490) * \pow(RHO, 2);
    axiom pow_RHO_4494: \pow(RHO, 4494) == \pow(RHO, 4492) * \pow(RHO, 2);
    axiom pow_RHO_4496: \pow(RHO, 4496) == \pow(RHO, 4494) * \pow(RHO, 2);
    axiom pow_RHO_4498: \pow(RHO, 4498) == \pow(RHO, 4496) * \pow(RHO, 2);
    axiom pow_RHO_4500: \pow(RHO, 4500) == \pow(RHO, 4498) * \pow(RHO, 2);
    axiom pow_RHO_4502: \pow(RHO, 4502) == \pow(RHO, 4500) * \pow(RHO, 2);
    axiom pow_RHO_4504: \pow(RHO, 4504) == \pow(RHO, 4502) * \pow(RHO, 2);
    axiom pow_RHO_4506: \pow(RHO, 4506) == \pow(RHO, 4504) * \pow(RHO, 2);
    axiom pow_RHO_4508: \pow(RHO, 4508) == \pow(RHO, 4506) * \pow(RHO, 2);
    axiom pow_RHO_4510: \pow(RHO, 4510) == \pow(RHO, 4508) * \pow(RHO, 2);
    axiom pow_RHO_4512: \pow(RHO, 4512) == \pow(RHO, 4510) * \pow(RHO, 2);
    axiom pow_RHO_4514: \pow(RHO, 4514) == \pow(RHO, 4512) * \pow(RHO, 2);
    axiom pow_RHO_4516: \pow(RHO, 4516) == \pow(RHO, 4514) * \pow(RHO, 2);
    axiom pow_RHO_4518: \pow(RHO, 4518) == \pow(RHO, 4516) * \pow(RHO, 2);
    axiom pow_RHO_4520: \pow(RHO, 4520) == \pow(RHO, 4518) * \pow(RHO, 2);
    axiom pow_RHO_4522: \pow(RHO, 4522) == \pow(RHO, 4520) * \pow(RHO, 2);
    axiom pow_RHO_4524: \pow(RHO, 4524) == \pow(RHO, 4522) * \pow(RHO, 2);
    axiom pow_RHO_4526: \pow(RHO, 4526) == \pow(RHO, 4524) * \pow(RHO, 2);
    axiom pow_RHO_4528: \pow(RHO, 4528) == \pow(RHO, 4526) * \pow(RHO, 2);
    axiom pow_RHO_4530: \pow(RHO, 4530) == \pow(RHO, 4528) * \pow(RHO, 2);
    axiom pow_RHO_4532: \pow(RHO, 4532) == \pow(RHO, 4530) * \pow(RHO, 2);
    axiom pow_RHO_4534: \pow(RHO, 4534) == \pow(RHO, 4532) * \pow(RHO, 2);
    axiom pow_RHO_4536: \pow(RHO, 4536) == \pow(RHO, 4534) * \pow(RHO, 2);
    axiom pow_RHO_4538: \pow(RHO, 4538) == \pow(RHO, 4536) * \pow(RHO, 2);
    axiom pow_RHO_4540: \pow(RHO, 4540) == \pow(RHO, 4538) * \pow(RHO, 2);
    axiom pow_RHO_4542: \pow(RHO, 4542) == \pow(RHO, 4540) * \pow(RHO, 2);
    axiom pow_RHO_4544: \pow(RHO, 4544) == \pow(RHO, 4542) * \pow(RHO, 2);
    axiom pow_RHO_4546: \pow(RHO, 4546) == \pow(RHO, 4544) * \pow(RHO, 2);
    axiom pow_RHO_4548: \pow(RHO, 4548) == \pow(RHO, 4546) * \pow(RHO, 2);
    axiom pow_RHO_4550: \pow(RHO, 4550) == \pow(RHO, 4548) * \pow(RHO, 2);
    axiom pow_RHO_4552: \pow(RHO, 4552) == \pow(RHO, 4550) * \pow(RHO, 2);
    axiom pow_RHO_4554: \pow(RHO, 4554) == \pow(RHO, 4552) * \pow(RHO, 2);
    axiom pow_RHO_4556: \pow(RHO, 4556) == \pow(RHO, 4554) * \pow(RHO, 2);
    axiom pow_RHO_4558: \pow(RHO, 4558) == \pow(RHO, 4556) * \pow(RHO, 2);
    axiom pow_RHO_4560: \pow(RHO, 4560) == \pow(RHO, 4558) * \pow(RHO, 2);
    axiom pow_RHO_4562: \pow(RHO, 4562) == \pow(RHO, 4560) * \pow(RHO, 2);
    axiom pow_RHO_4564: \pow(RHO, 4564) == \pow(RHO, 4562) * \pow(RHO, 2);
    axiom pow_RHO_4566: \pow(RHO, 4566) == \pow(RHO, 4564) * \pow(RHO, 2);
    axiom pow_RHO_4568: \pow(RHO, 4568) == \pow(RHO, 4566) * \pow(RHO, 2);
    axiom pow_RHO_4570: \pow(RHO, 4570) == \pow(RHO, 4568) * \pow(RHO, 2);
    axiom pow_RHO_4572: \pow(RHO, 4572) == \pow(RHO, 4570) * \pow(RHO, 2);
    axiom pow_RHO_4574: \pow(RHO, 4574) == \pow(RHO, 4572) * \pow(RHO, 2);
    axiom pow_RHO_4576: \pow(RHO, 4576) == \pow(RHO, 4574) * \pow(RHO, 2);
    axiom pow_RHO_4578: \pow(RHO, 4578) == \pow(RHO, 4576) * \pow(RHO, 2);
    axiom pow_RHO_4580: \pow(RHO, 4580) == \pow(RHO, 4578) * \pow(RHO, 2);
    axiom pow_RHO_4582: \pow(RHO, 4582) == \pow(RHO, 4580) * \pow(RHO, 2);
    axiom pow_RHO_4584: \pow(RHO, 4584) == \pow(RHO, 4582) * \pow(RHO, 2);
    axiom pow_RHO_4586: \pow(RHO, 4586) == \pow(RHO, 4584) * \pow(RHO, 2);
    axiom pow_RHO_4588: \pow(RHO, 4588) == \pow(RHO, 4586) * \pow(RHO, 2);
    axiom pow_RHO_4590: \pow(RHO, 4590) == \pow(RHO, 4588) * \pow(RHO, 2);
    axiom pow_RHO_4592: \pow(RHO, 4592) == \pow(RHO, 4590) * \pow(RHO, 2);
    axiom pow_RHO_4594: \pow(RHO, 4594) == \pow(RHO, 4592) * \pow(RHO, 2);
    axiom pow_RHO_4596: \pow(RHO, 4596) == \pow(RHO, 4594) * \pow(RHO, 2);
    axiom pow_RHO_4598: \pow(RHO, 4598) == \pow(RHO, 4596) * \pow(RHO, 2);
    axiom pow_RHO_4600: \pow(RHO, 4600) == \pow(RHO, 4598) * \pow(RHO, 2);
    axiom pow_RHO_4602: \pow(RHO, 4602) == \pow(RHO, 4600) * \pow(RHO, 2);
    axiom pow_RHO_4604: \pow(RHO, 4604) == \pow(RHO, 4602) * \pow(RHO, 2);
    axiom pow_RHO_4606: \pow(RHO, 4606) == \pow(RHO, 4604) * \pow(RHO, 2);
    axiom pow_RHO_4608: \pow(RHO, 4608) == \pow(RHO, 4606) * \pow(RHO, 2);
    axiom pow_RHO_4610: \pow(RHO, 4610) == \pow(RHO, 4608) * \pow(RHO, 2);
    axiom pow_RHO_4612: \pow(RHO, 4612) == \pow(RHO, 4610) * \pow(RHO, 2);
    axiom pow_RHO_4614: \pow(RHO, 4614) == \pow(RHO, 4612) * \pow(RHO, 2);
    axiom pow_RHO_4616: \pow(RHO, 4616) == \pow(RHO, 4614) * \pow(RHO, 2);
    axiom pow_RHO_4618: \pow(RHO, 4618) == \pow(RHO, 4616) * \pow(RHO, 2);
    axiom pow_RHO_4620: \pow(RHO, 4620) == \pow(RHO, 4618) * \pow(RHO, 2);
    axiom pow_RHO_4622: \pow(RHO, 4622) == \pow(RHO, 4620) * \pow(RHO, 2);
    axiom pow_RHO_4624: \pow(RHO, 4624) == \pow(RHO, 4622) * \pow(RHO, 2);
    axiom pow_RHO_4626: \pow(RHO, 4626) == \pow(RHO, 4624) * \pow(RHO, 2);
    axiom pow_RHO_4628: \pow(RHO, 4628) == \pow(RHO, 4626) * \pow(RHO, 2);
    axiom pow_RHO_4630: \pow(RHO, 4630) == \pow(RHO, 4628) * \pow(RHO, 2);
    axiom pow_RHO_4632: \pow(RHO, 4632) == \pow(RHO, 4630) * \pow(RHO, 2);
    axiom pow_RHO_4634: \pow(RHO, 4634) == \pow(RHO, 4632) * \pow(RHO, 2);
    axiom pow_RHO_4636: \pow(RHO, 4636) == \pow(RHO, 4634) * \pow(RHO, 2);
    axiom pow_RHO_4638: \pow(RHO, 4638) == \pow(RHO, 4636) * \pow(RHO, 2);
    axiom pow_RHO_4640: \pow(RHO, 4640) == \pow(RHO, 4638) * \pow(RHO, 2);
    axiom pow_RHO_4642: \pow(RHO, 4642) == \pow(RHO, 4640) * \pow(RHO, 2);
    axiom pow_RHO_4644: \pow(RHO, 4644) == \pow(RHO, 4642) * \pow(RHO, 2);
    axiom pow_RHO_4646: \pow(RHO, 4646) == \pow(RHO, 4644) * \pow(RHO, 2);
    axiom pow_RHO_4648: \pow(RHO, 4648) == \pow(RHO, 4646) * \pow(RHO, 2);
    axiom pow_RHO_4650: \pow(RHO, 4650) == \pow(RHO, 4648) * \pow(RHO, 2);
    axiom pow_RHO_4652: \pow(RHO, 4652) == \pow(RHO, 4650) * \pow(RHO, 2);
    axiom pow_RHO_4654: \pow(RHO, 4654) == \pow(RHO, 4652) * \pow(RHO, 2);
    axiom pow_RHO_4656: \pow(RHO, 4656) == \pow(RHO, 4654) * \pow(RHO, 2);
    axiom pow_RHO_4658: \pow(RHO, 4658) == \pow(RHO, 4656) * \pow(RHO, 2);
    axiom pow_RHO_4660: \pow(RHO, 4660) == \pow(RHO, 4658) * \pow(RHO, 2);
    axiom pow_RHO_4662: \pow(RHO, 4662) == \pow(RHO, 4660) * \pow(RHO, 2);
    axiom pow_RHO_4664: \pow(RHO, 4664) == \pow(RHO, 4662) * \pow(RHO, 2);
    axiom pow_RHO_4666: \pow(RHO, 4666) == \pow(RHO, 4664) * \pow(RHO, 2);
    axiom pow_RHO_4668: \pow(RHO, 4668) == \pow(RHO, 4666) * \pow(RHO, 2);
    axiom pow_RHO_4670: \pow(RHO, 4670) == \pow(RHO, 4668) * \pow(RHO, 2);
    axiom pow_RHO_4672: \pow(RHO, 4672) == \pow(RHO, 4670) * \pow(RHO, 2);
    axiom pow_RHO_4674: \pow(RHO, 4674) == \pow(RHO, 4672) * \pow(RHO, 2);
    axiom pow_RHO_4676: \pow(RHO, 4676) == \pow(RHO, 4674) * \pow(RHO, 2);
    axiom pow_RHO_4678: \pow(RHO, 4678) == \pow(RHO, 4676) * \pow(RHO, 2);
    axiom pow_RHO_4680: \pow(RHO, 4680) == \pow(RHO, 4678) * \pow(RHO, 2);
    axiom pow_RHO_4682: \pow(RHO, 4682) == \pow(RHO, 4680) * \pow(RHO, 2);
    axiom pow_RHO_4684: \pow(RHO, 4684) == \pow(RHO, 4682) * \pow(RHO, 2);
    axiom pow_RHO_4686: \pow(RHO, 4686) == \pow(RHO, 4684) * \pow(RHO, 2);
    axiom pow_RHO_4688: \pow(RHO, 4688) == \pow(RHO, 4686) * \pow(RHO, 2);
    axiom pow_RHO_4690: \pow(RHO, 4690) == \pow(RHO, 4688) * \pow(RHO, 2);
    axiom pow_RHO_4692: \pow(RHO, 4692) == \pow(RHO, 4690) * \pow(RHO, 2);
    axiom pow_RHO_4694: \pow(RHO, 4694) == \pow(RHO, 4692) * \pow(RHO, 2);
    axiom pow_RHO_4696: \pow(RHO, 4696) == \pow(RHO, 4694) * \pow(RHO, 2);
    axiom pow_RHO_4698: \pow(RHO, 4698) == \pow(RHO, 4696) * \pow(RHO, 2);
    axiom pow_RHO_4700: \pow(RHO, 4700) == \pow(RHO, 4698) * \pow(RHO, 2);
    axiom pow_RHO_4702: \pow(RHO, 4702) == \pow(RHO, 4700) * \pow(RHO, 2);
    axiom pow_RHO_4704: \pow(RHO, 4704) == \pow(RHO, 4702) * \pow(RHO, 2);
    axiom pow_RHO_4706: \pow(RHO, 4706) == \pow(RHO, 4704) * \pow(RHO, 2);
    axiom pow_RHO_4708: \pow(RHO, 4708) == \pow(RHO, 4706) * \pow(RHO, 2);
    axiom pow_RHO_4710: \pow(RHO, 4710) == \pow(RHO, 4708) * \pow(RHO, 2);
    axiom pow_RHO_4712: \pow(RHO, 4712) == \pow(RHO, 4710) * \pow(RHO, 2);
    axiom pow_RHO_4714: \pow(RHO, 4714) == \pow(RHO, 4712) * \pow(RHO, 2);
    axiom pow_RHO_4716: \pow(RHO, 4716) == \pow(RHO, 4714) * \pow(RHO, 2);
    axiom pow_RHO_4718: \pow(RHO, 4718) == \pow(RHO, 4716) * \pow(RHO, 2);
    axiom pow_RHO_4720: \pow(RHO, 4720) == \pow(RHO, 4718) * \pow(RHO, 2);
    axiom pow_RHO_4722: \pow(RHO, 4722) == \pow(RHO, 4720) * \pow(RHO, 2);
    axiom pow_RHO_4724: \pow(RHO, 4724) == \pow(RHO, 4722) * \pow(RHO, 2);
    axiom pow_RHO_4726: \pow(RHO, 4726) == \pow(RHO, 4724) * \pow(RHO, 2);
    axiom pow_RHO_4728: \pow(RHO, 4728) == \pow(RHO, 4726) * \pow(RHO, 2);
    axiom pow_RHO_4730: \pow(RHO, 4730) == \pow(RHO, 4728) * \pow(RHO, 2);
    axiom pow_RHO_4732: \pow(RHO, 4732) == \pow(RHO, 4730) * \pow(RHO, 2);
    axiom pow_RHO_4734: \pow(RHO, 4734) == \pow(RHO, 4732) * \pow(RHO, 2);
    axiom pow_RHO_4736: \pow(RHO, 4736) == \pow(RHO, 4734) * \pow(RHO, 2);
    axiom pow_RHO_4738: \pow(RHO, 4738) == \pow(RHO, 4736) * \pow(RHO, 2);
    axiom pow_RHO_4740: \pow(RHO, 4740) == \pow(RHO, 4738) * \pow(RHO, 2);
    axiom pow_RHO_4742: \pow(RHO, 4742) == \pow(RHO, 4740) * \pow(RHO, 2);
    axiom pow_RHO_4744: \pow(RHO, 4744) == \pow(RHO, 4742) * \pow(RHO, 2);
    axiom pow_RHO_4746: \pow(RHO, 4746) == \pow(RHO, 4744) * \pow(RHO, 2);
    axiom pow_RHO_4748: \pow(RHO, 4748) == \pow(RHO, 4746) * \pow(RHO, 2);
    axiom pow_RHO_4750: \pow(RHO, 4750) == \pow(RHO, 4748) * \pow(RHO, 2);
    axiom pow_RHO_4752: \pow(RHO, 4752) == \pow(RHO, 4750) * \pow(RHO, 2);
    axiom pow_RHO_4754: \pow(RHO, 4754) == \pow(RHO, 4752) * \pow(RHO, 2);
    axiom pow_RHO_4756: \pow(RHO, 4756) == \pow(RHO, 4754) * \pow(RHO, 2);
    axiom pow_RHO_4758: \pow(RHO, 4758) == \pow(RHO, 4756) * \pow(RHO, 2);
    axiom pow_RHO_4760: \pow(RHO, 4760) == \pow(RHO, 4758) * \pow(RHO, 2);
    axiom pow_RHO_4762: \pow(RHO, 4762) == \pow(RHO, 4760) * \pow(RHO, 2);
    axiom pow_RHO_4764: \pow(RHO, 4764) == \pow(RHO, 4762) * \pow(RHO, 2);
    axiom pow_RHO_4766: \pow(RHO, 4766) == \pow(RHO, 4764) * \pow(RHO, 2);
    axiom pow_RHO_4768: \pow(RHO, 4768) == \pow(RHO, 4766) * \pow(RHO, 2);
    axiom pow_RHO_4770: \pow(RHO, 4770) == \pow(RHO, 4768) * \pow(RHO, 2);
    axiom pow_RHO_4772: \pow(RHO, 4772) == \pow(RHO, 4770) * \pow(RHO, 2);
    axiom pow_RHO_4774: \pow(RHO, 4774) == \pow(RHO, 4772) * \pow(RHO, 2);
    axiom pow_RHO_4776: \pow(RHO, 4776) == \pow(RHO, 4774) * \pow(RHO, 2);
    axiom pow_RHO_4778: \pow(RHO, 4778) == \pow(RHO, 4776) * \pow(RHO, 2);
    axiom pow_RHO_4780: \pow(RHO, 4780) == \pow(RHO, 4778) * \pow(RHO, 2);
    axiom pow_RHO_4782: \pow(RHO, 4782) == \pow(RHO, 4780) * \pow(RHO, 2);
    axiom pow_RHO_4784: \pow(RHO, 4784) == \pow(RHO, 4782) * \pow(RHO, 2);
    axiom pow_RHO_4786: \pow(RHO, 4786) == \pow(RHO, 4784) * \pow(RHO, 2);
    axiom pow_RHO_4788: \pow(RHO, 4788) == \pow(RHO, 4786) * \pow(RHO, 2);
    axiom pow_RHO_4790: \pow(RHO, 4790) == \pow(RHO, 4788) * \pow(RHO, 2);
    axiom pow_RHO_4792: \pow(RHO, 4792) == \pow(RHO, 4790) * \pow(RHO, 2);
    axiom pow_RHO_4794: \pow(RHO, 4794) == \pow(RHO, 4792) * \pow(RHO, 2);
    axiom pow_RHO_4796: \pow(RHO, 4796) == \pow(RHO, 4794) * \pow(RHO, 2);
    axiom pow_RHO_4798: \pow(RHO, 4798) == \pow(RHO, 4796) * \pow(RHO, 2);
    axiom pow_RHO_4800: \pow(RHO, 4800) == \pow(RHO, 4798) * \pow(RHO, 2);
    axiom pow_RHO_4802: \pow(RHO, 4802) == \pow(RHO, 4800) * \pow(RHO, 2);
    axiom pow_RHO_4804: \pow(RHO, 4804) == \pow(RHO, 4802) * \pow(RHO, 2);
    axiom pow_RHO_4806: \pow(RHO, 4806) == \pow(RHO, 4804) * \pow(RHO, 2);
    axiom pow_RHO_4808: \pow(RHO, 4808) == \pow(RHO, 4806) * \pow(RHO, 2);
    axiom pow_RHO_4810: \pow(RHO, 4810) == \pow(RHO, 4808) * \pow(RHO, 2);
    axiom pow_RHO_4812: \pow(RHO, 4812) == \pow(RHO, 4810) * \pow(RHO, 2);
    axiom pow_RHO_4814: \pow(RHO, 4814) == \pow(RHO, 4812) * \pow(RHO, 2);
    axiom pow_RHO_4816: \pow(RHO, 4816) == \pow(RHO, 4814) * \pow(RHO, 2);
    axiom pow_RHO_4818: \pow(RHO, 4818) == \pow(RHO, 4816) * \pow(RHO, 2);
    axiom pow_RHO_4820: \pow(RHO, 4820) == \pow(RHO, 4818) * \pow(RHO, 2);
    axiom pow_RHO_4822: \pow(RHO, 4822) == \pow(RHO, 4820) * \pow(RHO, 2);
    axiom pow_RHO_4824: \pow(RHO, 4824) == \pow(RHO, 4822) * \pow(RHO, 2);
    axiom pow_RHO_4826: \pow(RHO, 4826) == \pow(RHO, 4824) * \pow(RHO, 2);
    axiom pow_RHO_4828: \pow(RHO, 4828) == \pow(RHO, 4826) * \pow(RHO, 2);
    axiom pow_RHO_4830: \pow(RHO, 4830) == \pow(RHO, 4828) * \pow(RHO, 2);
    axiom pow_RHO_4832: \pow(RHO, 4832) == \pow(RHO, 4830) * \pow(RHO, 2);
    axiom pow_RHO_4834: \pow(RHO, 4834) == \pow(RHO, 4832) * \pow(RHO, 2);
    axiom pow_RHO_4836: \pow(RHO, 4836) == \pow(RHO, 4834) * \pow(RHO, 2);
    axiom pow_RHO_4838: \pow(RHO, 4838) == \pow(RHO, 4836) * \pow(RHO, 2);
    axiom pow_RHO_4840: \pow(RHO, 4840) == \pow(RHO, 4838) * \pow(RHO, 2);
    axiom pow_RHO_4842: \pow(RHO, 4842) == \pow(RHO, 4840) * \pow(RHO, 2);
    axiom pow_RHO_4844: \pow(RHO, 4844) == \pow(RHO, 4842) * \pow(RHO, 2);
    axiom pow_RHO_4846: \pow(RHO, 4846) == \pow(RHO, 4844) * \pow(RHO, 2);
    axiom pow_RHO_4848: \pow(RHO, 4848) == \pow(RHO, 4846) * \pow(RHO, 2);
    axiom pow_RHO_4850: \pow(RHO, 4850) == \pow(RHO, 4848) * \pow(RHO, 2);
    axiom pow_RHO_4852: \pow(RHO, 4852) == \pow(RHO, 4850) * \pow(RHO, 2);
    axiom pow_RHO_4854: \pow(RHO, 4854) == \pow(RHO, 4852) * \pow(RHO, 2);
    axiom pow_RHO_4856: \pow(RHO, 4856) == \pow(RHO, 4854) * \pow(RHO, 2);
    axiom pow_RHO_4858: \pow(RHO, 4858) == \pow(RHO, 4856) * \pow(RHO, 2);
    axiom pow_RHO_4860: \pow(RHO, 4860) == \pow(RHO, 4858) * \pow(RHO, 2);
    axiom pow_RHO_4862: \pow(RHO, 4862) == \pow(RHO, 4860) * \pow(RHO, 2);
    axiom pow_RHO_4864: \pow(RHO, 4864) == \pow(RHO, 4862) * \pow(RHO, 2);
    axiom pow_RHO_4866: \pow(RHO, 4866) == \pow(RHO, 4864) * \pow(RHO, 2);
    axiom pow_RHO_4868: \pow(RHO, 4868) == \pow(RHO, 4866) * \pow(RHO, 2);
    axiom pow_RHO_4870: \pow(RHO, 4870) == \pow(RHO, 4868) * \pow(RHO, 2);
    axiom pow_RHO_4872: \pow(RHO, 4872) == \pow(RHO, 4870) * \pow(RHO, 2);
    axiom pow_RHO_4874: \pow(RHO, 4874) == \pow(RHO, 4872) * \pow(RHO, 2);
    axiom pow_RHO_4876: \pow(RHO, 4876) == \pow(RHO, 4874) * \pow(RHO, 2);
    axiom pow_RHO_4878: \pow(RHO, 4878) == \pow(RHO, 4876) * \pow(RHO, 2);
    axiom pow_RHO_4880: \pow(RHO, 4880) == \pow(RHO, 4878) * \pow(RHO, 2);
    axiom pow_RHO_4882: \pow(RHO, 4882) == \pow(RHO, 4880) * \pow(RHO, 2);
    axiom pow_RHO_4884: \pow(RHO, 4884) == \pow(RHO, 4882) * \pow(RHO, 2);
    axiom pow_RHO_4886: \pow(RHO, 4886) == \pow(RHO, 4884) * \pow(RHO, 2);
    axiom pow_RHO_4888: \pow(RHO, 4888) == \pow(RHO, 4886) * \pow(RHO, 2);
    axiom pow_RHO_4890: \pow(RHO, 4890) == \pow(RHO, 4888) * \pow(RHO, 2);
    axiom pow_RHO_4892: \pow(RHO, 4892) == \pow(RHO, 4890) * \pow(RHO, 2);
    axiom pow_RHO_4894: \pow(RHO, 4894) == \pow(RHO, 4892) * \pow(RHO, 2);
    axiom pow_RHO_4896: \pow(RHO, 4896) == \pow(RHO, 4894) * \pow(RHO, 2);
    axiom pow_RHO_4898: \pow(RHO, 4898) == \pow(RHO, 4896) * \pow(RHO, 2);
    axiom pow_RHO_4900: \pow(RHO, 4900) == \pow(RHO, 4898) * \pow(RHO, 2);
    axiom pow_RHO_4902: \pow(RHO, 4902) == \pow(RHO, 4900) * \pow(RHO, 2);
    axiom pow_RHO_4904: \pow(RHO, 4904) == \pow(RHO, 4902) * \pow(RHO, 2);
    axiom pow_RHO_4906: \pow(RHO, 4906) == \pow(RHO, 4904) * \pow(RHO, 2);
    axiom pow_RHO_4908: \pow(RHO, 4908) == \pow(RHO, 4906) * \pow(RHO, 2);
    axiom pow_RHO_4910: \pow(RHO, 4910) == \pow(RHO, 4908) * \pow(RHO, 2);
    axiom pow_RHO_4912: \pow(RHO, 4912) == \pow(RHO, 4910) * \pow(RHO, 2);
    axiom pow_RHO_4914: \pow(RHO, 4914) == \pow(RHO, 4912) * \pow(RHO, 2);
    axiom pow_RHO_4916: \pow(RHO, 4916) == \pow(RHO, 4914) * \pow(RHO, 2);
    axiom pow_RHO_4918: \pow(RHO, 4918) == \pow(RHO, 4916) * \pow(RHO, 2);
    axiom pow_RHO_4920: \pow(RHO, 4920) == \pow(RHO, 4918) * \pow(RHO, 2);
    axiom pow_RHO_4922: \pow(RHO, 4922) == \pow(RHO, 4920) * \pow(RHO, 2);
    axiom pow_RHO_4924: \pow(RHO, 4924) == \pow(RHO, 4922) * \pow(RHO, 2);
    axiom pow_RHO_4926: \pow(RHO, 4926) == \pow(RHO, 4924) * \pow(RHO, 2);
    axiom pow_RHO_4928: \pow(RHO, 4928) == \pow(RHO, 4926) * \pow(RHO, 2);
    axiom pow_RHO_4930: \pow(RHO, 4930) == \pow(RHO, 4928) * \pow(RHO, 2);
    axiom pow_RHO_4932: \pow(RHO, 4932) == \pow(RHO, 4930) * \pow(RHO, 2);
    axiom pow_RHO_4934: \pow(RHO, 4934) == \pow(RHO, 4932) * \pow(RHO, 2);
    axiom pow_RHO_4936: \pow(RHO, 4936) == \pow(RHO, 4934) * \pow(RHO, 2);
    axiom pow_RHO_4938: \pow(RHO, 4938) == \pow(RHO, 4936) * \pow(RHO, 2);
    axiom pow_RHO_4940: \pow(RHO, 4940) == \pow(RHO, 4938) * \pow(RHO, 2);
    axiom pow_RHO_4942: \pow(RHO, 4942) == \pow(RHO, 4940) * \pow(RHO, 2);
    axiom pow_RHO_4944: \pow(RHO, 4944) == \pow(RHO, 4942) * \pow(RHO, 2);
    axiom pow_RHO_4946: \pow(RHO, 4946) == \pow(RHO, 4944) * \pow(RHO, 2);
    axiom pow_RHO_4948: \pow(RHO, 4948) == \pow(RHO, 4946) * \pow(RHO, 2);
    axiom pow_RHO_4950: \pow(RHO, 4950) == \pow(RHO, 4948) * \pow(RHO, 2);
    axiom pow_RHO_4952: \pow(RHO, 4952) == \pow(RHO, 4950) * \pow(RHO, 2);
    axiom pow_RHO_4954: \pow(RHO, 4954) == \pow(RHO, 4952) * \pow(RHO, 2);
    axiom pow_RHO_4956: \pow(RHO, 4956) == \pow(RHO, 4954) * \pow(RHO, 2);
    axiom pow_RHO_4958: \pow(RHO, 4958) == \pow(RHO, 4956) * \pow(RHO, 2);
    axiom pow_RHO_4960: \pow(RHO, 4960) == \pow(RHO, 4958) * \pow(RHO, 2);
    axiom pow_RHO_4962: \pow(RHO, 4962) == \pow(RHO, 4960) * \pow(RHO, 2);
    axiom pow_RHO_4964: \pow(RHO, 4964) == \pow(RHO, 4962) * \pow(RHO, 2);
    axiom pow_RHO_4966: \pow(RHO, 4966) == \pow(RHO, 4964) * \pow(RHO, 2);
    axiom pow_RHO_4968: \pow(RHO, 4968) == \pow(RHO, 4966) * \pow(RHO, 2);
    axiom pow_RHO_4970: \pow(RHO, 4970) == \pow(RHO, 4968) * \pow(RHO, 2);
    axiom pow_RHO_4972: \pow(RHO, 4972) == \pow(RHO, 4970) * \pow(RHO, 2);
    axiom pow_RHO_4974: \pow(RHO, 4974) == \pow(RHO, 4972) * \pow(RHO, 2);
    axiom pow_RHO_4976: \pow(RHO, 4976) == \pow(RHO, 4974) * \pow(RHO, 2);
    axiom pow_RHO_4978: \pow(RHO, 4978) == \pow(RHO, 4976) * \pow(RHO, 2);
    axiom pow_RHO_4980: \pow(RHO, 4980) == \pow(RHO, 4978) * \pow(RHO, 2);
    axiom pow_RHO_4982: \pow(RHO, 4982) == \pow(RHO, 4980) * \pow(RHO, 2);
    axiom pow_RHO_4984: \pow(RHO, 4984) == \pow(RHO, 4982) * \pow(RHO, 2);
    axiom pow_RHO_4986: \pow(RHO, 4986) == \pow(RHO, 4984) * \pow(RHO, 2);
    axiom pow_RHO_4988: \pow(RHO, 4988) == \pow(RHO, 4986) * \pow(RHO, 2);
    axiom pow_RHO_4990: \pow(RHO, 4990) == \pow(RHO, 4988) * \pow(RHO, 2);
    axiom pow_RHO_4992: \pow(RHO, 4992) == \pow(RHO, 4990) * \pow(RHO, 2);
    axiom pow_RHO_4994: \pow(RHO, 4994) == \pow(RHO, 4992) * \pow(RHO, 2);
    axiom pow_RHO_4996: \pow(RHO, 4996) == \pow(RHO, 4994) * \pow(RHO, 2);
    axiom pow_RHO_4998: \pow(RHO, 4998) == \pow(RHO, 4996) * \pow(RHO, 2);
    axiom pow_RHO_5000: \pow(RHO, 5000) == \pow(RHO, 4998) * \pow(RHO, 2);
    axiom pow_RHO_5002: \pow(RHO, 5002) == \pow(RHO, 5000) * \pow(RHO, 2);
    axiom pow_RHO_5004: \pow(RHO, 5004) == \pow(RHO, 5002) * \pow(RHO, 2);
    axiom pow_RHO_5006: \pow(RHO, 5006) == \pow(RHO, 5004) * \pow(RHO, 2);
    axiom pow_RHO_5008: \pow(RHO, 5008) == \pow(RHO, 5006) * \pow(RHO, 2);
    axiom pow_RHO_5010: \pow(RHO, 5010) == \pow(RHO, 5008) * \pow(RHO, 2);
    axiom pow_RHO_5012: \pow(RHO, 5012) == \pow(RHO, 5010) * \pow(RHO, 2);
    axiom pow_RHO_5014: \pow(RHO, 5014) == \pow(RHO, 5012) * \pow(RHO, 2);
    axiom pow_RHO_5016: \pow(RHO, 5016) == \pow(RHO, 5014) * \pow(RHO, 2);
    axiom pow_RHO_5018: \pow(RHO, 5018) == \pow(RHO, 5016) * \pow(RHO, 2);
    axiom pow_RHO_5020: \pow(RHO, 5020) == \pow(RHO, 5018) * \pow(RHO, 2);
    axiom pow_RHO_5022: \pow(RHO, 5022) == \pow(RHO, 5020) * \pow(RHO, 2);
    axiom pow_RHO_5024: \pow(RHO, 5024) == \pow(RHO, 5022) * \pow(RHO, 2);
    axiom pow_RHO_5026: \pow(RHO, 5026) == \pow(RHO, 5024) * \pow(RHO, 2);
    axiom pow_RHO_5028: \pow(RHO, 5028) == \pow(RHO, 5026) * \pow(RHO, 2);
    axiom pow_RHO_5030: \pow(RHO, 5030) == \pow(RHO, 5028) * \pow(RHO, 2);
    axiom pow_RHO_5032: \pow(RHO, 5032) == \pow(RHO, 5030) * \pow(RHO, 2);
    axiom pow_RHO_5034: \pow(RHO, 5034) == \pow(RHO, 5032) * \pow(RHO, 2);
    axiom pow_RHO_5036: \pow(RHO, 5036) == \pow(RHO, 5034) * \pow(RHO, 2);
    axiom pow_RHO_5038: \pow(RHO, 5038) == \pow(RHO, 5036) * \pow(RHO, 2);
    axiom pow_RHO_5040: \pow(RHO, 5040) == \pow(RHO, 5038) * \pow(RHO, 2);
    axiom pow_RHO_5042: \pow(RHO, 5042) == \pow(RHO, 5040) * \pow(RHO, 2);
    axiom pow_RHO_5044: \pow(RHO, 5044) == \pow(RHO, 5042) * \pow(RHO, 2);
    axiom pow_RHO_5046: \pow(RHO, 5046) == \pow(RHO, 5044) * \pow(RHO, 2);
    axiom pow_RHO_5048: \pow(RHO, 5048) == \pow(RHO, 5046) * \pow(RHO, 2);
    axiom pow_RHO_5050: \pow(RHO, 5050) == \pow(RHO, 5048) * \pow(RHO, 2);
    axiom pow_RHO_5052: \pow(RHO, 5052) == \pow(RHO, 5050) * \pow(RHO, 2);
    axiom pow_RHO_5054: \pow(RHO, 5054) == \pow(RHO, 5052) * \pow(RHO, 2);
    axiom pow_RHO_5056: \pow(RHO, 5056) == \pow(RHO, 5054) * \pow(RHO, 2);
    axiom pow_RHO_5058: \pow(RHO, 5058) == \pow(RHO, 5056) * \pow(RHO, 2);
    axiom pow_RHO_5060: \pow(RHO, 5060) == \pow(RHO, 5058) * \pow(RHO, 2);
    axiom pow_RHO_5062: \pow(RHO, 5062) == \pow(RHO, 5060) * \pow(RHO, 2);
    axiom pow_RHO_5064: \pow(RHO, 5064) == \pow(RHO, 5062) * \pow(RHO, 2);
    axiom pow_RHO_5066: \pow(RHO, 5066) == \pow(RHO, 5064) * \pow(RHO, 2);
    axiom pow_RHO_5068: \pow(RHO, 5068) == \pow(RHO, 5066) * \pow(RHO, 2);
    axiom pow_RHO_5070: \pow(RHO, 5070) == \pow(RHO, 5068) * \pow(RHO, 2);
    axiom pow_RHO_5072: \pow(RHO, 5072) == \pow(RHO, 5070) * \pow(RHO, 2);
    axiom pow_RHO_5074: \pow(RHO, 5074) == \pow(RHO, 5072) * \pow(RHO, 2);
    axiom pow_RHO_5076: \pow(RHO, 5076) == \pow(RHO, 5074) * \pow(RHO, 2);
    axiom pow_RHO_5078: \pow(RHO, 5078) == \pow(RHO, 5076) * \pow(RHO, 2);
    axiom pow_RHO_5080: \pow(RHO, 5080) == \pow(RHO, 5078) * \pow(RHO, 2);
    axiom pow_RHO_5082: \pow(RHO, 5082) == \pow(RHO, 5080) * \pow(RHO, 2);
    axiom pow_RHO_5084: \pow(RHO, 5084) == \pow(RHO, 5082) * \pow(RHO, 2);
    axiom pow_RHO_5086: \pow(RHO, 5086) == \pow(RHO, 5084) * \pow(RHO, 2);
    axiom pow_RHO_5088: \pow(RHO, 5088) == \pow(RHO, 5086) * \pow(RHO, 2);
    axiom pow_RHO_5090: \pow(RHO, 5090) == \pow(RHO, 5088) * \pow(RHO, 2);
    axiom pow_RHO_5092: \pow(RHO, 5092) == \pow(RHO, 5090) * \pow(RHO, 2);
    axiom pow_RHO_5094: \pow(RHO, 5094) == \pow(RHO, 5092) * \pow(RHO, 2);
    axiom pow_RHO_5096: \pow(RHO, 5096) == \pow(RHO, 5094) * \pow(RHO, 2);
    axiom pow_RHO_5098: \pow(RHO, 5098) == \pow(RHO, 5096) * \pow(RHO, 2);
    axiom pow_RHO_5100: \pow(RHO, 5100) == \pow(RHO, 5098) * \pow(RHO, 2);
    axiom pow_RHO_5102: \pow(RHO, 5102) == \pow(RHO, 5100) * \pow(RHO, 2);
    axiom pow_RHO_5104: \pow(RHO, 5104) == \pow(RHO, 5102) * \pow(RHO, 2);
    axiom pow_RHO_5106: \pow(RHO, 5106) == \pow(RHO, 5104) * \pow(RHO, 2);
    axiom pow_RHO_5108: \pow(RHO, 5108) == \pow(RHO, 5106) * \pow(RHO, 2);
    axiom pow_RHO_5110: \pow(RHO, 5110) == \pow(RHO, 5108) * \pow(RHO, 2);
    axiom pow_RHO_5112: \pow(RHO, 5112) == \pow(RHO, 5110) * \pow(RHO, 2);
    axiom pow_RHO_5114: \pow(RHO, 5114) == \pow(RHO, 5112) * \pow(RHO, 2);
    axiom pow_RHO_5116: \pow(RHO, 5116) == \pow(RHO, 5114) * \pow(RHO, 2);
    axiom pow_RHO_5118: \pow(RHO, 5118) == \pow(RHO, 5116) * \pow(RHO, 2);
    axiom pow_RHO_5120: \pow(RHO, 5120) == \pow(RHO, 5118) * \pow(RHO, 2);
    axiom pow_RHO_5122: \pow(RHO, 5122) == \pow(RHO, 5120) * \pow(RHO, 2);
    axiom pow_RHO_5124: \pow(RHO, 5124) == \pow(RHO, 5122) * \pow(RHO, 2);
    axiom pow_RHO_5126: \pow(RHO, 5126) == \pow(RHO, 5124) * \pow(RHO, 2);
    axiom pow_RHO_5128: \pow(RHO, 5128) == \pow(RHO, 5126) * \pow(RHO, 2);
    axiom pow_RHO_5130: \pow(RHO, 5130) == \pow(RHO, 5128) * \pow(RHO, 2);
    axiom pow_RHO_5132: \pow(RHO, 5132) == \pow(RHO, 5130) * \pow(RHO, 2);
    axiom pow_RHO_5134: \pow(RHO, 5134) == \pow(RHO, 5132) * \pow(RHO, 2);
    axiom pow_RHO_5136: \pow(RHO, 5136) == \pow(RHO, 5134) * \pow(RHO, 2);
    axiom pow_RHO_5138: \pow(RHO, 5138) == \pow(RHO, 5136) * \pow(RHO, 2);
    axiom pow_RHO_5140: \pow(RHO, 5140) == \pow(RHO, 5138) * \pow(RHO, 2);
    axiom pow_RHO_5142: \pow(RHO, 5142) == \pow(RHO, 5140) * \pow(RHO, 2);
    axiom pow_RHO_5144: \pow(RHO, 5144) == \pow(RHO, 5142) * \pow(RHO, 2);
    axiom pow_RHO_5146: \pow(RHO, 5146) == \pow(RHO, 5144) * \pow(RHO, 2);
    axiom pow_RHO_5148: \pow(RHO, 5148) == \pow(RHO, 5146) * \pow(RHO, 2);
    axiom pow_RHO_5150: \pow(RHO, 5150) == \pow(RHO, 5148) * \pow(RHO, 2);
    axiom pow_RHO_5152: \pow(RHO, 5152) == \pow(RHO, 5150) * \pow(RHO, 2);
    axiom pow_RHO_5154: \pow(RHO, 5154) == \pow(RHO, 5152) * \pow(RHO, 2);
    axiom pow_RHO_5156: \pow(RHO, 5156) == \pow(RHO, 5154) * \pow(RHO, 2);
    axiom pow_RHO_5158: \pow(RHO, 5158) == \pow(RHO, 5156) * \pow(RHO, 2);
    axiom pow_RHO_5160: \pow(RHO, 5160) == \pow(RHO, 5158) * \pow(RHO, 2);
    axiom pow_RHO_5162: \pow(RHO, 5162) == \pow(RHO, 5160) * \pow(RHO, 2);
    axiom pow_RHO_5164: \pow(RHO, 5164) == \pow(RHO, 5162) * \pow(RHO, 2);
    axiom pow_RHO_5166: \pow(RHO, 5166) == \pow(RHO, 5164) * \pow(RHO, 2);
    axiom pow_RHO_5168: \pow(RHO, 5168) == \pow(RHO, 5166) * \pow(RHO, 2);
    axiom pow_RHO_5170: \pow(RHO, 5170) == \pow(RHO, 5168) * \pow(RHO, 2);
    axiom pow_RHO_5172: \pow(RHO, 5172) == \pow(RHO, 5170) * \pow(RHO, 2);
    axiom pow_RHO_5174: \pow(RHO, 5174) == \pow(RHO, 5172) * \pow(RHO, 2);
    axiom pow_RHO_5176: \pow(RHO, 5176) == \pow(RHO, 5174) * \pow(RHO, 2);
    axiom pow_RHO_5178: \pow(RHO, 5178) == \pow(RHO, 5176) * \pow(RHO, 2);
    axiom pow_RHO_5180: \pow(RHO, 5180) == \pow(RHO, 5178) * \pow(RHO, 2);
    axiom pow_RHO_5182: \pow(RHO, 5182) == \pow(RHO, 5180) * \pow(RHO, 2);
    axiom pow_RHO_5184: \pow(RHO, 5184) == \pow(RHO, 5182) * \pow(RHO, 2);
    axiom pow_RHO_5186: \pow(RHO, 5186) == \pow(RHO, 5184) * \pow(RHO, 2);
    axiom pow_RHO_5188: \pow(RHO, 5188) == \pow(RHO, 5186) * \pow(RHO, 2);
    axiom pow_RHO_5190: \pow(RHO, 5190) == \pow(RHO, 5188) * \pow(RHO, 2);
    axiom pow_RHO_5192: \pow(RHO, 5192) == \pow(RHO, 5190) * \pow(RHO, 2);
    axiom pow_RHO_5194: \pow(RHO, 5194) == \pow(RHO, 5192) * \pow(RHO, 2);
    axiom pow_RHO_5196: \pow(RHO, 5196) == \pow(RHO, 5194) * \pow(RHO, 2);
    axiom pow_RHO_5198: \pow(RHO, 5198) == \pow(RHO, 5196) * \pow(RHO, 2);
    axiom pow_RHO_5200: \pow(RHO, 5200) == \pow(RHO, 5198) * \pow(RHO, 2);
    axiom pow_RHO_5202: \pow(RHO, 5202) == \pow(RHO, 5200) * \pow(RHO, 2);
    axiom pow_RHO_5204: \pow(RHO, 5204) == \pow(RHO, 5202) * \pow(RHO, 2);
    axiom pow_RHO_5206: \pow(RHO, 5206) == \pow(RHO, 5204) * \pow(RHO, 2);
    axiom pow_RHO_5208: \pow(RHO, 5208) == \pow(RHO, 5206) * \pow(RHO, 2);
    axiom pow_RHO_5210: \pow(RHO, 5210) == \pow(RHO, 5208) * \pow(RHO, 2);
    axiom pow_RHO_5212: \pow(RHO, 5212) == \pow(RHO, 5210) * \pow(RHO, 2);
    axiom pow_RHO_5214: \pow(RHO, 5214) == \pow(RHO, 5212) * \pow(RHO, 2);
    axiom pow_RHO_5216: \pow(RHO, 5216) == \pow(RHO, 5214) * \pow(RHO, 2);
    axiom pow_RHO_5218: \pow(RHO, 5218) == \pow(RHO, 5216) * \pow(RHO, 2);
    axiom pow_RHO_5220: \pow(RHO, 5220) == \pow(RHO, 5218) * \pow(RHO, 2);
    axiom pow_RHO_5222: \pow(RHO, 5222) == \pow(RHO, 5220) * \pow(RHO, 2);
    axiom pow_RHO_5224: \pow(RHO, 5224) == \pow(RHO, 5222) * \pow(RHO, 2);
    axiom pow_RHO_5226: \pow(RHO, 5226) == \pow(RHO, 5224) * \pow(RHO, 2);
    axiom pow_RHO_5228: \pow(RHO, 5228) == \pow(RHO, 5226) * \pow(RHO, 2);
    axiom pow_RHO_5230: \pow(RHO, 5230) == \pow(RHO, 5228) * \pow(RHO, 2);
    axiom pow_RHO_5232: \pow(RHO, 5232) == \pow(RHO, 5230) * \pow(RHO, 2);
    axiom pow_RHO_5234: \pow(RHO, 5234) == \pow(RHO, 5232) * \pow(RHO, 2);
    axiom pow_RHO_5236: \pow(RHO, 5236) == \pow(RHO, 5234) * \pow(RHO, 2);
    axiom pow_RHO_5238: \pow(RHO, 5238) == \pow(RHO, 5236) * \pow(RHO, 2);
    axiom pow_RHO_5240: \pow(RHO, 5240) == \pow(RHO, 5238) * \pow(RHO, 2);
    axiom pow_RHO_5242: \pow(RHO, 5242) == \pow(RHO, 5240) * \pow(RHO, 2);
    axiom pow_RHO_5244: \pow(RHO, 5244) == \pow(RHO, 5242) * \pow(RHO, 2);
    axiom pow_RHO_5246: \pow(RHO, 5246) == \pow(RHO, 5244) * \pow(RHO, 2);
    axiom pow_RHO_5248: \pow(RHO, 5248) == \pow(RHO, 5246) * \pow(RHO, 2);
    axiom pow_RHO_5250: \pow(RHO, 5250) == \pow(RHO, 5248) * \pow(RHO, 2);
    axiom pow_RHO_5252: \pow(RHO, 5252) == \pow(RHO, 5250) * \pow(RHO, 2);
    axiom pow_RHO_5254: \pow(RHO, 5254) == \pow(RHO, 5252) * \pow(RHO, 2);
    axiom pow_RHO_5256: \pow(RHO, 5256) == \pow(RHO, 5254) * \pow(RHO, 2);
    axiom pow_RHO_5258: \pow(RHO, 5258) == \pow(RHO, 5256) * \pow(RHO, 2);
    axiom pow_RHO_5260: \pow(RHO, 5260) == \pow(RHO, 5258) * \pow(RHO, 2);
    axiom pow_RHO_5262: \pow(RHO, 5262) == \pow(RHO, 5260) * \pow(RHO, 2);
    axiom pow_RHO_5264: \pow(RHO, 5264) == \pow(RHO, 5262) * \pow(RHO, 2);
    axiom pow_RHO_5266: \pow(RHO, 5266) == \pow(RHO, 5264) * \pow(RHO, 2);
    axiom pow_RHO_5268: \pow(RHO, 5268) == \pow(RHO, 5266) * \pow(RHO, 2);
    axiom pow_RHO_5270: \pow(RHO, 5270) == \pow(RHO, 5268) * \pow(RHO, 2);
    axiom pow_RHO_5272: \pow(RHO, 5272) == \pow(RHO, 5270) * \pow(RHO, 2);
    axiom pow_RHO_5274: \pow(RHO, 5274) == \pow(RHO, 5272) * \pow(RHO, 2);
    axiom pow_RHO_5276: \pow(RHO, 5276) == \pow(RHO, 5274) * \pow(RHO, 2);
    axiom pow_RHO_5278: \pow(RHO, 5278) == \pow(RHO, 5276) * \pow(RHO, 2);
    axiom pow_RHO_5280: \pow(RHO, 5280) == \pow(RHO, 5278) * \pow(RHO, 2);
    axiom pow_RHO_5282: \pow(RHO, 5282) == \pow(RHO, 5280) * \pow(RHO, 2);
    axiom pow_RHO_5284: \pow(RHO, 5284) == \pow(RHO, 5282) * \pow(RHO, 2);
    axiom pow_RHO_5286: \pow(RHO, 5286) == \pow(RHO, 5284) * \pow(RHO, 2);
    axiom pow_RHO_5288: \pow(RHO, 5288) == \pow(RHO, 5286) * \pow(RHO, 2);
    axiom pow_RHO_5290: \pow(RHO, 5290) == \pow(RHO, 5288) * \pow(RHO, 2);
    axiom pow_RHO_5292: \pow(RHO, 5292) == \pow(RHO, 5290) * \pow(RHO, 2);
    axiom pow_RHO_5294: \pow(RHO, 5294) == \pow(RHO, 5292) * \pow(RHO, 2);
    axiom pow_RHO_5296: \pow(RHO, 5296) == \pow(RHO, 5294) * \pow(RHO, 2);
    axiom pow_RHO_5298: \pow(RHO, 5298) == \pow(RHO, 5296) * \pow(RHO, 2);
    axiom pow_RHO_5300: \pow(RHO, 5300) == \pow(RHO, 5298) * \pow(RHO, 2);
    axiom pow_RHO_5302: \pow(RHO, 5302) == \pow(RHO, 5300) * \pow(RHO, 2);
    axiom pow_RHO_5304: \pow(RHO, 5304) == \pow(RHO, 5302) * \pow(RHO, 2);
    axiom pow_RHO_5306: \pow(RHO, 5306) == \pow(RHO, 5304) * \pow(RHO, 2);
    axiom pow_RHO_5308: \pow(RHO, 5308) == \pow(RHO, 5306) * \pow(RHO, 2);
    axiom pow_RHO_5310: \pow(RHO, 5310) == \pow(RHO, 5308) * \pow(RHO, 2);
    axiom pow_RHO_5312: \pow(RHO, 5312) == \pow(RHO, 5310) * \pow(RHO, 2);
    axiom pow_RHO_5314: \pow(RHO, 5314) == \pow(RHO, 5312) * \pow(RHO, 2);
    axiom pow_RHO_5316: \pow(RHO, 5316) == \pow(RHO, 5314) * \pow(RHO, 2);
    axiom pow_RHO_5318: \pow(RHO, 5318) == \pow(RHO, 5316) * \pow(RHO, 2);
    axiom pow_RHO_5320: \pow(RHO, 5320) == \pow(RHO, 5318) * \pow(RHO, 2);
    axiom pow_RHO_5322: \pow(RHO, 5322) == \pow(RHO, 5320) * \pow(RHO, 2);
    axiom pow_RHO_5324: \pow(RHO, 5324) == \pow(RHO, 5322) * \pow(RHO, 2);
    axiom pow_RHO_5326: \pow(RHO, 5326) == \pow(RHO, 5324) * \pow(RHO, 2);
    axiom pow_RHO_5328: \pow(RHO, 5328) == \pow(RHO, 5326) * \pow(RHO, 2);
    axiom pow_RHO_5330: \pow(RHO, 5330) == \pow(RHO, 5328) * \pow(RHO, 2);
    axiom pow_RHO_5332: \pow(RHO, 5332) == \pow(RHO, 5330) * \pow(RHO, 2);
    axiom pow_RHO_5334: \pow(RHO, 5334) == \pow(RHO, 5332) * \pow(RHO, 2);
    axiom pow_RHO_5336: \pow(RHO, 5336) == \pow(RHO, 5334) * \pow(RHO, 2);
    axiom pow_RHO_5338: \pow(RHO, 5338) == \pow(RHO, 5336) * \pow(RHO, 2);
    axiom pow_RHO_5340: \pow(RHO, 5340) == \pow(RHO, 5338) * \pow(RHO, 2);
    axiom pow_RHO_5342: \pow(RHO, 5342) == \pow(RHO, 5340) * \pow(RHO, 2);
    axiom pow_RHO_5344: \pow(RHO, 5344) == \pow(RHO, 5342) * \pow(RHO, 2);
    axiom pow_RHO_5346: \pow(RHO, 5346) == \pow(RHO, 5344) * \pow(RHO, 2);
    axiom pow_RHO_5348: \pow(RHO, 5348) == \pow(RHO, 5346) * \pow(RHO, 2);
    axiom pow_RHO_5350: \pow(RHO, 5350) == \pow(RHO, 5348) * \pow(RHO, 2);
    axiom pow_RHO_5352: \pow(RHO, 5352) == \pow(RHO, 5350) * \pow(RHO, 2);
    axiom pow_RHO_5354: \pow(RHO, 5354) == \pow(RHO, 5352) * \pow(RHO, 2);
    axiom pow_RHO_5356: \pow(RHO, 5356) == \pow(RHO, 5354) * \pow(RHO, 2);
    axiom pow_RHO_5358: \pow(RHO, 5358) == \pow(RHO, 5356) * \pow(RHO, 2);
    axiom pow_RHO_5360: \pow(RHO, 5360) == \pow(RHO, 5358) * \pow(RHO, 2);
    axiom pow_RHO_5362: \pow(RHO, 5362) == \pow(RHO, 5360) * \pow(RHO, 2);
    axiom pow_RHO_5364: \pow(RHO, 5364) == \pow(RHO, 5362) * \pow(RHO, 2);
    axiom pow_RHO_5366: \pow(RHO, 5366) == \pow(RHO, 5364) * \pow(RHO, 2);
    axiom pow_RHO_5368: \pow(RHO, 5368) == \pow(RHO, 5366) * \pow(RHO, 2);
    axiom pow_RHO_5370: \pow(RHO, 5370) == \pow(RHO, 5368) * \pow(RHO, 2);
    axiom pow_RHO_5372: \pow(RHO, 5372) == \pow(RHO, 5370) * \pow(RHO, 2);
    axiom pow_RHO_5374: \pow(RHO, 5374) == \pow(RHO, 5372) * \pow(RHO, 2);
    axiom pow_RHO_5376: \pow(RHO, 5376) == \pow(RHO, 5374) * \pow(RHO, 2);
    axiom pow_RHO_5378: \pow(RHO, 5378) == \pow(RHO, 5376) * \pow(RHO, 2);
    axiom pow_RHO_5380: \pow(RHO, 5380) == \pow(RHO, 5378) * \pow(RHO, 2);
    axiom pow_RHO_5382: \pow(RHO, 5382) == \pow(RHO, 5380) * \pow(RHO, 2);
    axiom pow_RHO_5384: \pow(RHO, 5384) == \pow(RHO, 5382) * \pow(RHO, 2);
    axiom pow_RHO_5386: \pow(RHO, 5386) == \pow(RHO, 5384) * \pow(RHO, 2);
    axiom pow_RHO_5388: \pow(RHO, 5388) == \pow(RHO, 5386) * \pow(RHO, 2);
    axiom pow_RHO_5390: \pow(RHO, 5390) == \pow(RHO, 5388) * \pow(RHO, 2);
    axiom pow_RHO_5392: \pow(RHO, 5392) == \pow(RHO, 5390) * \pow(RHO, 2);
    axiom pow_RHO_5394: \pow(RHO, 5394) == \pow(RHO, 5392) * \pow(RHO, 2);
}
*/

/*@ lemma N_IT_sufficient:
    \pow(RHO, N_IT) * mu_max
    + SQRTN * EPS_FP * (1 - \pow(RHO, N_IT)) / (1 - RHO)
    <= TOL;
*/

typedef struct { double x1; double x2; double x3; } vec3;

/*@
    logic real step1(real e1, real e2, real e3)
        = e1 - ALPHA*(Q_1_1*e1 + Q_1_2*e2 + Q_1_3*e3);
    logic real step2(real e1, real e2, real e3)
        = e2 - ALPHA*(Q_1_2*e1 + Q_2_2*e2 + Q_2_3*e3);
    logic real step3(real e1, real e2, real e3)
        = e3 - ALPHA*(Q_1_3*e1 + Q_2_3*e2 + Q_3_3*e3);
*/

/*@ axiomatic CoupledGDContraction {
  lemma one_step_contraction_norm:
    \forall real e1, real e2, real e3;
      norm(step1(e1, e2, e3), step2(e1, e2, e3), step3(e1, e2, e3))
        <= RHO_best * norm(e1, e2, e3);
}
*/

/*@
  requires mu >= 0.0;
  requires 0 <= N_IT;
  requires mu <= mu_max;
  requires Q_1_1*x1_opt + Q_1_2*x2_opt + Q_1_3*x3_opt + P1 == 0.0;
  requires Q_1_2*x1_opt + Q_2_2*x2_opt + Q_2_3*x3_opt + P2 == 0.0;
  requires Q_1_3*x1_opt + Q_2_3*x2_opt + Q_3_3*x3_opt + P3 == 0.0;
  requires norm(x1_init - x1_opt, x2_init - x2_opt, x3_init - x3_opt) <= mu;
  requires \pow(RHO, N_IT) * mu + SQRTN * EPS_FP * (1 - \pow(RHO, N_IT)) / (1 - RHO) <= TOL;
  assigns  \nothing;
  ensures norm(\result.x1 - x1_opt, \result.x2 - x2_opt, \result.x3 - x3_opt)
          <= \pow(RHO, N_IT) * mu + SQRTN * EPS_FP * (1 - \pow(RHO, N_IT)) / (1 - RHO);
  ensures norm(\result.x1 - x1_opt, \result.x2 - x2_opt, \result.x3 - x3_opt) <= TOL;
*/
vec3 gradient_descent_3x3(double x1_init, double x2_init, double x3_init,
                          double P1, double P2, double P3,
                          double mu) {
  vec3 out;
  double x1 = x1_init, x1_prev = x1_init;
  double x2 = x2_init, x2_prev = x2_init;
  double x3 = x3_init, x3_prev = x3_init;
  //@ ghost double B = mu;

  /*@
    loop invariant 0 <= j <= N_IT;
    loop invariant B >= 0;
    loop invariant B == \pow(RHO, j) * mu + SQRTN * EPS_FP * (1 - \pow(RHO, j)) / (1 - RHO);
    loop invariant norm(x1 - x1_opt, x2 - x2_opt, x3 - x3_opt) <= B;
    loop assigns j, x1, x2, x3, x1_prev, x2_prev, x3_prev, B;
    loop variant N_IT - j;
  */
  for (int j = 0; j < N_IT; j++) {
    x1_prev = x1; x2_prev = x2; x3_prev = x3;
    x1 = x1_prev - ALPHA*(Q_1_1*x1_prev + Q_1_2*x2_prev + Q_1_3*x3_prev + P1);
    x2 = x2_prev - ALPHA*(Q_1_2*x1_prev + Q_2_2*x2_prev + Q_2_3*x3_prev + P2);
    x3 = x3_prev - ALPHA*(Q_1_3*x1_prev + Q_2_3*x2_prev + Q_3_3*x3_prev + P3);


    //@ ghost B = RHO * B + SQRTN * EPS_FP;
  }

  out.x1 = x1;
  out.x2 = x2;
  out.x3 = x3;
  return out;
}
