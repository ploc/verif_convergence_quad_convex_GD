

% N = size(Q);
% Q = [2   1   3   1; 
%      1   5   2   2;
%      3   3   8   4;
%      1   2   4   6]; 4x4
% Q = [ ...
%  10  2  1  3  2  1  0  1  2  1;
%   2 12  3  2  1  2  1  0  1  2;
%   1  3 14  4  2  1  1  2  0  1;
%   3  2  4 15  3  2  1  1  2  0;
%   2  1  2  3 11  2  1  0  1  1;
%   1  2  1  2  2 13  3  1  0  1;
%   0  1  1  1  1  3 12  2  1  0;
%   1  0  2  1  0  1  2 11  2  1;
%   2  1  0  2  1  0  1  2 13  3;
%   1  2  1  0  1  1  0  1  3 12 ]; 10x10

% 30x30 took 10'49s to prove

N = 4;
A = randn(N);
Q = A'*A + 1e-3*eye(N);
x_opt = ones(N(1),1);

[D, V, eigvals, err, L, m] = diagonalize_Q(Q);

[alpha_used, rho_worst] = lessard_gd_params(0.1411,7.8038,1/(7.8038)); 
% can be used as lessard_gd_params(m, L, alpha) 
% if you have choosen different alpha!

% ---- Choose mode ----
use_hidden_Q = false;   % <-- change to false for fixed-Q file

% ---- Generate code ----
if use_hidden_Q
    code = gen_framac_hid(Q, x_opt, alpha_used, rho_worst);
    filename = sprintf('%d_by_%d_free_Q.c', N, N);
else
    code = gen_framac(Q, x_opt, alpha_used, rho_worst);
    filename = sprintf('%d_by_%d.c', N, N);
end

% ---- Write file ----
fid = fopen(filename, 'w');
assert(fid ~= -1, 'Could not open output file: %s', filename);
fprintf(fid, '%s', code);
fclose(fid);

fprintf('Wrote: %s\n', filename);

