clc; clear;

%% ============= OUTER LOOP =============
for problem_type_iter = {'ls'}
    problem_type = problem_type_iter{1};
    
    fprintf('\n##########################################\n');
    fprintf('### PROBLEM TYPE: %s\n', upper(problem_type));
    fprintf('##########################################\n');
    
    %% Configuration: 50 runs for each degree
    if strcmp(problem_type, 'ls')
        n_runs_per_degree = 1;
        degrees_to_run    = [2];
        
        configs = {};
        for deg = degrees_to_run
            for r = 1:n_runs_per_degree
                configs{end+1} = struct(...
                    'degree', deg, ...
                    'n_data', 50, ...
                    't_range', [0, 1], ...
                    'seed',    r);    % use the run index as the RNG seed
            end
        end
    elseif strcmp(problem_type, 'oid')
        configs = {
            % struct('N_horizon', 200, 'delta', 0,   'eta', 0.005)
            % struct('N_horizon', 200, 'delta', 0,   'eta', 0.05)
            % struct('N_horizon', 200, 'delta', 0.3, 'eta', 0.05)
        };
    end
    
    %% Common framework parameters
    TOL     = 1e-5;
    TIMEOUT = 50;
    FRAMA_C = '/Users/umutufkukurnaz/.opam/frama-wp/bin/frama-c';
    
    %% Run sweep
    results = cell(length(configs), 1);
    
    for k = 1:length(configs)
        cfg = configs{k};
        fprintf('\n========== Run %d/%d ==========\n', k, length(configs));
        
        %% Step 1: Set up the problem
        switch problem_type
            case 'ls'
                % Use the seed to make this run reproducible
                rng(cfg.seed);
                
                [Q, g, x_opt, L_val, m_val, ~] = polynomial_fit_qp_rand(...
                    cfg.degree, cfg.n_data, cfg.t_range);
                N = cfg.degree + 1;
                problem_tag = sprintf('ls_deg%d_seed%d', cfg.degree, cfg.seed);
                
            case 'oid'
                [Q, g, x_opt, L_val, m_val, ~] = optimal_input_design_qp(...
                    cfg.N_horizon, cfg.delta, cfg.eta);
                N = cfg.N_horizon + 1;
                problem_tag = sprintf('oid_N%d_d%s_e%s', cfg.N_horizon, ...
                    strrep(sprintf('%g', cfg.delta), '.', '_'), ...
                    strrep(sprintf('%g', cfg.eta),   '.', '_'));
        end
        
        fprintf('  Config: %s (dim %d)\n', problem_tag, N);
        
        %% Steps 2-6: same pipeline for both
        [Q_diag, U, x_opt_rot, g_rot] = diagonalize_qp(Q, g, x_opt);
        
        mu_max = max(norm(x_opt), 10);
        ALPHA  = 2 / (L_val + m_val);
        EPS_FP = run_tiny(sprintf('gd_step_%s.tiny', problem_tag), Q, g, ALPHA, x_opt, mu_max);

        RHO_best = bisect_rho(L_val, m_val, ALPHA, 1);
        RHO      = RHO_best;
        SQRTN   = sqrt(N);
        tau_inf = SQRTN * EPS_FP / (1 - RHO);
        if TOL <= tau_inf
            error(['Tolerance %g is below the asymptotic floor %g. ' ...
                   'Increase TOL or improve RHO.'], TOL, tau_inf);
        end
        %N_IT     = numiter_conservative(RHO, mu_max, TOL, EPS_FP, N);
        N_IT = ceil(log((TOL - tau_inf) / (mu_max - tau_inf)) / log(RHO));

        if ~isfinite(N_IT) || N_IT <= 0
            fprintf('  SKIP: N_IT = %g (RHO=%g may be too close to 1).\n', N_IT, RHO);
            results{k} = struct(...
                'cfg',       cfg, ...
                'N',         N, ...
                'L',         L_val, ...
                'm',         m_val, ...
                'RHO',       RHO, ...
                'EPS_FP',    EPS_FP, ...
                'N_IT',      NaN, ...
                'proved',    NaN, ...
                'total',     NaN, ...
                'wall_time', NaN, ...
                'max_prover_ms', NaN, ...
                'status',    'SKIP');
            continue;
        end
        
        params = struct(...
            'N',        N, ...
            'Q',        Q_diag, ...
            'L',        L_val, ...
            'm',        m_val, ...
            'ALPHA',    ALPHA, ...
            'TOL',      TOL, ...
            'EPS_FP',   EPS_FP, ...
            'mu_max',   mu_max, ...
            'N_IT',     N_IT, ...
            'RHO',      RHO, ...
            'RHO_best', RHO_best);
        
        outfile = sprintf('%s.c', problem_tag);
        gen_framac_dim(outfile, params);
        fprintf('  Generated: %s\n', outfile);
        
        cmd = sprintf(...
            '%s -wp -wp-timeout %d -wp-model real -wp-prover alt-ergo,cvc5,z3 %s 2>&1', ...
            FRAMA_C, TIMEOUT, outfile);
        fprintf('  Running...\n');
        
        t_start = tic;
        [status, output] = system(cmd);
        wall_time = toc(t_start);
        
        output = regexprep(output, '\x1b\[[0-9;]*[a-zA-Z]', '');
        
        tok = regexp(output, 'Proved goals:\s+(\d+)\s*/\s*(\d+)', 'tokens', 'once');
        if isempty(tok)
            proved = NaN; total = NaN;
        else
            proved = str2double(tok{1});
            total  = str2double(tok{2});
        end
        
        prover_summary = parse_prover_times(output);
        max_prover_ms  = extract_max_prover_ms(prover_summary);
        
        if ~isnan(proved) && proved == total && total > 0
            status_str = 'PASS';
        else
            status_str = 'FAIL';
        end
        
        fprintf('  %s: %d / %d  wall=%.1fs  max_prover=%dms  (exit=%d)\n', ...
            status_str, proved, total, wall_time, max_prover_ms, status);
        
        results{k} = struct(...
            'cfg',       cfg, ...
            'N',         N, ...
            'L',         L_val, ...
            'm',         m_val, ...
            'RHO',       RHO, ...
            'EPS_FP',    EPS_FP, ...
            'N_IT',      N_IT, ...
            'proved',    proved, ...
            'total',     total, ...
            'wall_time', wall_time, ...
            'max_prover_ms', max_prover_ms, ...
            'status',    status_str);
    end
    
    %% Print summary
    fprintf('\n=== Summary for %s ===\n', problem_type);
    print_aggregated_summary(results);
    
    %% Generate LaTeX table (aggregated by degree)
    tex_file = sprintf('results_%s.tex', problem_type);
    write_latex_table_aggregated(results, tex_file, problem_type);
    fprintf('LaTeX table written to %s\n', tex_file);
