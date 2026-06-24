function [Q, g, x_opt, L_val, m_val, params] = polynomial_fit_qp(degree, n_data, t_range)

% Build the least-squares QP for polynomial fitting.
% Fits a polynomial p(t) = c_0 + c_1*t + ... + c_degree*t^degree
% to n_data points spaced over [t_range(1), t_range(2)].
%
% Inputs:
%   degree  -> polynomial degree (decision dim = degree+1)
%   n_data  -> number of data points (default: 5*degree)
%   t_range -> [t_min, t_max] for data point locations (default: [0, 1])
%
% Outputs:
%   Q, g, x_opt  -> QP parameters and ground-truth solution
%   L_val, m_val -> largest and smallest eigenvalues of Q
%   params       -> struct with auxiliary info (A, b, t, y_data)

    if nargin < 2, n_data  = 5 * degree; end
    if nargin < 3, t_range = [-1, 2];     end
    
    n = degree + 1;   % decision vector dimension
    m = n_data;       % number of data points
    
    % Sample data points uniformly in t_range
    % t = linspace(t_range(1), t_range(2), m)';
     %% Random sample locations
    t = sort(t_range(1) + (t_range(2) - t_range(1)) * rand(m, 1));
    
    % Build the Vandermonde matrix:
    % A(i, j) = t(i)^(j-1)
    A = zeros(m, n);
    for j = 1:n
        A(:, j) = t.^(j-1);
    end
    
    % Generate a known target polynomial and add noise
    % This gives a meaningful x_opt to converge to
    % Pick true coefficients depending on degree
    if degree == 2
        true_coeffs = [1; 2; 3];           % a + bt + ct^2
    elseif degree == 3
        true_coeffs = [-1; 5; -8; 4];      % strong cubic with inflection
    else
        true_coeffs = (1:n)';
    end

    %true_coeffs = (1:n)';   % e.g., [1; 2; 3; ...]
    y_nom = A * true_coeffs;
    noise = 0.1 * randn(m, 1);
    y_data = y_nom + noise;
    b = y_data;
    
    % Build the QP: min 1/2 x'*Q*x + g'*x
    Q = 2 * (A' * A);
    g = -2 * (A' * b);
    
    % Force exact symmetry
    Q = (Q + Q') / 2;
    
    % Solve via normal equations
    x_opt = Q \ (-g);
    
    % Eigenvalues
    eigs_Q = sort(eig(Q), 'descend');
    L_val = eigs_Q(1);
    m_val = eigs_Q(end);
    
    % Diagnostics
    fprintf('=== Polynomial fit QP ===\n');
    fprintf('  Polynomial degree: %d  (decision dim = %d)\n', degree, n);
    fprintf('  Number of data points: %d\n', m);
    fprintf('  Range of t: [%.2f, %.2f]\n', t_range(1), t_range(2));
    fprintf('  L = %.6e\n', L_val);
    fprintf('  m = %.6e\n', m_val);
    fprintf('  Condition number kappa = %.2e\n', L_val / m_val);
    fprintf('  ||x_opt - true_coeffs|| = %.4e\n', norm(x_opt - true_coeffs));
    fprintf('  ||Q*x_opt + g|| = %.3e (should be ~0)\n', norm(Q*x_opt + g));
    
    % Pack auxiliary info
    params.A           = A;
    params.b           = b;
    params.t           = t;
    params.y_data      = y_data;
    params.true_coeffs = true_coeffs;
end