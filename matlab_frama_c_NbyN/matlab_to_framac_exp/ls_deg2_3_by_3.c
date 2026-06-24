#include <math.h>
#define SQRTN 1.7320508075688774

#define mu_max 10
#define EPS_FP 4.5232130000000003e-09
#define TOL 1.0000000000000001e-05
#define N_IT 3423

#define Q_1_1 0.29071706162495137
#define Q_1_2 0
#define Q_1_3 0
#define Q_2_2 12.691702176352583
#define Q_2_3 0
#define Q_3_3 141.30465502529711

#define ALPHA 0.014124755424720003
#define L 141.30465502529711
#define m 0.29071706162496497
#define RHO_best 0.9959096486206056
#define RHO    0.9959096486206056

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
    axiom pow_RHO_2050: \pow(RHO, 2050) == \pow(RHO, 2048) * \pow(RHO, 2);
    axiom pow_RHO_2052: \pow(RHO, 2052) == \pow(RHO, 2050) * \pow(RHO, 2);
    axiom pow_RHO_2054: \pow(RHO, 2054) == \pow(RHO, 2052) * \pow(RHO, 2);
    axiom pow_RHO_2056: \pow(RHO, 2056) == \pow(RHO, 2054) * \pow(RHO, 2);
    axiom pow_RHO_2058: \pow(RHO, 2058) == \pow(RHO, 2056) * \pow(RHO, 2);
    axiom pow_RHO_2060: \pow(RHO, 2060) == \pow(RHO, 2058) * \pow(RHO, 2);
    axiom pow_RHO_2062: \pow(RHO, 2062) == \pow(RHO, 2060) * \pow(RHO, 2);
    axiom pow_RHO_2064: \pow(RHO, 2064) == \pow(RHO, 2062) * \pow(RHO, 2);
    axiom pow_RHO_2066: \pow(RHO, 2066) == \pow(RHO, 2064) * \pow(RHO, 2);
    axiom pow_RHO_2068: \pow(RHO, 2068) == \pow(RHO, 2066) * \pow(RHO, 2);
    axiom pow_RHO_2070: \pow(RHO, 2070) == \pow(RHO, 2068) * \pow(RHO, 2);
    axiom pow_RHO_2072: \pow(RHO, 2072) == \pow(RHO, 2070) * \pow(RHO, 2);
    axiom pow_RHO_2074: \pow(RHO, 2074) == \pow(RHO, 2072) * \pow(RHO, 2);
    axiom pow_RHO_2076: \pow(RHO, 2076) == \pow(RHO, 2074) * \pow(RHO, 2);
    axiom pow_RHO_2078: \pow(RHO, 2078) == \pow(RHO, 2076) * \pow(RHO, 2);
    axiom pow_RHO_2080: \pow(RHO, 2080) == \pow(RHO, 2078) * \pow(RHO, 2);
    axiom pow_RHO_2082: \pow(RHO, 2082) == \pow(RHO, 2080) * \pow(RHO, 2);
    axiom pow_RHO_2084: \pow(RHO, 2084) == \pow(RHO, 2082) * \pow(RHO, 2);
    axiom pow_RHO_2086: \pow(RHO, 2086) == \pow(RHO, 2084) * \pow(RHO, 2);
    axiom pow_RHO_2088: \pow(RHO, 2088) == \pow(RHO, 2086) * \pow(RHO, 2);
    axiom pow_RHO_2090: \pow(RHO, 2090) == \pow(RHO, 2088) * \pow(RHO, 2);
    axiom pow_RHO_2092: \pow(RHO, 2092) == \pow(RHO, 2090) * \pow(RHO, 2);
    axiom pow_RHO_2094: \pow(RHO, 2094) == \pow(RHO, 2092) * \pow(RHO, 2);
    axiom pow_RHO_2096: \pow(RHO, 2096) == \pow(RHO, 2094) * \pow(RHO, 2);
    axiom pow_RHO_2098: \pow(RHO, 2098) == \pow(RHO, 2096) * \pow(RHO, 2);
    axiom pow_RHO_2100: \pow(RHO, 2100) == \pow(RHO, 2098) * \pow(RHO, 2);
    axiom pow_RHO_2102: \pow(RHO, 2102) == \pow(RHO, 2100) * \pow(RHO, 2);
    axiom pow_RHO_2104: \pow(RHO, 2104) == \pow(RHO, 2102) * \pow(RHO, 2);
    axiom pow_RHO_2106: \pow(RHO, 2106) == \pow(RHO, 2104) * \pow(RHO, 2);
    axiom pow_RHO_2108: \pow(RHO, 2108) == \pow(RHO, 2106) * \pow(RHO, 2);
    axiom pow_RHO_2110: \pow(RHO, 2110) == \pow(RHO, 2108) * \pow(RHO, 2);
    axiom pow_RHO_2112: \pow(RHO, 2112) == \pow(RHO, 2110) * \pow(RHO, 2);
    axiom pow_RHO_2114: \pow(RHO, 2114) == \pow(RHO, 2112) * \pow(RHO, 2);
    axiom pow_RHO_2116: \pow(RHO, 2116) == \pow(RHO, 2114) * \pow(RHO, 2);
    axiom pow_RHO_2118: \pow(RHO, 2118) == \pow(RHO, 2116) * \pow(RHO, 2);
    axiom pow_RHO_2120: \pow(RHO, 2120) == \pow(RHO, 2118) * \pow(RHO, 2);
    axiom pow_RHO_2122: \pow(RHO, 2122) == \pow(RHO, 2120) * \pow(RHO, 2);
    axiom pow_RHO_2124: \pow(RHO, 2124) == \pow(RHO, 2122) * \pow(RHO, 2);
    axiom pow_RHO_2126: \pow(RHO, 2126) == \pow(RHO, 2124) * \pow(RHO, 2);
    axiom pow_RHO_2128: \pow(RHO, 2128) == \pow(RHO, 2126) * \pow(RHO, 2);
    axiom pow_RHO_2130: \pow(RHO, 2130) == \pow(RHO, 2128) * \pow(RHO, 2);
    axiom pow_RHO_2132: \pow(RHO, 2132) == \pow(RHO, 2130) * \pow(RHO, 2);
    axiom pow_RHO_2134: \pow(RHO, 2134) == \pow(RHO, 2132) * \pow(RHO, 2);
    axiom pow_RHO_2136: \pow(RHO, 2136) == \pow(RHO, 2134) * \pow(RHO, 2);
    axiom pow_RHO_2138: \pow(RHO, 2138) == \pow(RHO, 2136) * \pow(RHO, 2);
    axiom pow_RHO_2140: \pow(RHO, 2140) == \pow(RHO, 2138) * \pow(RHO, 2);
    axiom pow_RHO_2142: \pow(RHO, 2142) == \pow(RHO, 2140) * \pow(RHO, 2);
    axiom pow_RHO_2144: \pow(RHO, 2144) == \pow(RHO, 2142) * \pow(RHO, 2);
    axiom pow_RHO_2146: \pow(RHO, 2146) == \pow(RHO, 2144) * \pow(RHO, 2);
    axiom pow_RHO_2148: \pow(RHO, 2148) == \pow(RHO, 2146) * \pow(RHO, 2);
    axiom pow_RHO_2150: \pow(RHO, 2150) == \pow(RHO, 2148) * \pow(RHO, 2);
    axiom pow_RHO_2152: \pow(RHO, 2152) == \pow(RHO, 2150) * \pow(RHO, 2);
    axiom pow_RHO_2154: \pow(RHO, 2154) == \pow(RHO, 2152) * \pow(RHO, 2);
    axiom pow_RHO_2156: \pow(RHO, 2156) == \pow(RHO, 2154) * \pow(RHO, 2);
    axiom pow_RHO_2158: \pow(RHO, 2158) == \pow(RHO, 2156) * \pow(RHO, 2);
    axiom pow_RHO_2160: \pow(RHO, 2160) == \pow(RHO, 2158) * \pow(RHO, 2);
    axiom pow_RHO_2162: \pow(RHO, 2162) == \pow(RHO, 2160) * \pow(RHO, 2);
    axiom pow_RHO_2164: \pow(RHO, 2164) == \pow(RHO, 2162) * \pow(RHO, 2);
    axiom pow_RHO_2166: \pow(RHO, 2166) == \pow(RHO, 2164) * \pow(RHO, 2);
    axiom pow_RHO_2168: \pow(RHO, 2168) == \pow(RHO, 2166) * \pow(RHO, 2);
    axiom pow_RHO_2170: \pow(RHO, 2170) == \pow(RHO, 2168) * \pow(RHO, 2);
    axiom pow_RHO_2172: \pow(RHO, 2172) == \pow(RHO, 2170) * \pow(RHO, 2);
    axiom pow_RHO_2174: \pow(RHO, 2174) == \pow(RHO, 2172) * \pow(RHO, 2);
    axiom pow_RHO_2176: \pow(RHO, 2176) == \pow(RHO, 2174) * \pow(RHO, 2);
    axiom pow_RHO_2178: \pow(RHO, 2178) == \pow(RHO, 2176) * \pow(RHO, 2);
    axiom pow_RHO_2180: \pow(RHO, 2180) == \pow(RHO, 2178) * \pow(RHO, 2);
    axiom pow_RHO_2182: \pow(RHO, 2182) == \pow(RHO, 2180) * \pow(RHO, 2);
    axiom pow_RHO_2184: \pow(RHO, 2184) == \pow(RHO, 2182) * \pow(RHO, 2);
    axiom pow_RHO_2186: \pow(RHO, 2186) == \pow(RHO, 2184) * \pow(RHO, 2);
    axiom pow_RHO_2188: \pow(RHO, 2188) == \pow(RHO, 2186) * \pow(RHO, 2);
    axiom pow_RHO_2190: \pow(RHO, 2190) == \pow(RHO, 2188) * \pow(RHO, 2);
    axiom pow_RHO_2192: \pow(RHO, 2192) == \pow(RHO, 2190) * \pow(RHO, 2);
    axiom pow_RHO_2194: \pow(RHO, 2194) == \pow(RHO, 2192) * \pow(RHO, 2);
    axiom pow_RHO_2196: \pow(RHO, 2196) == \pow(RHO, 2194) * \pow(RHO, 2);
    axiom pow_RHO_2198: \pow(RHO, 2198) == \pow(RHO, 2196) * \pow(RHO, 2);
    axiom pow_RHO_2200: \pow(RHO, 2200) == \pow(RHO, 2198) * \pow(RHO, 2);
    axiom pow_RHO_2202: \pow(RHO, 2202) == \pow(RHO, 2200) * \pow(RHO, 2);
    axiom pow_RHO_2204: \pow(RHO, 2204) == \pow(RHO, 2202) * \pow(RHO, 2);
    axiom pow_RHO_2206: \pow(RHO, 2206) == \pow(RHO, 2204) * \pow(RHO, 2);
    axiom pow_RHO_2208: \pow(RHO, 2208) == \pow(RHO, 2206) * \pow(RHO, 2);
    axiom pow_RHO_2210: \pow(RHO, 2210) == \pow(RHO, 2208) * \pow(RHO, 2);
    axiom pow_RHO_2212: \pow(RHO, 2212) == \pow(RHO, 2210) * \pow(RHO, 2);
    axiom pow_RHO_2214: \pow(RHO, 2214) == \pow(RHO, 2212) * \pow(RHO, 2);
    axiom pow_RHO_2216: \pow(RHO, 2216) == \pow(RHO, 2214) * \pow(RHO, 2);
    axiom pow_RHO_2218: \pow(RHO, 2218) == \pow(RHO, 2216) * \pow(RHO, 2);
    axiom pow_RHO_2220: \pow(RHO, 2220) == \pow(RHO, 2218) * \pow(RHO, 2);
    axiom pow_RHO_2222: \pow(RHO, 2222) == \pow(RHO, 2220) * \pow(RHO, 2);
    axiom pow_RHO_2224: \pow(RHO, 2224) == \pow(RHO, 2222) * \pow(RHO, 2);
    axiom pow_RHO_2226: \pow(RHO, 2226) == \pow(RHO, 2224) * \pow(RHO, 2);
    axiom pow_RHO_2228: \pow(RHO, 2228) == \pow(RHO, 2226) * \pow(RHO, 2);
    axiom pow_RHO_2230: \pow(RHO, 2230) == \pow(RHO, 2228) * \pow(RHO, 2);
    axiom pow_RHO_2232: \pow(RHO, 2232) == \pow(RHO, 2230) * \pow(RHO, 2);
    axiom pow_RHO_2234: \pow(RHO, 2234) == \pow(RHO, 2232) * \pow(RHO, 2);
    axiom pow_RHO_2236: \pow(RHO, 2236) == \pow(RHO, 2234) * \pow(RHO, 2);
    axiom pow_RHO_2238: \pow(RHO, 2238) == \pow(RHO, 2236) * \pow(RHO, 2);
    axiom pow_RHO_2240: \pow(RHO, 2240) == \pow(RHO, 2238) * \pow(RHO, 2);
    axiom pow_RHO_2242: \pow(RHO, 2242) == \pow(RHO, 2240) * \pow(RHO, 2);
    axiom pow_RHO_2244: \pow(RHO, 2244) == \pow(RHO, 2242) * \pow(RHO, 2);
    axiom pow_RHO_2246: \pow(RHO, 2246) == \pow(RHO, 2244) * \pow(RHO, 2);
    axiom pow_RHO_2248: \pow(RHO, 2248) == \pow(RHO, 2246) * \pow(RHO, 2);
    axiom pow_RHO_2250: \pow(RHO, 2250) == \pow(RHO, 2248) * \pow(RHO, 2);
    axiom pow_RHO_2252: \pow(RHO, 2252) == \pow(RHO, 2250) * \pow(RHO, 2);
    axiom pow_RHO_2254: \pow(RHO, 2254) == \pow(RHO, 2252) * \pow(RHO, 2);
    axiom pow_RHO_2256: \pow(RHO, 2256) == \pow(RHO, 2254) * \pow(RHO, 2);
    axiom pow_RHO_2258: \pow(RHO, 2258) == \pow(RHO, 2256) * \pow(RHO, 2);
    axiom pow_RHO_2260: \pow(RHO, 2260) == \pow(RHO, 2258) * \pow(RHO, 2);
    axiom pow_RHO_2262: \pow(RHO, 2262) == \pow(RHO, 2260) * \pow(RHO, 2);
    axiom pow_RHO_2264: \pow(RHO, 2264) == \pow(RHO, 2262) * \pow(RHO, 2);
    axiom pow_RHO_2266: \pow(RHO, 2266) == \pow(RHO, 2264) * \pow(RHO, 2);
    axiom pow_RHO_2268: \pow(RHO, 2268) == \pow(RHO, 2266) * \pow(RHO, 2);
    axiom pow_RHO_2270: \pow(RHO, 2270) == \pow(RHO, 2268) * \pow(RHO, 2);
    axiom pow_RHO_2272: \pow(RHO, 2272) == \pow(RHO, 2270) * \pow(RHO, 2);
    axiom pow_RHO_2274: \pow(RHO, 2274) == \pow(RHO, 2272) * \pow(RHO, 2);
    axiom pow_RHO_2276: \pow(RHO, 2276) == \pow(RHO, 2274) * \pow(RHO, 2);
    axiom pow_RHO_2278: \pow(RHO, 2278) == \pow(RHO, 2276) * \pow(RHO, 2);
    axiom pow_RHO_2280: \pow(RHO, 2280) == \pow(RHO, 2278) * \pow(RHO, 2);
    axiom pow_RHO_2282: \pow(RHO, 2282) == \pow(RHO, 2280) * \pow(RHO, 2);
    axiom pow_RHO_2284: \pow(RHO, 2284) == \pow(RHO, 2282) * \pow(RHO, 2);
    axiom pow_RHO_2286: \pow(RHO, 2286) == \pow(RHO, 2284) * \pow(RHO, 2);
    axiom pow_RHO_2288: \pow(RHO, 2288) == \pow(RHO, 2286) * \pow(RHO, 2);
    axiom pow_RHO_2290: \pow(RHO, 2290) == \pow(RHO, 2288) * \pow(RHO, 2);
    axiom pow_RHO_2292: \pow(RHO, 2292) == \pow(RHO, 2290) * \pow(RHO, 2);
    axiom pow_RHO_2294: \pow(RHO, 2294) == \pow(RHO, 2292) * \pow(RHO, 2);
    axiom pow_RHO_2296: \pow(RHO, 2296) == \pow(RHO, 2294) * \pow(RHO, 2);
    axiom pow_RHO_2298: \pow(RHO, 2298) == \pow(RHO, 2296) * \pow(RHO, 2);
    axiom pow_RHO_2300: \pow(RHO, 2300) == \pow(RHO, 2298) * \pow(RHO, 2);
    axiom pow_RHO_2302: \pow(RHO, 2302) == \pow(RHO, 2300) * \pow(RHO, 2);
    axiom pow_RHO_2304: \pow(RHO, 2304) == \pow(RHO, 2302) * \pow(RHO, 2);
    axiom pow_RHO_2306: \pow(RHO, 2306) == \pow(RHO, 2304) * \pow(RHO, 2);
    axiom pow_RHO_2308: \pow(RHO, 2308) == \pow(RHO, 2306) * \pow(RHO, 2);
    axiom pow_RHO_2310: \pow(RHO, 2310) == \pow(RHO, 2308) * \pow(RHO, 2);
    axiom pow_RHO_2312: \pow(RHO, 2312) == \pow(RHO, 2310) * \pow(RHO, 2);
    axiom pow_RHO_2314: \pow(RHO, 2314) == \pow(RHO, 2312) * \pow(RHO, 2);
    axiom pow_RHO_2316: \pow(RHO, 2316) == \pow(RHO, 2314) * \pow(RHO, 2);
    axiom pow_RHO_2318: \pow(RHO, 2318) == \pow(RHO, 2316) * \pow(RHO, 2);
    axiom pow_RHO_2320: \pow(RHO, 2320) == \pow(RHO, 2318) * \pow(RHO, 2);
    axiom pow_RHO_2322: \pow(RHO, 2322) == \pow(RHO, 2320) * \pow(RHO, 2);
    axiom pow_RHO_2324: \pow(RHO, 2324) == \pow(RHO, 2322) * \pow(RHO, 2);
    axiom pow_RHO_2326: \pow(RHO, 2326) == \pow(RHO, 2324) * \pow(RHO, 2);
    axiom pow_RHO_2328: \pow(RHO, 2328) == \pow(RHO, 2326) * \pow(RHO, 2);
    axiom pow_RHO_2330: \pow(RHO, 2330) == \pow(RHO, 2328) * \pow(RHO, 2);
    axiom pow_RHO_2332: \pow(RHO, 2332) == \pow(RHO, 2330) * \pow(RHO, 2);
    axiom pow_RHO_2334: \pow(RHO, 2334) == \pow(RHO, 2332) * \pow(RHO, 2);
    axiom pow_RHO_2336: \pow(RHO, 2336) == \pow(RHO, 2334) * \pow(RHO, 2);
    axiom pow_RHO_2338: \pow(RHO, 2338) == \pow(RHO, 2336) * \pow(RHO, 2);
    axiom pow_RHO_2340: \pow(RHO, 2340) == \pow(RHO, 2338) * \pow(RHO, 2);
    axiom pow_RHO_2342: \pow(RHO, 2342) == \pow(RHO, 2340) * \pow(RHO, 2);
    axiom pow_RHO_2344: \pow(RHO, 2344) == \pow(RHO, 2342) * \pow(RHO, 2);
    axiom pow_RHO_2346: \pow(RHO, 2346) == \pow(RHO, 2344) * \pow(RHO, 2);
    axiom pow_RHO_2348: \pow(RHO, 2348) == \pow(RHO, 2346) * \pow(RHO, 2);
    axiom pow_RHO_2350: \pow(RHO, 2350) == \pow(RHO, 2348) * \pow(RHO, 2);
    axiom pow_RHO_2352: \pow(RHO, 2352) == \pow(RHO, 2350) * \pow(RHO, 2);
    axiom pow_RHO_2354: \pow(RHO, 2354) == \pow(RHO, 2352) * \pow(RHO, 2);
    axiom pow_RHO_2356: \pow(RHO, 2356) == \pow(RHO, 2354) * \pow(RHO, 2);
    axiom pow_RHO_2358: \pow(RHO, 2358) == \pow(RHO, 2356) * \pow(RHO, 2);
    axiom pow_RHO_2360: \pow(RHO, 2360) == \pow(RHO, 2358) * \pow(RHO, 2);
    axiom pow_RHO_2362: \pow(RHO, 2362) == \pow(RHO, 2360) * \pow(RHO, 2);
    axiom pow_RHO_2364: \pow(RHO, 2364) == \pow(RHO, 2362) * \pow(RHO, 2);
    axiom pow_RHO_2366: \pow(RHO, 2366) == \pow(RHO, 2364) * \pow(RHO, 2);
    axiom pow_RHO_2368: \pow(RHO, 2368) == \pow(RHO, 2366) * \pow(RHO, 2);
    axiom pow_RHO_2370: \pow(RHO, 2370) == \pow(RHO, 2368) * \pow(RHO, 2);
    axiom pow_RHO_2372: \pow(RHO, 2372) == \pow(RHO, 2370) * \pow(RHO, 2);
    axiom pow_RHO_2374: \pow(RHO, 2374) == \pow(RHO, 2372) * \pow(RHO, 2);
    axiom pow_RHO_2376: \pow(RHO, 2376) == \pow(RHO, 2374) * \pow(RHO, 2);
    axiom pow_RHO_2378: \pow(RHO, 2378) == \pow(RHO, 2376) * \pow(RHO, 2);
    axiom pow_RHO_2380: \pow(RHO, 2380) == \pow(RHO, 2378) * \pow(RHO, 2);
    axiom pow_RHO_2382: \pow(RHO, 2382) == \pow(RHO, 2380) * \pow(RHO, 2);
    axiom pow_RHO_2384: \pow(RHO, 2384) == \pow(RHO, 2382) * \pow(RHO, 2);
    axiom pow_RHO_2386: \pow(RHO, 2386) == \pow(RHO, 2384) * \pow(RHO, 2);
    axiom pow_RHO_2388: \pow(RHO, 2388) == \pow(RHO, 2386) * \pow(RHO, 2);
    axiom pow_RHO_2390: \pow(RHO, 2390) == \pow(RHO, 2388) * \pow(RHO, 2);
    axiom pow_RHO_2392: \pow(RHO, 2392) == \pow(RHO, 2390) * \pow(RHO, 2);
    axiom pow_RHO_2394: \pow(RHO, 2394) == \pow(RHO, 2392) * \pow(RHO, 2);
    axiom pow_RHO_2396: \pow(RHO, 2396) == \pow(RHO, 2394) * \pow(RHO, 2);
    axiom pow_RHO_2398: \pow(RHO, 2398) == \pow(RHO, 2396) * \pow(RHO, 2);
    axiom pow_RHO_2400: \pow(RHO, 2400) == \pow(RHO, 2398) * \pow(RHO, 2);
    axiom pow_RHO_2402: \pow(RHO, 2402) == \pow(RHO, 2400) * \pow(RHO, 2);
    axiom pow_RHO_2404: \pow(RHO, 2404) == \pow(RHO, 2402) * \pow(RHO, 2);
    axiom pow_RHO_2406: \pow(RHO, 2406) == \pow(RHO, 2404) * \pow(RHO, 2);
    axiom pow_RHO_2408: \pow(RHO, 2408) == \pow(RHO, 2406) * \pow(RHO, 2);
    axiom pow_RHO_2410: \pow(RHO, 2410) == \pow(RHO, 2408) * \pow(RHO, 2);
    axiom pow_RHO_2412: \pow(RHO, 2412) == \pow(RHO, 2410) * \pow(RHO, 2);
    axiom pow_RHO_2414: \pow(RHO, 2414) == \pow(RHO, 2412) * \pow(RHO, 2);
    axiom pow_RHO_2416: \pow(RHO, 2416) == \pow(RHO, 2414) * \pow(RHO, 2);
    axiom pow_RHO_2418: \pow(RHO, 2418) == \pow(RHO, 2416) * \pow(RHO, 2);
    axiom pow_RHO_2420: \pow(RHO, 2420) == \pow(RHO, 2418) * \pow(RHO, 2);
    axiom pow_RHO_2422: \pow(RHO, 2422) == \pow(RHO, 2420) * \pow(RHO, 2);
    axiom pow_RHO_2424: \pow(RHO, 2424) == \pow(RHO, 2422) * \pow(RHO, 2);
    axiom pow_RHO_2426: \pow(RHO, 2426) == \pow(RHO, 2424) * \pow(RHO, 2);
    axiom pow_RHO_2428: \pow(RHO, 2428) == \pow(RHO, 2426) * \pow(RHO, 2);
    axiom pow_RHO_2430: \pow(RHO, 2430) == \pow(RHO, 2428) * \pow(RHO, 2);
    axiom pow_RHO_2432: \pow(RHO, 2432) == \pow(RHO, 2430) * \pow(RHO, 2);
    axiom pow_RHO_2434: \pow(RHO, 2434) == \pow(RHO, 2432) * \pow(RHO, 2);
    axiom pow_RHO_2436: \pow(RHO, 2436) == \pow(RHO, 2434) * \pow(RHO, 2);
    axiom pow_RHO_2438: \pow(RHO, 2438) == \pow(RHO, 2436) * \pow(RHO, 2);
    axiom pow_RHO_2440: \pow(RHO, 2440) == \pow(RHO, 2438) * \pow(RHO, 2);
    axiom pow_RHO_2442: \pow(RHO, 2442) == \pow(RHO, 2440) * \pow(RHO, 2);
    axiom pow_RHO_2444: \pow(RHO, 2444) == \pow(RHO, 2442) * \pow(RHO, 2);
    axiom pow_RHO_2446: \pow(RHO, 2446) == \pow(RHO, 2444) * \pow(RHO, 2);
    axiom pow_RHO_2448: \pow(RHO, 2448) == \pow(RHO, 2446) * \pow(RHO, 2);
    axiom pow_RHO_2450: \pow(RHO, 2450) == \pow(RHO, 2448) * \pow(RHO, 2);
    axiom pow_RHO_2452: \pow(RHO, 2452) == \pow(RHO, 2450) * \pow(RHO, 2);
    axiom pow_RHO_2454: \pow(RHO, 2454) == \pow(RHO, 2452) * \pow(RHO, 2);
    axiom pow_RHO_2456: \pow(RHO, 2456) == \pow(RHO, 2454) * \pow(RHO, 2);
    axiom pow_RHO_2458: \pow(RHO, 2458) == \pow(RHO, 2456) * \pow(RHO, 2);
    axiom pow_RHO_2460: \pow(RHO, 2460) == \pow(RHO, 2458) * \pow(RHO, 2);
    axiom pow_RHO_2462: \pow(RHO, 2462) == \pow(RHO, 2460) * \pow(RHO, 2);
    axiom pow_RHO_2464: \pow(RHO, 2464) == \pow(RHO, 2462) * \pow(RHO, 2);
    axiom pow_RHO_2466: \pow(RHO, 2466) == \pow(RHO, 2464) * \pow(RHO, 2);
    axiom pow_RHO_2468: \pow(RHO, 2468) == \pow(RHO, 2466) * \pow(RHO, 2);
    axiom pow_RHO_2470: \pow(RHO, 2470) == \pow(RHO, 2468) * \pow(RHO, 2);
    axiom pow_RHO_2472: \pow(RHO, 2472) == \pow(RHO, 2470) * \pow(RHO, 2);
    axiom pow_RHO_2474: \pow(RHO, 2474) == \pow(RHO, 2472) * \pow(RHO, 2);
    axiom pow_RHO_2476: \pow(RHO, 2476) == \pow(RHO, 2474) * \pow(RHO, 2);
    axiom pow_RHO_2478: \pow(RHO, 2478) == \pow(RHO, 2476) * \pow(RHO, 2);
    axiom pow_RHO_2480: \pow(RHO, 2480) == \pow(RHO, 2478) * \pow(RHO, 2);
    axiom pow_RHO_2482: \pow(RHO, 2482) == \pow(RHO, 2480) * \pow(RHO, 2);
    axiom pow_RHO_2484: \pow(RHO, 2484) == \pow(RHO, 2482) * \pow(RHO, 2);
    axiom pow_RHO_2486: \pow(RHO, 2486) == \pow(RHO, 2484) * \pow(RHO, 2);
    axiom pow_RHO_2488: \pow(RHO, 2488) == \pow(RHO, 2486) * \pow(RHO, 2);
    axiom pow_RHO_2490: \pow(RHO, 2490) == \pow(RHO, 2488) * \pow(RHO, 2);
    axiom pow_RHO_2492: \pow(RHO, 2492) == \pow(RHO, 2490) * \pow(RHO, 2);
    axiom pow_RHO_2494: \pow(RHO, 2494) == \pow(RHO, 2492) * \pow(RHO, 2);
    axiom pow_RHO_2496: \pow(RHO, 2496) == \pow(RHO, 2494) * \pow(RHO, 2);
    axiom pow_RHO_2498: \pow(RHO, 2498) == \pow(RHO, 2496) * \pow(RHO, 2);
    axiom pow_RHO_2500: \pow(RHO, 2500) == \pow(RHO, 2498) * \pow(RHO, 2);
    axiom pow_RHO_2502: \pow(RHO, 2502) == \pow(RHO, 2500) * \pow(RHO, 2);
    axiom pow_RHO_2504: \pow(RHO, 2504) == \pow(RHO, 2502) * \pow(RHO, 2);
    axiom pow_RHO_2506: \pow(RHO, 2506) == \pow(RHO, 2504) * \pow(RHO, 2);
    axiom pow_RHO_2508: \pow(RHO, 2508) == \pow(RHO, 2506) * \pow(RHO, 2);
    axiom pow_RHO_2510: \pow(RHO, 2510) == \pow(RHO, 2508) * \pow(RHO, 2);
    axiom pow_RHO_2512: \pow(RHO, 2512) == \pow(RHO, 2510) * \pow(RHO, 2);
    axiom pow_RHO_2514: \pow(RHO, 2514) == \pow(RHO, 2512) * \pow(RHO, 2);
    axiom pow_RHO_2516: \pow(RHO, 2516) == \pow(RHO, 2514) * \pow(RHO, 2);
    axiom pow_RHO_2518: \pow(RHO, 2518) == \pow(RHO, 2516) * \pow(RHO, 2);
    axiom pow_RHO_2520: \pow(RHO, 2520) == \pow(RHO, 2518) * \pow(RHO, 2);
    axiom pow_RHO_2522: \pow(RHO, 2522) == \pow(RHO, 2520) * \pow(RHO, 2);
    axiom pow_RHO_2524: \pow(RHO, 2524) == \pow(RHO, 2522) * \pow(RHO, 2);
    axiom pow_RHO_2526: \pow(RHO, 2526) == \pow(RHO, 2524) * \pow(RHO, 2);
    axiom pow_RHO_2528: \pow(RHO, 2528) == \pow(RHO, 2526) * \pow(RHO, 2);
    axiom pow_RHO_2530: \pow(RHO, 2530) == \pow(RHO, 2528) * \pow(RHO, 2);
    axiom pow_RHO_2532: \pow(RHO, 2532) == \pow(RHO, 2530) * \pow(RHO, 2);
    axiom pow_RHO_2534: \pow(RHO, 2534) == \pow(RHO, 2532) * \pow(RHO, 2);
    axiom pow_RHO_2536: \pow(RHO, 2536) == \pow(RHO, 2534) * \pow(RHO, 2);
    axiom pow_RHO_2538: \pow(RHO, 2538) == \pow(RHO, 2536) * \pow(RHO, 2);
    axiom pow_RHO_2540: \pow(RHO, 2540) == \pow(RHO, 2538) * \pow(RHO, 2);
    axiom pow_RHO_2542: \pow(RHO, 2542) == \pow(RHO, 2540) * \pow(RHO, 2);
    axiom pow_RHO_2544: \pow(RHO, 2544) == \pow(RHO, 2542) * \pow(RHO, 2);
    axiom pow_RHO_2546: \pow(RHO, 2546) == \pow(RHO, 2544) * \pow(RHO, 2);
    axiom pow_RHO_2548: \pow(RHO, 2548) == \pow(RHO, 2546) * \pow(RHO, 2);
    axiom pow_RHO_2550: \pow(RHO, 2550) == \pow(RHO, 2548) * \pow(RHO, 2);
    axiom pow_RHO_2552: \pow(RHO, 2552) == \pow(RHO, 2550) * \pow(RHO, 2);
    axiom pow_RHO_2554: \pow(RHO, 2554) == \pow(RHO, 2552) * \pow(RHO, 2);
    axiom pow_RHO_2556: \pow(RHO, 2556) == \pow(RHO, 2554) * \pow(RHO, 2);
    axiom pow_RHO_2558: \pow(RHO, 2558) == \pow(RHO, 2556) * \pow(RHO, 2);
    axiom pow_RHO_2560: \pow(RHO, 2560) == \pow(RHO, 2558) * \pow(RHO, 2);
    axiom pow_RHO_2562: \pow(RHO, 2562) == \pow(RHO, 2560) * \pow(RHO, 2);
    axiom pow_RHO_2564: \pow(RHO, 2564) == \pow(RHO, 2562) * \pow(RHO, 2);
    axiom pow_RHO_2566: \pow(RHO, 2566) == \pow(RHO, 2564) * \pow(RHO, 2);
    axiom pow_RHO_2568: \pow(RHO, 2568) == \pow(RHO, 2566) * \pow(RHO, 2);
    axiom pow_RHO_2570: \pow(RHO, 2570) == \pow(RHO, 2568) * \pow(RHO, 2);
    axiom pow_RHO_2572: \pow(RHO, 2572) == \pow(RHO, 2570) * \pow(RHO, 2);
    axiom pow_RHO_2574: \pow(RHO, 2574) == \pow(RHO, 2572) * \pow(RHO, 2);
    axiom pow_RHO_2576: \pow(RHO, 2576) == \pow(RHO, 2574) * \pow(RHO, 2);
    axiom pow_RHO_2578: \pow(RHO, 2578) == \pow(RHO, 2576) * \pow(RHO, 2);
    axiom pow_RHO_2580: \pow(RHO, 2580) == \pow(RHO, 2578) * \pow(RHO, 2);
    axiom pow_RHO_2582: \pow(RHO, 2582) == \pow(RHO, 2580) * \pow(RHO, 2);
    axiom pow_RHO_2584: \pow(RHO, 2584) == \pow(RHO, 2582) * \pow(RHO, 2);
    axiom pow_RHO_2586: \pow(RHO, 2586) == \pow(RHO, 2584) * \pow(RHO, 2);
    axiom pow_RHO_2588: \pow(RHO, 2588) == \pow(RHO, 2586) * \pow(RHO, 2);
    axiom pow_RHO_2590: \pow(RHO, 2590) == \pow(RHO, 2588) * \pow(RHO, 2);
    axiom pow_RHO_2592: \pow(RHO, 2592) == \pow(RHO, 2590) * \pow(RHO, 2);
    axiom pow_RHO_2594: \pow(RHO, 2594) == \pow(RHO, 2592) * \pow(RHO, 2);
    axiom pow_RHO_2596: \pow(RHO, 2596) == \pow(RHO, 2594) * \pow(RHO, 2);
    axiom pow_RHO_2598: \pow(RHO, 2598) == \pow(RHO, 2596) * \pow(RHO, 2);
    axiom pow_RHO_2600: \pow(RHO, 2600) == \pow(RHO, 2598) * \pow(RHO, 2);
    axiom pow_RHO_2602: \pow(RHO, 2602) == \pow(RHO, 2600) * \pow(RHO, 2);
    axiom pow_RHO_2604: \pow(RHO, 2604) == \pow(RHO, 2602) * \pow(RHO, 2);
    axiom pow_RHO_2606: \pow(RHO, 2606) == \pow(RHO, 2604) * \pow(RHO, 2);
    axiom pow_RHO_2608: \pow(RHO, 2608) == \pow(RHO, 2606) * \pow(RHO, 2);
    axiom pow_RHO_2610: \pow(RHO, 2610) == \pow(RHO, 2608) * \pow(RHO, 2);
    axiom pow_RHO_2612: \pow(RHO, 2612) == \pow(RHO, 2610) * \pow(RHO, 2);
    axiom pow_RHO_2614: \pow(RHO, 2614) == \pow(RHO, 2612) * \pow(RHO, 2);
    axiom pow_RHO_2616: \pow(RHO, 2616) == \pow(RHO, 2614) * \pow(RHO, 2);
    axiom pow_RHO_2618: \pow(RHO, 2618) == \pow(RHO, 2616) * \pow(RHO, 2);
    axiom pow_RHO_2620: \pow(RHO, 2620) == \pow(RHO, 2618) * \pow(RHO, 2);
    axiom pow_RHO_2622: \pow(RHO, 2622) == \pow(RHO, 2620) * \pow(RHO, 2);
    axiom pow_RHO_2624: \pow(RHO, 2624) == \pow(RHO, 2622) * \pow(RHO, 2);
    axiom pow_RHO_2626: \pow(RHO, 2626) == \pow(RHO, 2624) * \pow(RHO, 2);
    axiom pow_RHO_2628: \pow(RHO, 2628) == \pow(RHO, 2626) * \pow(RHO, 2);
    axiom pow_RHO_2630: \pow(RHO, 2630) == \pow(RHO, 2628) * \pow(RHO, 2);
    axiom pow_RHO_2632: \pow(RHO, 2632) == \pow(RHO, 2630) * \pow(RHO, 2);
    axiom pow_RHO_2634: \pow(RHO, 2634) == \pow(RHO, 2632) * \pow(RHO, 2);
    axiom pow_RHO_2636: \pow(RHO, 2636) == \pow(RHO, 2634) * \pow(RHO, 2);
    axiom pow_RHO_2638: \pow(RHO, 2638) == \pow(RHO, 2636) * \pow(RHO, 2);
    axiom pow_RHO_2640: \pow(RHO, 2640) == \pow(RHO, 2638) * \pow(RHO, 2);
    axiom pow_RHO_2642: \pow(RHO, 2642) == \pow(RHO, 2640) * \pow(RHO, 2);
    axiom pow_RHO_2644: \pow(RHO, 2644) == \pow(RHO, 2642) * \pow(RHO, 2);
    axiom pow_RHO_2646: \pow(RHO, 2646) == \pow(RHO, 2644) * \pow(RHO, 2);
    axiom pow_RHO_2648: \pow(RHO, 2648) == \pow(RHO, 2646) * \pow(RHO, 2);
    axiom pow_RHO_2650: \pow(RHO, 2650) == \pow(RHO, 2648) * \pow(RHO, 2);
    axiom pow_RHO_2652: \pow(RHO, 2652) == \pow(RHO, 2650) * \pow(RHO, 2);
    axiom pow_RHO_2654: \pow(RHO, 2654) == \pow(RHO, 2652) * \pow(RHO, 2);
    axiom pow_RHO_2656: \pow(RHO, 2656) == \pow(RHO, 2654) * \pow(RHO, 2);
    axiom pow_RHO_2658: \pow(RHO, 2658) == \pow(RHO, 2656) * \pow(RHO, 2);
    axiom pow_RHO_2660: \pow(RHO, 2660) == \pow(RHO, 2658) * \pow(RHO, 2);
    axiom pow_RHO_2662: \pow(RHO, 2662) == \pow(RHO, 2660) * \pow(RHO, 2);
    axiom pow_RHO_2664: \pow(RHO, 2664) == \pow(RHO, 2662) * \pow(RHO, 2);
    axiom pow_RHO_2666: \pow(RHO, 2666) == \pow(RHO, 2664) * \pow(RHO, 2);
    axiom pow_RHO_2668: \pow(RHO, 2668) == \pow(RHO, 2666) * \pow(RHO, 2);
    axiom pow_RHO_2670: \pow(RHO, 2670) == \pow(RHO, 2668) * \pow(RHO, 2);
    axiom pow_RHO_2672: \pow(RHO, 2672) == \pow(RHO, 2670) * \pow(RHO, 2);
    axiom pow_RHO_2674: \pow(RHO, 2674) == \pow(RHO, 2672) * \pow(RHO, 2);
    axiom pow_RHO_2676: \pow(RHO, 2676) == \pow(RHO, 2674) * \pow(RHO, 2);
    axiom pow_RHO_2678: \pow(RHO, 2678) == \pow(RHO, 2676) * \pow(RHO, 2);
    axiom pow_RHO_2680: \pow(RHO, 2680) == \pow(RHO, 2678) * \pow(RHO, 2);
    axiom pow_RHO_2682: \pow(RHO, 2682) == \pow(RHO, 2680) * \pow(RHO, 2);
    axiom pow_RHO_2684: \pow(RHO, 2684) == \pow(RHO, 2682) * \pow(RHO, 2);
    axiom pow_RHO_2686: \pow(RHO, 2686) == \pow(RHO, 2684) * \pow(RHO, 2);
    axiom pow_RHO_2688: \pow(RHO, 2688) == \pow(RHO, 2686) * \pow(RHO, 2);
    axiom pow_RHO_2690: \pow(RHO, 2690) == \pow(RHO, 2688) * \pow(RHO, 2);
    axiom pow_RHO_2692: \pow(RHO, 2692) == \pow(RHO, 2690) * \pow(RHO, 2);
    axiom pow_RHO_2694: \pow(RHO, 2694) == \pow(RHO, 2692) * \pow(RHO, 2);
    axiom pow_RHO_2696: \pow(RHO, 2696) == \pow(RHO, 2694) * \pow(RHO, 2);
    axiom pow_RHO_2698: \pow(RHO, 2698) == \pow(RHO, 2696) * \pow(RHO, 2);
    axiom pow_RHO_2700: \pow(RHO, 2700) == \pow(RHO, 2698) * \pow(RHO, 2);
    axiom pow_RHO_2702: \pow(RHO, 2702) == \pow(RHO, 2700) * \pow(RHO, 2);
    axiom pow_RHO_2704: \pow(RHO, 2704) == \pow(RHO, 2702) * \pow(RHO, 2);
    axiom pow_RHO_2706: \pow(RHO, 2706) == \pow(RHO, 2704) * \pow(RHO, 2);
    axiom pow_RHO_2708: \pow(RHO, 2708) == \pow(RHO, 2706) * \pow(RHO, 2);
    axiom pow_RHO_2710: \pow(RHO, 2710) == \pow(RHO, 2708) * \pow(RHO, 2);
    axiom pow_RHO_2712: \pow(RHO, 2712) == \pow(RHO, 2710) * \pow(RHO, 2);
    axiom pow_RHO_2714: \pow(RHO, 2714) == \pow(RHO, 2712) * \pow(RHO, 2);
    axiom pow_RHO_2716: \pow(RHO, 2716) == \pow(RHO, 2714) * \pow(RHO, 2);
    axiom pow_RHO_2718: \pow(RHO, 2718) == \pow(RHO, 2716) * \pow(RHO, 2);
    axiom pow_RHO_2720: \pow(RHO, 2720) == \pow(RHO, 2718) * \pow(RHO, 2);
    axiom pow_RHO_2722: \pow(RHO, 2722) == \pow(RHO, 2720) * \pow(RHO, 2);
    axiom pow_RHO_2724: \pow(RHO, 2724) == \pow(RHO, 2722) * \pow(RHO, 2);
    axiom pow_RHO_2726: \pow(RHO, 2726) == \pow(RHO, 2724) * \pow(RHO, 2);
    axiom pow_RHO_2728: \pow(RHO, 2728) == \pow(RHO, 2726) * \pow(RHO, 2);
    axiom pow_RHO_2730: \pow(RHO, 2730) == \pow(RHO, 2728) * \pow(RHO, 2);
    axiom pow_RHO_2732: \pow(RHO, 2732) == \pow(RHO, 2730) * \pow(RHO, 2);
    axiom pow_RHO_2734: \pow(RHO, 2734) == \pow(RHO, 2732) * \pow(RHO, 2);
    axiom pow_RHO_2736: \pow(RHO, 2736) == \pow(RHO, 2734) * \pow(RHO, 2);
    axiom pow_RHO_2738: \pow(RHO, 2738) == \pow(RHO, 2736) * \pow(RHO, 2);
    axiom pow_RHO_2740: \pow(RHO, 2740) == \pow(RHO, 2738) * \pow(RHO, 2);
    axiom pow_RHO_2742: \pow(RHO, 2742) == \pow(RHO, 2740) * \pow(RHO, 2);
    axiom pow_RHO_2744: \pow(RHO, 2744) == \pow(RHO, 2742) * \pow(RHO, 2);
    axiom pow_RHO_2746: \pow(RHO, 2746) == \pow(RHO, 2744) * \pow(RHO, 2);
    axiom pow_RHO_2748: \pow(RHO, 2748) == \pow(RHO, 2746) * \pow(RHO, 2);
    axiom pow_RHO_2750: \pow(RHO, 2750) == \pow(RHO, 2748) * \pow(RHO, 2);
    axiom pow_RHO_2752: \pow(RHO, 2752) == \pow(RHO, 2750) * \pow(RHO, 2);
    axiom pow_RHO_2754: \pow(RHO, 2754) == \pow(RHO, 2752) * \pow(RHO, 2);
    axiom pow_RHO_2756: \pow(RHO, 2756) == \pow(RHO, 2754) * \pow(RHO, 2);
    axiom pow_RHO_2758: \pow(RHO, 2758) == \pow(RHO, 2756) * \pow(RHO, 2);
    axiom pow_RHO_2760: \pow(RHO, 2760) == \pow(RHO, 2758) * \pow(RHO, 2);
    axiom pow_RHO_2762: \pow(RHO, 2762) == \pow(RHO, 2760) * \pow(RHO, 2);
    axiom pow_RHO_2764: \pow(RHO, 2764) == \pow(RHO, 2762) * \pow(RHO, 2);
    axiom pow_RHO_2766: \pow(RHO, 2766) == \pow(RHO, 2764) * \pow(RHO, 2);
    axiom pow_RHO_2768: \pow(RHO, 2768) == \pow(RHO, 2766) * \pow(RHO, 2);
    axiom pow_RHO_2770: \pow(RHO, 2770) == \pow(RHO, 2768) * \pow(RHO, 2);
    axiom pow_RHO_2772: \pow(RHO, 2772) == \pow(RHO, 2770) * \pow(RHO, 2);
    axiom pow_RHO_2774: \pow(RHO, 2774) == \pow(RHO, 2772) * \pow(RHO, 2);
    axiom pow_RHO_2776: \pow(RHO, 2776) == \pow(RHO, 2774) * \pow(RHO, 2);
    axiom pow_RHO_2778: \pow(RHO, 2778) == \pow(RHO, 2776) * \pow(RHO, 2);
    axiom pow_RHO_2780: \pow(RHO, 2780) == \pow(RHO, 2778) * \pow(RHO, 2);
    axiom pow_RHO_2782: \pow(RHO, 2782) == \pow(RHO, 2780) * \pow(RHO, 2);
    axiom pow_RHO_2784: \pow(RHO, 2784) == \pow(RHO, 2782) * \pow(RHO, 2);
    axiom pow_RHO_2786: \pow(RHO, 2786) == \pow(RHO, 2784) * \pow(RHO, 2);
    axiom pow_RHO_2788: \pow(RHO, 2788) == \pow(RHO, 2786) * \pow(RHO, 2);
    axiom pow_RHO_2790: \pow(RHO, 2790) == \pow(RHO, 2788) * \pow(RHO, 2);
    axiom pow_RHO_2792: \pow(RHO, 2792) == \pow(RHO, 2790) * \pow(RHO, 2);
    axiom pow_RHO_2794: \pow(RHO, 2794) == \pow(RHO, 2792) * \pow(RHO, 2);
    axiom pow_RHO_2796: \pow(RHO, 2796) == \pow(RHO, 2794) * \pow(RHO, 2);
    axiom pow_RHO_2798: \pow(RHO, 2798) == \pow(RHO, 2796) * \pow(RHO, 2);
    axiom pow_RHO_2800: \pow(RHO, 2800) == \pow(RHO, 2798) * \pow(RHO, 2);
    axiom pow_RHO_2802: \pow(RHO, 2802) == \pow(RHO, 2800) * \pow(RHO, 2);
    axiom pow_RHO_2804: \pow(RHO, 2804) == \pow(RHO, 2802) * \pow(RHO, 2);
    axiom pow_RHO_2806: \pow(RHO, 2806) == \pow(RHO, 2804) * \pow(RHO, 2);
    axiom pow_RHO_2808: \pow(RHO, 2808) == \pow(RHO, 2806) * \pow(RHO, 2);
    axiom pow_RHO_2810: \pow(RHO, 2810) == \pow(RHO, 2808) * \pow(RHO, 2);
    axiom pow_RHO_2812: \pow(RHO, 2812) == \pow(RHO, 2810) * \pow(RHO, 2);
    axiom pow_RHO_2814: \pow(RHO, 2814) == \pow(RHO, 2812) * \pow(RHO, 2);
    axiom pow_RHO_2816: \pow(RHO, 2816) == \pow(RHO, 2814) * \pow(RHO, 2);
    axiom pow_RHO_2818: \pow(RHO, 2818) == \pow(RHO, 2816) * \pow(RHO, 2);
    axiom pow_RHO_2820: \pow(RHO, 2820) == \pow(RHO, 2818) * \pow(RHO, 2);
    axiom pow_RHO_2822: \pow(RHO, 2822) == \pow(RHO, 2820) * \pow(RHO, 2);
    axiom pow_RHO_2824: \pow(RHO, 2824) == \pow(RHO, 2822) * \pow(RHO, 2);
    axiom pow_RHO_2826: \pow(RHO, 2826) == \pow(RHO, 2824) * \pow(RHO, 2);
    axiom pow_RHO_2828: \pow(RHO, 2828) == \pow(RHO, 2826) * \pow(RHO, 2);
    axiom pow_RHO_2830: \pow(RHO, 2830) == \pow(RHO, 2828) * \pow(RHO, 2);
    axiom pow_RHO_2832: \pow(RHO, 2832) == \pow(RHO, 2830) * \pow(RHO, 2);
    axiom pow_RHO_2834: \pow(RHO, 2834) == \pow(RHO, 2832) * \pow(RHO, 2);
    axiom pow_RHO_2836: \pow(RHO, 2836) == \pow(RHO, 2834) * \pow(RHO, 2);
    axiom pow_RHO_2838: \pow(RHO, 2838) == \pow(RHO, 2836) * \pow(RHO, 2);
    axiom pow_RHO_2840: \pow(RHO, 2840) == \pow(RHO, 2838) * \pow(RHO, 2);
    axiom pow_RHO_2842: \pow(RHO, 2842) == \pow(RHO, 2840) * \pow(RHO, 2);
    axiom pow_RHO_2844: \pow(RHO, 2844) == \pow(RHO, 2842) * \pow(RHO, 2);
    axiom pow_RHO_2846: \pow(RHO, 2846) == \pow(RHO, 2844) * \pow(RHO, 2);
    axiom pow_RHO_2848: \pow(RHO, 2848) == \pow(RHO, 2846) * \pow(RHO, 2);
    axiom pow_RHO_2850: \pow(RHO, 2850) == \pow(RHO, 2848) * \pow(RHO, 2);
    axiom pow_RHO_2852: \pow(RHO, 2852) == \pow(RHO, 2850) * \pow(RHO, 2);
    axiom pow_RHO_2854: \pow(RHO, 2854) == \pow(RHO, 2852) * \pow(RHO, 2);
    axiom pow_RHO_2856: \pow(RHO, 2856) == \pow(RHO, 2854) * \pow(RHO, 2);
    axiom pow_RHO_2858: \pow(RHO, 2858) == \pow(RHO, 2856) * \pow(RHO, 2);
    axiom pow_RHO_2860: \pow(RHO, 2860) == \pow(RHO, 2858) * \pow(RHO, 2);
    axiom pow_RHO_2862: \pow(RHO, 2862) == \pow(RHO, 2860) * \pow(RHO, 2);
    axiom pow_RHO_2864: \pow(RHO, 2864) == \pow(RHO, 2862) * \pow(RHO, 2);
    axiom pow_RHO_2866: \pow(RHO, 2866) == \pow(RHO, 2864) * \pow(RHO, 2);
    axiom pow_RHO_2868: \pow(RHO, 2868) == \pow(RHO, 2866) * \pow(RHO, 2);
    axiom pow_RHO_2870: \pow(RHO, 2870) == \pow(RHO, 2868) * \pow(RHO, 2);
    axiom pow_RHO_2872: \pow(RHO, 2872) == \pow(RHO, 2870) * \pow(RHO, 2);
    axiom pow_RHO_2874: \pow(RHO, 2874) == \pow(RHO, 2872) * \pow(RHO, 2);
    axiom pow_RHO_2876: \pow(RHO, 2876) == \pow(RHO, 2874) * \pow(RHO, 2);
    axiom pow_RHO_2878: \pow(RHO, 2878) == \pow(RHO, 2876) * \pow(RHO, 2);
    axiom pow_RHO_2880: \pow(RHO, 2880) == \pow(RHO, 2878) * \pow(RHO, 2);
    axiom pow_RHO_2882: \pow(RHO, 2882) == \pow(RHO, 2880) * \pow(RHO, 2);
    axiom pow_RHO_2884: \pow(RHO, 2884) == \pow(RHO, 2882) * \pow(RHO, 2);
    axiom pow_RHO_2886: \pow(RHO, 2886) == \pow(RHO, 2884) * \pow(RHO, 2);
    axiom pow_RHO_2888: \pow(RHO, 2888) == \pow(RHO, 2886) * \pow(RHO, 2);
    axiom pow_RHO_2890: \pow(RHO, 2890) == \pow(RHO, 2888) * \pow(RHO, 2);
    axiom pow_RHO_2892: \pow(RHO, 2892) == \pow(RHO, 2890) * \pow(RHO, 2);
    axiom pow_RHO_2894: \pow(RHO, 2894) == \pow(RHO, 2892) * \pow(RHO, 2);
    axiom pow_RHO_2896: \pow(RHO, 2896) == \pow(RHO, 2894) * \pow(RHO, 2);
    axiom pow_RHO_2898: \pow(RHO, 2898) == \pow(RHO, 2896) * \pow(RHO, 2);
    axiom pow_RHO_2900: \pow(RHO, 2900) == \pow(RHO, 2898) * \pow(RHO, 2);
    axiom pow_RHO_2902: \pow(RHO, 2902) == \pow(RHO, 2900) * \pow(RHO, 2);
    axiom pow_RHO_2904: \pow(RHO, 2904) == \pow(RHO, 2902) * \pow(RHO, 2);
    axiom pow_RHO_2906: \pow(RHO, 2906) == \pow(RHO, 2904) * \pow(RHO, 2);
    axiom pow_RHO_2908: \pow(RHO, 2908) == \pow(RHO, 2906) * \pow(RHO, 2);
    axiom pow_RHO_2910: \pow(RHO, 2910) == \pow(RHO, 2908) * \pow(RHO, 2);
    axiom pow_RHO_2912: \pow(RHO, 2912) == \pow(RHO, 2910) * \pow(RHO, 2);
    axiom pow_RHO_2914: \pow(RHO, 2914) == \pow(RHO, 2912) * \pow(RHO, 2);
    axiom pow_RHO_2916: \pow(RHO, 2916) == \pow(RHO, 2914) * \pow(RHO, 2);
    axiom pow_RHO_2918: \pow(RHO, 2918) == \pow(RHO, 2916) * \pow(RHO, 2);
    axiom pow_RHO_2920: \pow(RHO, 2920) == \pow(RHO, 2918) * \pow(RHO, 2);
    axiom pow_RHO_2922: \pow(RHO, 2922) == \pow(RHO, 2920) * \pow(RHO, 2);
    axiom pow_RHO_2924: \pow(RHO, 2924) == \pow(RHO, 2922) * \pow(RHO, 2);
    axiom pow_RHO_2926: \pow(RHO, 2926) == \pow(RHO, 2924) * \pow(RHO, 2);
    axiom pow_RHO_2928: \pow(RHO, 2928) == \pow(RHO, 2926) * \pow(RHO, 2);
    axiom pow_RHO_2930: \pow(RHO, 2930) == \pow(RHO, 2928) * \pow(RHO, 2);
    axiom pow_RHO_2932: \pow(RHO, 2932) == \pow(RHO, 2930) * \pow(RHO, 2);
    axiom pow_RHO_2934: \pow(RHO, 2934) == \pow(RHO, 2932) * \pow(RHO, 2);
    axiom pow_RHO_2936: \pow(RHO, 2936) == \pow(RHO, 2934) * \pow(RHO, 2);
    axiom pow_RHO_2938: \pow(RHO, 2938) == \pow(RHO, 2936) * \pow(RHO, 2);
    axiom pow_RHO_2940: \pow(RHO, 2940) == \pow(RHO, 2938) * \pow(RHO, 2);
    axiom pow_RHO_2942: \pow(RHO, 2942) == \pow(RHO, 2940) * \pow(RHO, 2);
    axiom pow_RHO_2944: \pow(RHO, 2944) == \pow(RHO, 2942) * \pow(RHO, 2);
    axiom pow_RHO_2946: \pow(RHO, 2946) == \pow(RHO, 2944) * \pow(RHO, 2);
    axiom pow_RHO_2948: \pow(RHO, 2948) == \pow(RHO, 2946) * \pow(RHO, 2);
    axiom pow_RHO_2950: \pow(RHO, 2950) == \pow(RHO, 2948) * \pow(RHO, 2);
    axiom pow_RHO_2952: \pow(RHO, 2952) == \pow(RHO, 2950) * \pow(RHO, 2);
    axiom pow_RHO_2954: \pow(RHO, 2954) == \pow(RHO, 2952) * \pow(RHO, 2);
    axiom pow_RHO_2956: \pow(RHO, 2956) == \pow(RHO, 2954) * \pow(RHO, 2);
    axiom pow_RHO_2958: \pow(RHO, 2958) == \pow(RHO, 2956) * \pow(RHO, 2);
    axiom pow_RHO_2960: \pow(RHO, 2960) == \pow(RHO, 2958) * \pow(RHO, 2);
    axiom pow_RHO_2962: \pow(RHO, 2962) == \pow(RHO, 2960) * \pow(RHO, 2);
    axiom pow_RHO_2964: \pow(RHO, 2964) == \pow(RHO, 2962) * \pow(RHO, 2);
    axiom pow_RHO_2966: \pow(RHO, 2966) == \pow(RHO, 2964) * \pow(RHO, 2);
    axiom pow_RHO_2968: \pow(RHO, 2968) == \pow(RHO, 2966) * \pow(RHO, 2);
    axiom pow_RHO_2970: \pow(RHO, 2970) == \pow(RHO, 2968) * \pow(RHO, 2);
    axiom pow_RHO_2972: \pow(RHO, 2972) == \pow(RHO, 2970) * \pow(RHO, 2);
    axiom pow_RHO_2974: \pow(RHO, 2974) == \pow(RHO, 2972) * \pow(RHO, 2);
    axiom pow_RHO_2976: \pow(RHO, 2976) == \pow(RHO, 2974) * \pow(RHO, 2);
    axiom pow_RHO_2978: \pow(RHO, 2978) == \pow(RHO, 2976) * \pow(RHO, 2);
    axiom pow_RHO_2980: \pow(RHO, 2980) == \pow(RHO, 2978) * \pow(RHO, 2);
    axiom pow_RHO_2982: \pow(RHO, 2982) == \pow(RHO, 2980) * \pow(RHO, 2);
    axiom pow_RHO_2984: \pow(RHO, 2984) == \pow(RHO, 2982) * \pow(RHO, 2);
    axiom pow_RHO_2986: \pow(RHO, 2986) == \pow(RHO, 2984) * \pow(RHO, 2);
    axiom pow_RHO_2988: \pow(RHO, 2988) == \pow(RHO, 2986) * \pow(RHO, 2);
    axiom pow_RHO_2990: \pow(RHO, 2990) == \pow(RHO, 2988) * \pow(RHO, 2);
    axiom pow_RHO_2992: \pow(RHO, 2992) == \pow(RHO, 2990) * \pow(RHO, 2);
    axiom pow_RHO_2994: \pow(RHO, 2994) == \pow(RHO, 2992) * \pow(RHO, 2);
    axiom pow_RHO_2996: \pow(RHO, 2996) == \pow(RHO, 2994) * \pow(RHO, 2);
    axiom pow_RHO_2998: \pow(RHO, 2998) == \pow(RHO, 2996) * \pow(RHO, 2);
    axiom pow_RHO_3000: \pow(RHO, 3000) == \pow(RHO, 2998) * \pow(RHO, 2);
    axiom pow_RHO_3002: \pow(RHO, 3002) == \pow(RHO, 3000) * \pow(RHO, 2);
    axiom pow_RHO_3004: \pow(RHO, 3004) == \pow(RHO, 3002) * \pow(RHO, 2);
    axiom pow_RHO_3006: \pow(RHO, 3006) == \pow(RHO, 3004) * \pow(RHO, 2);
    axiom pow_RHO_3008: \pow(RHO, 3008) == \pow(RHO, 3006) * \pow(RHO, 2);
    axiom pow_RHO_3010: \pow(RHO, 3010) == \pow(RHO, 3008) * \pow(RHO, 2);
    axiom pow_RHO_3012: \pow(RHO, 3012) == \pow(RHO, 3010) * \pow(RHO, 2);
    axiom pow_RHO_3014: \pow(RHO, 3014) == \pow(RHO, 3012) * \pow(RHO, 2);
    axiom pow_RHO_3016: \pow(RHO, 3016) == \pow(RHO, 3014) * \pow(RHO, 2);
    axiom pow_RHO_3018: \pow(RHO, 3018) == \pow(RHO, 3016) * \pow(RHO, 2);
    axiom pow_RHO_3020: \pow(RHO, 3020) == \pow(RHO, 3018) * \pow(RHO, 2);
    axiom pow_RHO_3022: \pow(RHO, 3022) == \pow(RHO, 3020) * \pow(RHO, 2);
    axiom pow_RHO_3024: \pow(RHO, 3024) == \pow(RHO, 3022) * \pow(RHO, 2);
    axiom pow_RHO_3026: \pow(RHO, 3026) == \pow(RHO, 3024) * \pow(RHO, 2);
    axiom pow_RHO_3028: \pow(RHO, 3028) == \pow(RHO, 3026) * \pow(RHO, 2);
    axiom pow_RHO_3030: \pow(RHO, 3030) == \pow(RHO, 3028) * \pow(RHO, 2);
    axiom pow_RHO_3032: \pow(RHO, 3032) == \pow(RHO, 3030) * \pow(RHO, 2);
    axiom pow_RHO_3034: \pow(RHO, 3034) == \pow(RHO, 3032) * \pow(RHO, 2);
    axiom pow_RHO_3036: \pow(RHO, 3036) == \pow(RHO, 3034) * \pow(RHO, 2);
    axiom pow_RHO_3038: \pow(RHO, 3038) == \pow(RHO, 3036) * \pow(RHO, 2);
    axiom pow_RHO_3040: \pow(RHO, 3040) == \pow(RHO, 3038) * \pow(RHO, 2);
    axiom pow_RHO_3042: \pow(RHO, 3042) == \pow(RHO, 3040) * \pow(RHO, 2);
    axiom pow_RHO_3044: \pow(RHO, 3044) == \pow(RHO, 3042) * \pow(RHO, 2);
    axiom pow_RHO_3046: \pow(RHO, 3046) == \pow(RHO, 3044) * \pow(RHO, 2);
    axiom pow_RHO_3048: \pow(RHO, 3048) == \pow(RHO, 3046) * \pow(RHO, 2);
    axiom pow_RHO_3050: \pow(RHO, 3050) == \pow(RHO, 3048) * \pow(RHO, 2);
    axiom pow_RHO_3052: \pow(RHO, 3052) == \pow(RHO, 3050) * \pow(RHO, 2);
    axiom pow_RHO_3054: \pow(RHO, 3054) == \pow(RHO, 3052) * \pow(RHO, 2);
    axiom pow_RHO_3056: \pow(RHO, 3056) == \pow(RHO, 3054) * \pow(RHO, 2);
    axiom pow_RHO_3058: \pow(RHO, 3058) == \pow(RHO, 3056) * \pow(RHO, 2);
    axiom pow_RHO_3060: \pow(RHO, 3060) == \pow(RHO, 3058) * \pow(RHO, 2);
    axiom pow_RHO_3062: \pow(RHO, 3062) == \pow(RHO, 3060) * \pow(RHO, 2);
    axiom pow_RHO_3064: \pow(RHO, 3064) == \pow(RHO, 3062) * \pow(RHO, 2);
    axiom pow_RHO_3066: \pow(RHO, 3066) == \pow(RHO, 3064) * \pow(RHO, 2);
    axiom pow_RHO_3068: \pow(RHO, 3068) == \pow(RHO, 3066) * \pow(RHO, 2);
    axiom pow_RHO_3070: \pow(RHO, 3070) == \pow(RHO, 3068) * \pow(RHO, 2);
    axiom pow_RHO_3072: \pow(RHO, 3072) == \pow(RHO, 3070) * \pow(RHO, 2);
    axiom pow_RHO_3074: \pow(RHO, 3074) == \pow(RHO, 3072) * \pow(RHO, 2);
    axiom pow_RHO_3076: \pow(RHO, 3076) == \pow(RHO, 3074) * \pow(RHO, 2);
    axiom pow_RHO_3078: \pow(RHO, 3078) == \pow(RHO, 3076) * \pow(RHO, 2);
    axiom pow_RHO_3080: \pow(RHO, 3080) == \pow(RHO, 3078) * \pow(RHO, 2);
    axiom pow_RHO_3082: \pow(RHO, 3082) == \pow(RHO, 3080) * \pow(RHO, 2);
    axiom pow_RHO_3084: \pow(RHO, 3084) == \pow(RHO, 3082) * \pow(RHO, 2);
    axiom pow_RHO_3086: \pow(RHO, 3086) == \pow(RHO, 3084) * \pow(RHO, 2);
    axiom pow_RHO_3088: \pow(RHO, 3088) == \pow(RHO, 3086) * \pow(RHO, 2);
    axiom pow_RHO_3090: \pow(RHO, 3090) == \pow(RHO, 3088) * \pow(RHO, 2);
    axiom pow_RHO_3092: \pow(RHO, 3092) == \pow(RHO, 3090) * \pow(RHO, 2);
    axiom pow_RHO_3094: \pow(RHO, 3094) == \pow(RHO, 3092) * \pow(RHO, 2);
    axiom pow_RHO_3096: \pow(RHO, 3096) == \pow(RHO, 3094) * \pow(RHO, 2);
    axiom pow_RHO_3098: \pow(RHO, 3098) == \pow(RHO, 3096) * \pow(RHO, 2);
    axiom pow_RHO_3100: \pow(RHO, 3100) == \pow(RHO, 3098) * \pow(RHO, 2);
    axiom pow_RHO_3102: \pow(RHO, 3102) == \pow(RHO, 3100) * \pow(RHO, 2);
    axiom pow_RHO_3104: \pow(RHO, 3104) == \pow(RHO, 3102) * \pow(RHO, 2);
    axiom pow_RHO_3106: \pow(RHO, 3106) == \pow(RHO, 3104) * \pow(RHO, 2);
    axiom pow_RHO_3108: \pow(RHO, 3108) == \pow(RHO, 3106) * \pow(RHO, 2);
    axiom pow_RHO_3110: \pow(RHO, 3110) == \pow(RHO, 3108) * \pow(RHO, 2);
    axiom pow_RHO_3112: \pow(RHO, 3112) == \pow(RHO, 3110) * \pow(RHO, 2);
    axiom pow_RHO_3114: \pow(RHO, 3114) == \pow(RHO, 3112) * \pow(RHO, 2);
    axiom pow_RHO_3116: \pow(RHO, 3116) == \pow(RHO, 3114) * \pow(RHO, 2);
    axiom pow_RHO_3118: \pow(RHO, 3118) == \pow(RHO, 3116) * \pow(RHO, 2);
    axiom pow_RHO_3120: \pow(RHO, 3120) == \pow(RHO, 3118) * \pow(RHO, 2);
    axiom pow_RHO_3122: \pow(RHO, 3122) == \pow(RHO, 3120) * \pow(RHO, 2);
    axiom pow_RHO_3124: \pow(RHO, 3124) == \pow(RHO, 3122) * \pow(RHO, 2);
    axiom pow_RHO_3126: \pow(RHO, 3126) == \pow(RHO, 3124) * \pow(RHO, 2);
    axiom pow_RHO_3128: \pow(RHO, 3128) == \pow(RHO, 3126) * \pow(RHO, 2);
    axiom pow_RHO_3130: \pow(RHO, 3130) == \pow(RHO, 3128) * \pow(RHO, 2);
    axiom pow_RHO_3132: \pow(RHO, 3132) == \pow(RHO, 3130) * \pow(RHO, 2);
    axiom pow_RHO_3134: \pow(RHO, 3134) == \pow(RHO, 3132) * \pow(RHO, 2);
    axiom pow_RHO_3136: \pow(RHO, 3136) == \pow(RHO, 3134) * \pow(RHO, 2);
    axiom pow_RHO_3138: \pow(RHO, 3138) == \pow(RHO, 3136) * \pow(RHO, 2);
    axiom pow_RHO_3140: \pow(RHO, 3140) == \pow(RHO, 3138) * \pow(RHO, 2);
    axiom pow_RHO_3142: \pow(RHO, 3142) == \pow(RHO, 3140) * \pow(RHO, 2);
    axiom pow_RHO_3144: \pow(RHO, 3144) == \pow(RHO, 3142) * \pow(RHO, 2);
    axiom pow_RHO_3146: \pow(RHO, 3146) == \pow(RHO, 3144) * \pow(RHO, 2);
    axiom pow_RHO_3148: \pow(RHO, 3148) == \pow(RHO, 3146) * \pow(RHO, 2);
    axiom pow_RHO_3150: \pow(RHO, 3150) == \pow(RHO, 3148) * \pow(RHO, 2);
    axiom pow_RHO_3152: \pow(RHO, 3152) == \pow(RHO, 3150) * \pow(RHO, 2);
    axiom pow_RHO_3154: \pow(RHO, 3154) == \pow(RHO, 3152) * \pow(RHO, 2);
    axiom pow_RHO_3156: \pow(RHO, 3156) == \pow(RHO, 3154) * \pow(RHO, 2);
    axiom pow_RHO_3158: \pow(RHO, 3158) == \pow(RHO, 3156) * \pow(RHO, 2);
    axiom pow_RHO_3160: \pow(RHO, 3160) == \pow(RHO, 3158) * \pow(RHO, 2);
    axiom pow_RHO_3162: \pow(RHO, 3162) == \pow(RHO, 3160) * \pow(RHO, 2);
    axiom pow_RHO_3164: \pow(RHO, 3164) == \pow(RHO, 3162) * \pow(RHO, 2);
    axiom pow_RHO_3166: \pow(RHO, 3166) == \pow(RHO, 3164) * \pow(RHO, 2);
    axiom pow_RHO_3168: \pow(RHO, 3168) == \pow(RHO, 3166) * \pow(RHO, 2);
    axiom pow_RHO_3170: \pow(RHO, 3170) == \pow(RHO, 3168) * \pow(RHO, 2);
    axiom pow_RHO_3172: \pow(RHO, 3172) == \pow(RHO, 3170) * \pow(RHO, 2);
    axiom pow_RHO_3174: \pow(RHO, 3174) == \pow(RHO, 3172) * \pow(RHO, 2);
    axiom pow_RHO_3176: \pow(RHO, 3176) == \pow(RHO, 3174) * \pow(RHO, 2);
    axiom pow_RHO_3178: \pow(RHO, 3178) == \pow(RHO, 3176) * \pow(RHO, 2);
    axiom pow_RHO_3180: \pow(RHO, 3180) == \pow(RHO, 3178) * \pow(RHO, 2);
    axiom pow_RHO_3182: \pow(RHO, 3182) == \pow(RHO, 3180) * \pow(RHO, 2);
    axiom pow_RHO_3184: \pow(RHO, 3184) == \pow(RHO, 3182) * \pow(RHO, 2);
    axiom pow_RHO_3186: \pow(RHO, 3186) == \pow(RHO, 3184) * \pow(RHO, 2);
    axiom pow_RHO_3188: \pow(RHO, 3188) == \pow(RHO, 3186) * \pow(RHO, 2);
    axiom pow_RHO_3190: \pow(RHO, 3190) == \pow(RHO, 3188) * \pow(RHO, 2);
    axiom pow_RHO_3192: \pow(RHO, 3192) == \pow(RHO, 3190) * \pow(RHO, 2);
    axiom pow_RHO_3194: \pow(RHO, 3194) == \pow(RHO, 3192) * \pow(RHO, 2);
    axiom pow_RHO_3196: \pow(RHO, 3196) == \pow(RHO, 3194) * \pow(RHO, 2);
    axiom pow_RHO_3198: \pow(RHO, 3198) == \pow(RHO, 3196) * \pow(RHO, 2);
    axiom pow_RHO_3200: \pow(RHO, 3200) == \pow(RHO, 3198) * \pow(RHO, 2);
    axiom pow_RHO_3202: \pow(RHO, 3202) == \pow(RHO, 3200) * \pow(RHO, 2);
    axiom pow_RHO_3204: \pow(RHO, 3204) == \pow(RHO, 3202) * \pow(RHO, 2);
    axiom pow_RHO_3206: \pow(RHO, 3206) == \pow(RHO, 3204) * \pow(RHO, 2);
    axiom pow_RHO_3208: \pow(RHO, 3208) == \pow(RHO, 3206) * \pow(RHO, 2);
    axiom pow_RHO_3210: \pow(RHO, 3210) == \pow(RHO, 3208) * \pow(RHO, 2);
    axiom pow_RHO_3212: \pow(RHO, 3212) == \pow(RHO, 3210) * \pow(RHO, 2);
    axiom pow_RHO_3214: \pow(RHO, 3214) == \pow(RHO, 3212) * \pow(RHO, 2);
    axiom pow_RHO_3216: \pow(RHO, 3216) == \pow(RHO, 3214) * \pow(RHO, 2);
    axiom pow_RHO_3218: \pow(RHO, 3218) == \pow(RHO, 3216) * \pow(RHO, 2);
    axiom pow_RHO_3220: \pow(RHO, 3220) == \pow(RHO, 3218) * \pow(RHO, 2);
    axiom pow_RHO_3222: \pow(RHO, 3222) == \pow(RHO, 3220) * \pow(RHO, 2);
    axiom pow_RHO_3224: \pow(RHO, 3224) == \pow(RHO, 3222) * \pow(RHO, 2);
    axiom pow_RHO_3226: \pow(RHO, 3226) == \pow(RHO, 3224) * \pow(RHO, 2);
    axiom pow_RHO_3228: \pow(RHO, 3228) == \pow(RHO, 3226) * \pow(RHO, 2);
    axiom pow_RHO_3230: \pow(RHO, 3230) == \pow(RHO, 3228) * \pow(RHO, 2);
    axiom pow_RHO_3232: \pow(RHO, 3232) == \pow(RHO, 3230) * \pow(RHO, 2);
    axiom pow_RHO_3234: \pow(RHO, 3234) == \pow(RHO, 3232) * \pow(RHO, 2);
    axiom pow_RHO_3236: \pow(RHO, 3236) == \pow(RHO, 3234) * \pow(RHO, 2);
    axiom pow_RHO_3238: \pow(RHO, 3238) == \pow(RHO, 3236) * \pow(RHO, 2);
    axiom pow_RHO_3240: \pow(RHO, 3240) == \pow(RHO, 3238) * \pow(RHO, 2);
    axiom pow_RHO_3242: \pow(RHO, 3242) == \pow(RHO, 3240) * \pow(RHO, 2);
    axiom pow_RHO_3244: \pow(RHO, 3244) == \pow(RHO, 3242) * \pow(RHO, 2);
    axiom pow_RHO_3246: \pow(RHO, 3246) == \pow(RHO, 3244) * \pow(RHO, 2);
    axiom pow_RHO_3248: \pow(RHO, 3248) == \pow(RHO, 3246) * \pow(RHO, 2);
    axiom pow_RHO_3250: \pow(RHO, 3250) == \pow(RHO, 3248) * \pow(RHO, 2);
    axiom pow_RHO_3252: \pow(RHO, 3252) == \pow(RHO, 3250) * \pow(RHO, 2);
    axiom pow_RHO_3254: \pow(RHO, 3254) == \pow(RHO, 3252) * \pow(RHO, 2);
    axiom pow_RHO_3256: \pow(RHO, 3256) == \pow(RHO, 3254) * \pow(RHO, 2);
    axiom pow_RHO_3258: \pow(RHO, 3258) == \pow(RHO, 3256) * \pow(RHO, 2);
    axiom pow_RHO_3260: \pow(RHO, 3260) == \pow(RHO, 3258) * \pow(RHO, 2);
    axiom pow_RHO_3262: \pow(RHO, 3262) == \pow(RHO, 3260) * \pow(RHO, 2);
    axiom pow_RHO_3264: \pow(RHO, 3264) == \pow(RHO, 3262) * \pow(RHO, 2);
    axiom pow_RHO_3266: \pow(RHO, 3266) == \pow(RHO, 3264) * \pow(RHO, 2);
    axiom pow_RHO_3268: \pow(RHO, 3268) == \pow(RHO, 3266) * \pow(RHO, 2);
    axiom pow_RHO_3270: \pow(RHO, 3270) == \pow(RHO, 3268) * \pow(RHO, 2);
    axiom pow_RHO_3272: \pow(RHO, 3272) == \pow(RHO, 3270) * \pow(RHO, 2);
    axiom pow_RHO_3274: \pow(RHO, 3274) == \pow(RHO, 3272) * \pow(RHO, 2);
    axiom pow_RHO_3276: \pow(RHO, 3276) == \pow(RHO, 3274) * \pow(RHO, 2);
    axiom pow_RHO_3278: \pow(RHO, 3278) == \pow(RHO, 3276) * \pow(RHO, 2);
    axiom pow_RHO_3280: \pow(RHO, 3280) == \pow(RHO, 3278) * \pow(RHO, 2);
    axiom pow_RHO_3282: \pow(RHO, 3282) == \pow(RHO, 3280) * \pow(RHO, 2);
    axiom pow_RHO_3284: \pow(RHO, 3284) == \pow(RHO, 3282) * \pow(RHO, 2);
    axiom pow_RHO_3286: \pow(RHO, 3286) == \pow(RHO, 3284) * \pow(RHO, 2);
    axiom pow_RHO_3288: \pow(RHO, 3288) == \pow(RHO, 3286) * \pow(RHO, 2);
    axiom pow_RHO_3290: \pow(RHO, 3290) == \pow(RHO, 3288) * \pow(RHO, 2);
    axiom pow_RHO_3292: \pow(RHO, 3292) == \pow(RHO, 3290) * \pow(RHO, 2);
    axiom pow_RHO_3294: \pow(RHO, 3294) == \pow(RHO, 3292) * \pow(RHO, 2);
    axiom pow_RHO_3296: \pow(RHO, 3296) == \pow(RHO, 3294) * \pow(RHO, 2);
    axiom pow_RHO_3298: \pow(RHO, 3298) == \pow(RHO, 3296) * \pow(RHO, 2);
    axiom pow_RHO_3300: \pow(RHO, 3300) == \pow(RHO, 3298) * \pow(RHO, 2);
    axiom pow_RHO_3302: \pow(RHO, 3302) == \pow(RHO, 3300) * \pow(RHO, 2);
    axiom pow_RHO_3304: \pow(RHO, 3304) == \pow(RHO, 3302) * \pow(RHO, 2);
    axiom pow_RHO_3306: \pow(RHO, 3306) == \pow(RHO, 3304) * \pow(RHO, 2);
    axiom pow_RHO_3308: \pow(RHO, 3308) == \pow(RHO, 3306) * \pow(RHO, 2);
    axiom pow_RHO_3310: \pow(RHO, 3310) == \pow(RHO, 3308) * \pow(RHO, 2);
    axiom pow_RHO_3312: \pow(RHO, 3312) == \pow(RHO, 3310) * \pow(RHO, 2);
    axiom pow_RHO_3314: \pow(RHO, 3314) == \pow(RHO, 3312) * \pow(RHO, 2);
    axiom pow_RHO_3316: \pow(RHO, 3316) == \pow(RHO, 3314) * \pow(RHO, 2);
    axiom pow_RHO_3318: \pow(RHO, 3318) == \pow(RHO, 3316) * \pow(RHO, 2);
    axiom pow_RHO_3320: \pow(RHO, 3320) == \pow(RHO, 3318) * \pow(RHO, 2);
    axiom pow_RHO_3322: \pow(RHO, 3322) == \pow(RHO, 3320) * \pow(RHO, 2);
    axiom pow_RHO_3324: \pow(RHO, 3324) == \pow(RHO, 3322) * \pow(RHO, 2);
    axiom pow_RHO_3326: \pow(RHO, 3326) == \pow(RHO, 3324) * \pow(RHO, 2);
    axiom pow_RHO_3328: \pow(RHO, 3328) == \pow(RHO, 3326) * \pow(RHO, 2);
    axiom pow_RHO_3330: \pow(RHO, 3330) == \pow(RHO, 3328) * \pow(RHO, 2);
    axiom pow_RHO_3332: \pow(RHO, 3332) == \pow(RHO, 3330) * \pow(RHO, 2);
    axiom pow_RHO_3334: \pow(RHO, 3334) == \pow(RHO, 3332) * \pow(RHO, 2);
    axiom pow_RHO_3336: \pow(RHO, 3336) == \pow(RHO, 3334) * \pow(RHO, 2);
    axiom pow_RHO_3338: \pow(RHO, 3338) == \pow(RHO, 3336) * \pow(RHO, 2);
    axiom pow_RHO_3340: \pow(RHO, 3340) == \pow(RHO, 3338) * \pow(RHO, 2);
    axiom pow_RHO_3342: \pow(RHO, 3342) == \pow(RHO, 3340) * \pow(RHO, 2);
    axiom pow_RHO_3344: \pow(RHO, 3344) == \pow(RHO, 3342) * \pow(RHO, 2);
    axiom pow_RHO_3346: \pow(RHO, 3346) == \pow(RHO, 3344) * \pow(RHO, 2);
    axiom pow_RHO_3348: \pow(RHO, 3348) == \pow(RHO, 3346) * \pow(RHO, 2);
    axiom pow_RHO_3350: \pow(RHO, 3350) == \pow(RHO, 3348) * \pow(RHO, 2);
    axiom pow_RHO_3352: \pow(RHO, 3352) == \pow(RHO, 3350) * \pow(RHO, 2);
    axiom pow_RHO_3354: \pow(RHO, 3354) == \pow(RHO, 3352) * \pow(RHO, 2);
    axiom pow_RHO_3356: \pow(RHO, 3356) == \pow(RHO, 3354) * \pow(RHO, 2);
    axiom pow_RHO_3358: \pow(RHO, 3358) == \pow(RHO, 3356) * \pow(RHO, 2);
    axiom pow_RHO_3360: \pow(RHO, 3360) == \pow(RHO, 3358) * \pow(RHO, 2);
    axiom pow_RHO_3362: \pow(RHO, 3362) == \pow(RHO, 3360) * \pow(RHO, 2);
    axiom pow_RHO_3364: \pow(RHO, 3364) == \pow(RHO, 3362) * \pow(RHO, 2);
    axiom pow_RHO_3366: \pow(RHO, 3366) == \pow(RHO, 3364) * \pow(RHO, 2);
    axiom pow_RHO_3368: \pow(RHO, 3368) == \pow(RHO, 3366) * \pow(RHO, 2);
    axiom pow_RHO_3370: \pow(RHO, 3370) == \pow(RHO, 3368) * \pow(RHO, 2);
    axiom pow_RHO_3372: \pow(RHO, 3372) == \pow(RHO, 3370) * \pow(RHO, 2);
    axiom pow_RHO_3374: \pow(RHO, 3374) == \pow(RHO, 3372) * \pow(RHO, 2);
    axiom pow_RHO_3376: \pow(RHO, 3376) == \pow(RHO, 3374) * \pow(RHO, 2);
    axiom pow_RHO_3378: \pow(RHO, 3378) == \pow(RHO, 3376) * \pow(RHO, 2);
    axiom pow_RHO_3380: \pow(RHO, 3380) == \pow(RHO, 3378) * \pow(RHO, 2);
    axiom pow_RHO_3382: \pow(RHO, 3382) == \pow(RHO, 3380) * \pow(RHO, 2);
    axiom pow_RHO_3384: \pow(RHO, 3384) == \pow(RHO, 3382) * \pow(RHO, 2);
    axiom pow_RHO_3386: \pow(RHO, 3386) == \pow(RHO, 3384) * \pow(RHO, 2);
    axiom pow_RHO_3388: \pow(RHO, 3388) == \pow(RHO, 3386) * \pow(RHO, 2);
    axiom pow_RHO_3390: \pow(RHO, 3390) == \pow(RHO, 3388) * \pow(RHO, 2);
    axiom pow_RHO_3392: \pow(RHO, 3392) == \pow(RHO, 3390) * \pow(RHO, 2);
    axiom pow_RHO_3394: \pow(RHO, 3394) == \pow(RHO, 3392) * \pow(RHO, 2);
    axiom pow_RHO_3396: \pow(RHO, 3396) == \pow(RHO, 3394) * \pow(RHO, 2);
    axiom pow_RHO_3398: \pow(RHO, 3398) == \pow(RHO, 3396) * \pow(RHO, 2);
    axiom pow_RHO_3400: \pow(RHO, 3400) == \pow(RHO, 3398) * \pow(RHO, 2);
    axiom pow_RHO_3402: \pow(RHO, 3402) == \pow(RHO, 3400) * \pow(RHO, 2);
    axiom pow_RHO_3404: \pow(RHO, 3404) == \pow(RHO, 3402) * \pow(RHO, 2);
    axiom pow_RHO_3406: \pow(RHO, 3406) == \pow(RHO, 3404) * \pow(RHO, 2);
    axiom pow_RHO_3408: \pow(RHO, 3408) == \pow(RHO, 3406) * \pow(RHO, 2);
    axiom pow_RHO_3410: \pow(RHO, 3410) == \pow(RHO, 3408) * \pow(RHO, 2);
    axiom pow_RHO_3412: \pow(RHO, 3412) == \pow(RHO, 3410) * \pow(RHO, 2);
    axiom pow_RHO_3414: \pow(RHO, 3414) == \pow(RHO, 3412) * \pow(RHO, 2);
    axiom pow_RHO_3416: \pow(RHO, 3416) == \pow(RHO, 3414) * \pow(RHO, 2);
    axiom pow_RHO_3418: \pow(RHO, 3418) == \pow(RHO, 3416) * \pow(RHO, 2);
    axiom pow_RHO_3420: \pow(RHO, 3420) == \pow(RHO, 3418) * \pow(RHO, 2);
    axiom pow_RHO_3422: \pow(RHO, 3422) == \pow(RHO, 3420) * \pow(RHO, 2);
    axiom pow_RHO_3423: \pow(RHO, 3423) == \pow(RHO, 3422) * RHO;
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