end

%% ============= Helper functions =============

function print_aggregated_summary(results)
    % Group by degree (or by config if oid)
    degrees = [];
    for k = 1:length(results)
        r = results{k};
        if isfield(r.cfg, 'degree')
            degrees(end+1) = r.cfg.degree;
        end
    end
    
    unique_degrees = unique(degrees);
    for d = unique_degrees
        wall_times = [];
        N_ITs = [];
        RHOs = [];
        pass_count = 0;
        total_count = 0;
        for k = 1:length(results)
            r = results{k};
            if r.cfg.degree == d && ~strcmp(r.status, 'SKIP')
                wall_times(end+1) = r.wall_time;
                N_ITs(end+1)      = r.N_IT;
                RHOs(end+1)       = r.RHO;
                total_count       = total_count + 1;
                if strcmp(r.status, 'PASS')
                    pass_count = pass_count + 1;
                end
            end
        end
        if isempty(wall_times)
            fprintf('  Degree %d: all runs skipped\n', d);
        else
            fprintf('  Degree %d (n=%d, %d PASS): wall_time mean=%.1fs std=%.1fs, N_IT mean=%.0f, RHO mean=%.4f\n', ...
                d, total_count, pass_count, mean(wall_times), std(wall_times), mean(N_ITs), mean(RHOs));
        end
    end
