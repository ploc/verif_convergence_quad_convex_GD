#include <math.h>

/* Trying to make the problem more general

   Q is PSD iff q11 * q22 - q12 * q12 > 0 and q11 > 0

   s = L + m = (q11 + q22) (the trace of Q) since tr(A) = \sum \lambda_i (A)
   alpha = 2/ s = 2 / (q11 + q22)

   kappa = L / m
   
   rho according to Nesterov
   ( k - 1 ) / ( k +1 ) = (L/m - 1 ) / (L/m + 1) = (L-m / m) / (L+m / m )= L-m / L+m = (L-m) / s

   L * m = q11 * q22  - q12 * q12

   
 */

// Auto-generated from MATLAB (2D quadratic)
// f(x) = 0.5 * (x1,x2)^T * Q * (x1,x2) + p^T (x1,x2)
// grad(x) = Q x + p

// Define Q and p (goal is to bound this parameters!)
double Q11;
double Q22;
double Q12;
double P1;
double P2;

// Taken from Matlab
#define ALPHA 0.5
#define RHO   0.5
// #define lambda 10.0

/*@ axiomatic optimal_point2 {

    logic real x1_opt;
    logic real x2_opt;

    logic real Q11;
    logic real Q22;
    logic real Q12;    

    axiom pd: Q11*Q22 - Q12*Q12 > 0.0;

     // FULL 2-variable logic gradient
     logic real g1(real x1, real x2)
       = Q11 * x1 + Q12 * x2 + P1;
     logic real g2(real x1, real x2)
        = Q12 * x1 + Q22 * x2 + P2;

     // Optimality conditions: grad f(x_opt) = 0
     axiom optimal_1: g1(x1_opt, x2_opt) == 0.0;
     axiom optimal_2: g2(x1_opt, x2_opt) == 0.0;

}*/

/*@ 
    requires Q11 > 0.0;
    requires Q22 > 0.0;
    requires Q11 - \abs(Q12) > 0.0;
    requires Q22 - \abs(Q12) > 0.0;
    assigns \nothing;
    ensures \result == g1(x1,x2); 
*/
double grad1(double x1, double x2) {
    return Q11*x1 + Q12*x2 + P1;
}

/*@ 
    requires Q11 > 0.0;
    requires Q22 > 0.0;
    requires Q11 - \abs(Q12) > 0.0;
    requires Q22 - \abs(Q12) > 0.0;
    assigns \nothing;
    ensures \result == g2(x1,x2); 
*/
double grad2(double x1, double x2) {
    return Q12*x1 + Q22*x2 + P2;
}


typedef struct {
    double x1;
    double x2;
} vec2;

/*@
  requires 0 <= i;
  requires lambda >= 0.0;
  requires Q11 > 0.0 && Q11 < 3.0;
  requires (x1_init - x1_opt)*(x1_init - x1_opt)+(x2_init - x2_opt)*(x2_init - x2_opt) <= lambda;

  assigns \nothing;

  ensures (\result.x1 - x1_opt)*(\result.x1 - x1_opt) + (\result.x2 - x2_opt)*(\result.x2 - x2_opt)<= \pow(RHO*RHO, i) * lambda;
*/
vec2 gradient_descent3(double x1_init, double x2_init, int i, double lambda) 
{
    vec2 out;
    double x1 = x1_init;
    double x2 = x2_init;

    double x1_prev; //= x1_init;
    double x2_prev; // = x2_init;

    /*@
      loop invariant IDX: 0 <= j <= i;

   
   // Initial Bound
       loop invariant BASE2: j == 0 ==>
        (x1-x1_opt)*(x1-x1_opt) + (x2-x2_opt)*(x2-x2_opt)
            <= \pow(RHO*RHO, j) * (x1_init - x1_opt)*(x1_init - x1_opt)+(x2_init - x2_opt)*(x2_init - x2_opt);
   

      // Step-wise Contraction 
      loop invariant IND: j > 0 ==> 
        (x1 - x1_opt) * (x1 - x1_opt) + (x2 - x2_opt)*(x2 - x2_opt)
            <= RHO*RHO  * ((x1_prev - x1_opt)*(x1_prev - x1_opt)+(x2_prev - x2_opt)*(x2_prev - x2_opt));

      // Global bound
      loop invariant GLOB: (x1 - x1_opt)*(x1 - x1_opt) + (x2 - x2_opt)*(x2 - x2_opt)
            <= \pow(RHO*RHO, j) * lambda;

      loop assigns j, x1, x2, x1_prev, x2_prev;
      loop variant i - j;
    */
    for (int j = 0; j < i; j++)
    {
        x1_prev = x1;
        x2_prev = x2;

        // Gradient-descent step using the full 2D gradient:
        x1 = x1_prev - ALPHA * grad1(x1_prev,x2_prev); //  (Q11 * x1_prev + Q12 * x2_prev + P1); // changed... try again
        x2 = x2_prev - ALPHA * grad2(x1_prev,x2_prev); //  (Q12 * x1_prev + Q22 * x2_prev + P2);
    }

    out.x1 = x1;
    out.x2 = x2;
    return out;
}



// Old stuff, shall be valid as well, but do not seem needed

/* // Initial Bound */
/*     loop invariant BASE: j == 0 ==> */
/*      (x1-x1_opt)*(x1-x1_opt) + (x2-x2_opt)*(x2-x2_opt) */
/*          <= \pow(RHO*RHO, j) * ((x1_init-x1_opt)*(x1_init-x1_opt)+(x2_init-x2_opt)*(x2_init-x2_opt)); */


/* loop invariant IND2: j > 0 ==> */
/*                \forall real l;	l > 0 ==>  ( */
/* 		           ((x1_prev - x1_opt)*(x1_prev - x1_opt)+(x2_prev - x2_opt)*(x2_prev - x2_opt)) <= l */
/* 	                     ==>  */
/* 			     (x1 - x1_opt) * (x1 - x1_opt) + (x2 - x2_opt)*(x2 - x2_opt) <= RHO*RHO  * l); */

