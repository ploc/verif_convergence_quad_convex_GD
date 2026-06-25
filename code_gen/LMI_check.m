function feas = LMI_check(Ghat, M, rho)
    global LMI_VERBOSE
    if isempty(LMI_VERBOSE), LMI_VERBOSE = true; end
    
    % Solves the LMI of Theorem 4 (with IQC):
    %
    %  [Ah Bh]'*P*[Ah Bh] - rho^2*blkdiag(P,0) + [Ch Dh]'*Mblk*[Ch Dh] <= 0
    %
    % Variables: P > 0, lambda >= 0
    % Homogeneity broken by: lambda == 1
    
    [Ah, Bh, Ch, Dh] = ssdata(Ghat);
    n   = size(Ah, 1);
    nu  = size(Bh, 2);
    ni  = size(M,  1) / 2;    % number of IQC blocks
    
    cvx_begin sdp quiet
        variable P(n,n) symmetric
        variable lambda(ni) nonnegative
    
        % Build block multiplier
        Mblk = M * kron(diag(lambda), eye(2));
    
        % Strict positivity of P
        P >= 1e-6 * eye(n)                                         %#ok<VUNUS>
    
        % Break homogeneity
        lambda == 1                                                 %#ok<EQEFF>
    
        % Main LMI (Theorem 4)
        [Ah, Bh]' * P * [Ah, Bh] ...
        - rho^2 * blkdiag(P, zeros(nu)) ...
        + [Ch, Dh]' * Mblk * [Ch, Dh] <= 0                        %#ok<VUNUS>
    
    cvx_end
    
    switch cvx_status
        case 'Solved'
            feas = 1;
        otherwise
            feas = 0;
    end

    if LMI_VERBOSE
        fprintf('rho=%.4f | cvx_status=%-12s | feas=%d\n', rho, cvx_status, feas);
    end
end