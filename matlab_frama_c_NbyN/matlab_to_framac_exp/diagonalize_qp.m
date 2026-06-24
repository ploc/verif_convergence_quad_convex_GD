function [Q_diag, U, x_opt_rot,p_rot] = diagonalize_qp(Q, p, x_opt)

% Rotate the QP into eigencoordinates so the Q is diagonal.

% Given the QP                         min 1/2 x' Q x + p' x, 
% define f = U' * x for orthogonal U
% from Q = U * D * U'.
% The QP becomes                       min 1/2 f' D f + p_rot' f
% where D is diagonal.

    [U, D] = eig(Q);
    Q_diag = D;
    p_rot = U' * p;
    x_opt_rot = U' * x_opt;
    
    % params_rot.U = U;
    % params_rot.g_rot = g_rot;
    
    % Sanity check
    residual = norm(Q * U - U * D, 'fro');
    fprintf('=== Diagonalization ===\n');
    fprintf('  ||Q*U - U*D||_F = %.3e (should be ~machine eps)\n', residual);
    
    if residual > 1e-10
        warning('Eigendecomposition residual is large. Check precision.');
    end
    
    % Verify x_opt in rotated coordinates
    fprintf('  ||Q_diag*x_opt_rot + g_rot|| = %.3e\n', ...
            norm(D*x_opt_rot + p_rot));
end