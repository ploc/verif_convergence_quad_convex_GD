
function [D, V, eigvals, err, L, m] = diagonalize_Q(Q)
%DIAGONALIZE_Q  Eigen-diagonalization of a symmetric matrix Q
%   Q = V * D * V'
%   D : diagonal matrix of eigenvalues
%   V : orthonormal eigenvectors (columns)
%   eigvals : eigenvalues as a vector
%   err : ||Q - V*D*V'||_F (numerical check)

    % Enforce symmetry (safe against tiny numerical asymmetry)
    Q = 0.5 * (Q + Q.');

    % Eigen-decomposition for symmetric matrices
    [V, D] = eig(Q);

    eigvals = diag(D);
    err = norm(Q - V*D*V.', 'fro');
    m = min(eigvals);
    L = max(eigvals);
end
