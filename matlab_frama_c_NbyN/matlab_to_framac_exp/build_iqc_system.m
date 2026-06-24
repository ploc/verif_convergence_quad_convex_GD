function [Ghat, M] = build_iqc_system(L, m, ALPHA, d)
% Build the augmented LFT model Ghat and IQC multiplier M.
%
% Inputs:
%   L, m   : Lipschitz / strong-convexity bounds
%   ALPHA  : gradient descent stepsize
%   d      : dimension of the underlying quadratic (default: 1)
%
% Output:
%   Ghat   : state-space, augmented to expose (y, u) then filtered by Psi
%   M      : IQC multiplier matrix (4d × 4d when filtered through Psi)

    if nargin < 4, d = 1; end

    I = eye(d);
    Z = zeros(d);

    % G_aug: the algorithm's LTI block exposing (y, u)
    % Scalar gradient descent generalizes to dimension d trivially:
    % A = I, B = -ALPHA*I, C = I, D = 0
    A_aug = I;
    B_aug = -ALPHA * I;
    C_aug = [I; Z];        % (2d × d): outputs are (y; u)
    D_aug = [Z; I];        % (2d × d): u feeds directly to second output channel

    G_aug = ss(A_aug, B_aug, C_aug, D_aug, 1);

    % Psi and M from generateIQC (for the given dimension)
    [Psi, M] = generateIQC_d(L, m, d);

    % Cascade: z = Psi(y; u) = Psi * (output of G_aug)
    % series() composes Psi after G_aug
    Ghat = series(G_aug, Psi);
end


function [Psi, M] = generateIQC_d(L, m, d)
% Generalized version of your generateIQC for arbitrary dimension d.
    I = eye(d);
    Z = zeros(d);

    Psi_mat = [ L*I, -I;
               -m*I,  I];

    Psi = ss([], [], [], Psi_mat, 1);

    M = [Z, I;
         I, Z];
end