function N_IT = numiter_conservative(RHO, LAMBDA_MAX, TOL, EPS_FP, N)
% Compute the smallest integer N_IT satisfying the closed-form bound:
%   RHO^N_IT * LAMBDA_MAX + SQRTN * EPS_FP * (1 - RHO^N_IT) / (1 - RHO) <= TOL
%
% Returns -1 if no finite N_IT works (i.e., steady-state floor > TOL).

    sqrt_N = sqrt(N);
    steady = sqrt_N * EPS_FP / (1 - RHO);

    if steady >= TOL
        warning('Steady-state floor (%.3e) >= TOL (%.3e). No finite N_IT works.', ...
            steady, TOL);
        N_IT = -1;
        return;
    end

    if RHO >= 1.0
        warning('RHO >= 1.0, algorithm does not converge.');
        N_IT = -1;
        return;
    end

    % Solve: RHO^N_IT * (LAMBDA_MAX - steady) <= (TOL - steady)
    N_IT_real = log((TOL - steady) / (LAMBDA_MAX - steady)) / log(RHO);
    N_IT = ceil(N_IT_real);
end