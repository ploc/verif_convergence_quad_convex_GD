function [alpha_used, rho_worst] = lessard_gd_params(m, L, alpha)
%LESSARD_GD  Worst-case GD contraction using Lessard's formulation
%
%   [alpha_used, rho_worst] = lessard_gd(m, L)
%       -> uses optimal alpha = 2/(m+L)
%
%   [alpha_used, rho_worst] = lessard_gd(m, L, alpha)
%       -> uses provided alpha
%
%   rho_worst(alpha) = max_{lambda in [m,L]} |1 - alpha*lambda|

    if ~(m > 0 && L >= m)
        error('Require m > 0 and L >= m.');
    end

    % Optimal alpha (Lessard / exact worst-case)
    alpha_star = 2 / (L + m);

    % If alpha not provided, use optimal one
    if nargin < 3 || isempty(alpha)
        alpha_used = alpha_star;
    else
        alpha_used = alpha;
    end

    % Worst-case contraction factor
    rho_worst = max(abs(1 - alpha_used*m), abs(1 - alpha_used*L));
end
