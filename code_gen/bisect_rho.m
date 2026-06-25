function rho_opt = bisect_rho(L, m, ALPHA, d)

% Find the smallest rho in (0, 1) such that LMI_check is feasible
% for gradient descent on f in S(m, L) at stepsize ALPHA.

    if nargin < 4, d = 1; end

    TOL_BISECT = 1e-4;
    [Ghat, M] = build_iqc_system(L, m, ALPHA, d);

    rho_lo = 0.0;
    rho_hi = 1.0 - 1e-6;

    if ~LMI_check(Ghat, M, rho_hi)
        warning('LMI infeasible at rho = %.6f; no feasible rho < 1.', rho_hi);
        rho_opt = NaN;
        return;
    end

    while rho_hi - rho_lo > TOL_BISECT
        rho_mid = (rho_lo + rho_hi) / 2;
        if LMI_check(Ghat, M, rho_mid)
            rho_hi = rho_mid;
        else
            rho_lo = rho_mid;
        end
    end

    rho_opt = rho_hi;
end