end

function write_latex_table_aggregated(results, outfile, problem_type)
    fid = fopen(outfile, 'w');
    if fid == -1, error('Cannot open %s for writing.', outfile); end
    
    if strcmp(problem_type, 'ls')
        caption = ['Aggregated verification results for least-squares ' ...
                   'polynomial fitting over 50 random datasets per degree. ' ...
                   'Values are mean $\\pm$ standard deviation.'];
        label = 'tab:ls_results_aggregated';
        
        fprintf(fid, '\\begin{table}[t]\n');
        fprintf(fid, '  \\centering\n');
        fprintf(fid, '  \\caption{%s}\n', caption);
        fprintf(fid, '  \\label{%s}\n', label);
        fprintf(fid, '  \\begin{tabular}{c|c|c|c|c|c|c|c|c}\n');
        fprintf(fid, '    \\hline\n');
        fprintf(fid, '    $n$ & Dim & $L/m$ & $\\rho$ & $\\varepsilon_{FP}$ & $N_{IT}$ & PASS & Time (s) & Runs \\\\\n');
        fprintf(fid, '    \\hline\n');
        
        % Group results by degree
        degrees = [];
        for k = 1:length(results)
            degrees(end+1) = results{k}.cfg.degree;
        end
        unique_degrees = unique(degrees);
        
        for d = unique_degrees
            % Collect stats for this degree
            valid_results = {};
            for k = 1:length(results)
                r = results{k};
                if r.cfg.degree == d && ~strcmp(r.status, 'SKIP')
                    valid_results{end+1} = r;
                end
            end
            if isempty(valid_results), continue; end
            
            n_runs = length(valid_results);
            n_pass = 0;
            wall_times = zeros(1, n_runs);
            N_ITs = zeros(1, n_runs);
            RHOs = zeros(1, n_runs);
            condnums = zeros(1, n_runs);
            EPS_FPs = zeros(1, n_runs);
            for k = 1:n_runs
                r = valid_results{k};
                wall_times(k) = r.wall_time;
                N_ITs(k) = r.N_IT;
                RHOs(k) = r.RHO;
                condnums(k) = r.L/r.m;
                EPS_FPs(k) = r.EPS_FP;
                if strcmp(r.status, 'PASS')
                    n_pass = n_pass + 1;
                end
            end
            
            % Format the row
            r1 = valid_results{1};
            fprintf(fid, '    %d & %d & %.2e $\\pm$ %.1e & %.4f $\\pm$ %.4f & %.2e $\\pm$ %.1e & %.0f $\\pm$ %.0f & %d/%d & %.1f $\\pm$ %.1f & %d \\\\\n', ...
                d, r1.N, ...
                mean(condnums), std(condnums), ...
                mean(RHOs), std(RHOs), ...
                mean(EPS_FPs), std(EPS_FPs), ...
                mean(N_ITs), std(N_ITs), ...
                n_pass, n_runs, ...
                mean(wall_times), std(wall_times), ...
                n_runs);
        end
        
    else  % oid (unchanged)
        % ... your existing oid code ...
    end
    
    fprintf(fid, '    \\hline\n');
    fprintf(fid, '  \\end{tabular}\n');
    fprintf(fid, '\\end{table}\n');
    
    fclose(fid);
end
%% ============= Helper functions =============

function summary_str = parse_prover_times(output)
    lines = regexp(output, '(?:Alt-Ergo|CVC5|Z3|Qed)\s*[\d.]*:?\s*\d+\s*\([^\)]*\)', 'match');
    if isempty(lines)
        summary_str = '';
    else
        summary_str = strjoin(lines, ' | ');
    end
end

function max_ms = extract_max_prover_ms(summary_str)
    if isempty(summary_str), max_ms = NaN; return; end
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
%% Keep your other helpers as-is:
%   - parse_prover_times
%   - extract_max_prover_ms
%   - struct_to_string (no longer used here but keep it)