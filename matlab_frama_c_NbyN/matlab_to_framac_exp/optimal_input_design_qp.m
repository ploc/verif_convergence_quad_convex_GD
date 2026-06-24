function [Hess, g, x_opt, L_val, m_val, params] = optimal_input_design_qp(N_horizon, delta, eta)
% Build the optimal input design QP, solve it, and return the data
% needed for the Frama-C verification pipeline.
%
% Inputs:
%   N_horizon - horizon length (decision vector is (N_horizon+1)-dimensional)
%   delta     - weight on input variation term (J_der)
%   eta       - weight on input magnitude term (J_mag)
%
% Outputs:
%   Hess  - QP Hessian (symmetric positive definite, (N+1)x(N+1))
%   g     - QP linear term ((N+1)x1)
%   x_opt - optimal input sequence from quadprog
%   L_val - largest eigenvalue of Hess
%   m_val - smallest eigenvalue of Hess
%   params - struct with auxiliary info (Tconv, y_des, etc.)

    if nargin < 1, N_horizon = 5; end
    if nargin < 2, delta = 0.3;   end
    if nargin < 3, eta = 0.05;    end

    nu = N_horizon + 1;   % dimension of decision vector
    t  = (0:N_horizon)';

    % === Build the impulse response h (truncated for short horizon) ===
    h_full = (1/9) * (0.9).^t .* (1 - 0.4*cos(2*t));

    % === Convolution matrix T (lower-triangular Toeplitz) ===
    Tconv = toeplitz(h_full, [h_full(1) zeros(1, nu-1)]);

    % === Reference signal y_des: same step-like shape, downscaled ===
    n1 = round(nu/5);
    n2 = round(nu/4);
    n3 = round(nu/4);
    n4 = nu - n1 - n2 - n3;
    y_des = [zeros(n1,1); ones(n2,1); -ones(n3,1); zeros(n4,1)];

    % === First-difference matrix D (size (nu-1) x nu) ===
    D = [-eye(nu-1) zeros(nu-1,1)] + [zeros(nu-1,1) eye(nu-1)];

    % === Build QP: minimize (1/2) u' Hess u + g' u ===
    % J_track + delta*J_der + eta*J_mag
    % = (1/(N+1)) ||T u - y_des||^2 + delta/N ||D u||^2 + eta/(N+1) ||u||^2
    %
    % Expanding:
    % (1/(N+1)) (u' T'T u - 2 y_des' T u + ...) + delta/N u' D'D u + eta/(N+1) u' u
    %
    % Quadratic part: u' [T'T/(N+1) + delta/N D'D + eta/(N+1) I] u
    % Linear part:   -2 (y_des' T / (N+1)) u

    Q_track = (Tconv' * Tconv) / nu;
    Q_der   = (D' * D)         / N_horizon;
    Q_mag   = eye(nu)          / nu;

    % quadprog convention: minimize (1/2) u' Hess u + g' u
    % Our cost has u' * Q * u (no factor of 1/2), so Hess = 2*Q
    Hess = 2 * (Q_track + delta*Q_der + eta*Q_mag);
    g    = -2 * (Tconv' * y_des) / nu;

    % Enforce exact symmetry (numerical cleanup)
    Hess = (Hess + Hess') / 2;

    % === Solve with quadprog ===
    options = optimoptions('quadprog', 'Display', 'off');
    x_opt = quadprog(Hess, g, [], [], [], [], [], [], [], options);

    % === Eigenvalue info ===
    eigs = sort(eig(Hess), 'descend');
    L_val = eigs(1);
    m_val = eigs(end);

    % === Diagnostics ===
    fprintf('=== Optimal Input Design QP ===\n');
    fprintf('  Horizon N = %d  (decision vector dim = %d)\n', N_horizon, nu);
    fprintf('  delta = %.4f, eta = %.4f\n', delta, eta);
    fprintf('  Eigenvalues of Hess: L = %.6f, m = %.6f\n', L_val, m_val);
    fprintf('  Condition number kappa = %.2f\n', L_val / m_val);
    fprintf('  Optimal cost J* = %.6e\n', 0.5*x_opt'*Hess*x_opt + g'*x_opt);
    fprintf('  ||x_opt|| = %.4f\n', norm(x_opt));

    % Verify x_opt satisfies Hess*x_opt + g = 0 (gradient zero)
    grad_norm = norm(Hess*x_opt + g);
    fprintf('  ||Hess*x_opt + g|| = %.3e (should be ~0)\n', grad_norm);

    % === Pack auxiliary parameters ===
    params.Tconv  = Tconv;
    params.y_des  = y_des;
    params.D      = D;
    params.delta  = delta;
    params.eta    = eta;
    params.h_full = h_full;
end