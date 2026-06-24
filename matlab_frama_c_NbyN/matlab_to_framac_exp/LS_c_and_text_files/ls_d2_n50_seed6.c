#include <math.h>
#define SQRTN 1.7320508075688774

#define mu_max 10
#define EPS_FP 5.1764050000000004e-09
#define TOL 1.0000000000000001e-05
#define N_IT 4633

#define Q_1_1 0.23308669325433118
#define Q_1_2 0
#define Q_1_3 0
#define Q_2_2 10.083772423082451
#define Q_2_3 0
#define Q_3_3 152.30693591257386

#define ALPHA 0.013111313121855961
#define L 152.30693591257386
#define m 0.23308669325433942
#define RHO_best 0.99694724523925782
#define RHO    0.99694724523925782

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
    axiom pow_RHO_4633: \pow(RHO, 4633) == \pow(RHO, 4632) * RHO;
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
