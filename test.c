#include <math.h>

// Auto-generated from MATLAB (2D quadratic)
// f(x) = 0.5 * (x-1)^T * Q * (x-1) + p^T (x-1)
// grad(x) = Q (x-1) + p


#define ALPHA 0.5
#define RHO   0.5

// Define Q and p (edit as needed)
#define Q11 2.00
#define Q22 2.00
#define Q12 1.00
#define Q21 1.00


#define P1  1.0
#define P2  1.0
#define x1_opt  0.6667
#define x2_opt  0.6667

///*@ axiomatic optimal_point2 {
//
//      logic real x1_opt;
//      logic real x2_opt;
//
//      // FULL 2-variable logic gradient
//      logic real g1(real x1, real x2)
//         = Q11*(x1 - 1.0) + Q12*(x2 - 1.0) + P1;
//
//      logic real g2(real x1, real x2)
//         = Q12*(x1 - 1.0) + Q22*(x2 - 1.0) + P2;
//
//      // Optimality conditions: grad f(x_opt) = 0
//      axiom optimal_1: g1(x1_opt, x2_opt) == 0.0;
//      axiom optimal_2: g2(x1_opt, x2_opt) == 0.0;
//
//}*/

typedef struct {
    double x1;
    double x2;
} vec2;

/*@
  requires 0 <= i;
  requires lambda >= 0.0;
  requires (x1_init - x1_opt)*(x1_init - x1_opt)+(x2_init - x2_opt)*(x2_init - x2_opt) <= lambda;

  assigns \nothing;

  ensures (\result.x1 - x1_opt)*(\result.x1 - x1_opt) + (\result.x2 - x2_opt)*(\result.x2 - x2_opt)<= \pow(RHO*RHO, i) * lambda;
*/
vec2 gradient_descent3(double x1_init, double x2_init,
                       double lambda, int i)
{
    vec2 out;
    double x1 = x1_init;
    double x2 = x2_init;

    double x1_prev = x1_init;
    double x2_prev = x2_init;

    /*@
      loop invariant 0 <= j <= i;

      // Initial Contraction 
      loop invariant j == 0 ==> 
        (x1-x1_opt)*(x1-x1_opt) + (x2-x2_opt)*(x2-x2_opt)
            <= \pow(RHO*RHO, j) * ((x1_init-x1_opt)*(x1_init-x1_opt)+(x2_init-x2_opt)*(x2_init-x2_opt));
      
      // Step-wise Contraction 
      loop invariant j > 0 ==> 
        (x1 - x1_opt) * (x1 - x1_opt) + (x2 - x2_opt)*(x2 - x2_opt)
            <= RHO*RHO  * ((x1_prev - x1_opt)*(x1_prev - x1_opt)+(x2_prev - x2_opt)*(x2_prev - x2_opt));

      // Global bound
      loop invariant (x1 - x1_opt)*(x1 - x1_opt) + (x2 - x2_opt)*(x2 - x2_opt)
            <= \pow(RHO*RHO, j) * lambda;

      loop assigns j, x1, x2, x1_prev, x2_prev;
      loop variant i - j;
    */
    for (int j = 0; j < i; j++)
    {
        x1_prev = x1;
        x2_prev = x2;

        // Gradient-descent step using the full 2D gradient:
        x1 = x1 - ALPHA * (Q11 * (x1 - 1.0) + Q12 * (x2 - 1.0) + P1);
        x2 = x2 - ALPHA * (Q12 * (x1 - 1.0) + Q22 * (x2 - 1.0) + P2);
    }

    out.x1 = x1;
    out.x2 = x2;
    return out;
}
