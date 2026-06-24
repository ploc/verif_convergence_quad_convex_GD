clc; clear;

%% Automated Matlab-Frama C Proof Code for the Experiments

% Step 1: Set up the optimal input design problem -> optimal_input_design_qp.m
%         or
%         Set up polynomial fitting with LS       -> polynomial_fit_qp.m 
% Step 2: Diagonalize the Q matrix                -> diagonalize_qp.m
% Step 3: Compute the floating point error        -> run_tiny.m
% Step 4: Compute rho via LMI bisection           -> bisect_rho.m
%                                                    -> build_iqc_system
%                                                    -> LMI_check
% Step 5: Compute the required # iterations       -> numiter_conservative.m
% Step 6: Generate the C file and run Frama-C     -> gen_framac_dim.m

%% Step 1: Set up the problem
% Choose problem type
problem_type = 'ls';   % 'ls' for least-squares, 'oid' for optimal input design

switch problem_type
    case 'ls'
        % Least-squares problem (polynomial fitting)
        degree   = 1;        % polynomial degree (decision dim = degree + 1)
        n_data   = 100;      % number of data points
        t_range  = [0, 1];   % time range
        [Q, g, x_opt, L_val, m_val, p_info] = polynomial_fit_qp(degree, n_data, t_range);
        N = degree + 1;
        problem_tag = sprintf('ls_deg%d', degree);
        
    case 'oid'
        % Optimal input design problem
        N_horizon = 5;
        delta     = 0.3;
        eta       = 0.5;
        [Q, g, x_opt, L_val, m_val, p_info] = optimal_input_design_qp(N_horizon, delta, eta);
        N = N_horizon + 1;
        problem_tag = sprintf('oid_N%d', N_horizon);
        
    otherwise
        error('Unknown problem_type: %s', problem_type);
end

fprintf('=== Problem: %s (dimension %d) ===\n', problem_tag, N);

%% Step 2: Diagonalize the Q matrix
[Q_diag, U, x_opt_rot, g_rot] = diagonalize_qp(Q,g,x_opt);

%% Step 3: Compute the floating point error
mu_max     = max(norm(x_opt), 10); 
ALPHA      = 2 / (L_val+m_val);   
EPS_FP     = run_tiny('gd_step.tiny', Q, g, ALPHA, x_opt, mu_max);

%% Step 4: Compute rho via LMI bisection   

RHO_best = bisect_rho(L_val, m_val, ALPHA, 1);
RHO = RHO_best;

%% Step 5: Compute the required # iterations
TOL        = 1e-6;
N_IT       = numiter_conservative(RHO, mu_max, TOL, EPS_FP, N);

%% Step 6: Generate the C file and run Frama-C

params = struct(...
    'N',          N, ...
    'Q',          Q_diag, ...
    'L',          L_val, ...
    'm',          m_val, ...
    'ALPHA',      ALPHA, ...
    'TOL',        TOL, ...
    'EPS_FP',     EPS_FP, ...
    'mu_max',     mu_max, ...
    'N_IT',       N_IT, ...
    'RHO',        RHO, ...
    'RHO_best',   RHO_best);

TIMEOUT = 10;
FRAMA_C = '/Users/umutufkukurnaz/.opam/frama-wp/bin/frama-c';

    outfile = sprintf('%s_%d_by_%d.c',problem_tag, N, N);
    gen_framac_dim(outfile, params);
    fprintf('  Generated: %s\n', outfile);

    cmd = sprintf(...
        '%s -wp -wp-timeout %d -wp-model real -wp-prover alt-ergo,cvc5,z3 %s 2>&1', ...
        FRAMA_C, TIMEOUT, outfile);
    fprintf('  Running...\n');

    % --- timing ---
    t_start = tic;
    [status, output] = system(cmd);
    wall_time = toc(t_start);
    % --- end timing ---

    output = regexprep(output, '\x1b\[[0-9;]*[a-zA-Z]', '');

    % Parse "Proved goals: X / Y"
    tok = regexp(output, 'Proved goals:\s+(\d+)\s*/\s*(\d+)', 'tokens', 'once');
    if isempty(tok)
        proved = NaN; total = NaN;
    else
        proved = str2double(tok{1});
        total  = str2double(tok{2});
    end

    % Parse per-prover summary lines (e.g., "Alt-Ergo 2.6.2: 8 (15ms-89ms-399ms)")
    prover_summary = parse_prover_times(output);
    max_prover_ms  = extract_max_prover_ms(prover_summary);

    if ~isnan(proved) && proved == total && total > 0
        status_str = 'PASS';
    else
        status_str = 'FAIL';
    end

    fprintf('  %s: %d / %d  wall=%.1fs  max_prover=%dms  (exit=%d)\n', ...
        status_str, proved, total, wall_time, max_prover_ms, status);
    if ~isempty(prover_summary)
        fprintf('  prover summary: %s\n', prover_summary);
    end

    if strcmp(status_str, 'FAIL')
        fail_lines = regexp(output, '\[(?:Timeout|Failure)\][^\n]*', 'match');
        for f = 1:length(fail_lines)
            fprintf('    %s\n', strtrim(fail_lines{f}));
        end
    end
    
    eig_Q = sort(eig(Q), 'descend');
    rows = {N, mat2str(eig_Q, 4), outfile, status_str, ...
        proved, total, wall_time, max_prover_ms, prover_summary};


T = cell2table(rows, 'VariableNames', ...
    {'dim', 'eigenvalues', 'filename', 'status', 'proved', 'total', ...
     'wall_s', 'max_prover_ms', 'prover_summary'});

fprintf('\n=== Summary ===\n');
disp(T);


function summary_str = parse_prover_times(output)
% Extract lines like "Alt-Ergo 2.6.2: 8 (15ms-89ms-399ms)" or
% "CVC5 1.3.3: 2 (10ms-27ms)" from the frama-c output.
% Returns a single string joining all prover lines.
lines = regexp(output, '(?:Alt-Ergo|CVC5|Z3|Qed)\s*[\d.]*:?\s*\d+\s*\([^\)]*\)', 'match');
if isempty(lines)
    summary_str = '';
else
    summary_str = strjoin(lines, ' | ');
end
end

function max_ms = extract_max_prover_ms(summary_str)
% Find the largest "Nms" value mentioned in the summary string.
% Returns NaN if no timing info found.
if isempty(summary_str), max_ms = NaN; return; end

% Match all "<number>ms" or "<number>.<frac>s"
nums_ms = regexp(summary_str, '(\d+(?:\.\d+)?)ms',  'tokens');
nums_s  = regexp(summary_str, '(\d+(?:\.\d+)?)s(?!\w)', 'tokens');

all_ms = [];
for k = 1:length(nums_ms)
    all_ms(end+1) = str2double(nums_ms{k}{1});
end
for k = 1:length(nums_s)
    all_ms(end+1) = str2double(nums_s{k}{1}) * 1000;
end

if isempty(all_ms)
    max_ms = NaN;
else
    max_ms = max(all_ms);
end
end