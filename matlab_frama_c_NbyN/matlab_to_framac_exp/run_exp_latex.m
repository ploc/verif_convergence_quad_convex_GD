clc; clear;

%% ============= OUTER LOOP =============
for problem_type_iter = {'ls'}
    problem_type = problem_type_iter{1};
    
    fprintf('\n##########################################\n');
    fprintf('### PROBLEM TYPE: %s\n', upper(problem_type));
    fprintf('##########################################\n');
    
    %% Configuration: list of structs, one per run
    if strcmp(problem_type, 'ls')
        configs = {
            struct('degree', 1, 'n_data', 50, 't_range', [-2, 2])
            % struct('degree', 1, 'n_data', 50, 't_range', [0, 1])
            % struct('degree', 1, 'n_data', 50, 't_range', [0, 1])
            % struct('degree', 1, 'n_data', 50, 't_range', [0, 1])
            % struct('degree', 1, 'n_data', 50, 't_range', [0, 1])
        };
    elseif strcmp(problem_type, 'oid')
        configs = {
            
        
            %struct('N_horizon', 200, 'delta', 0,   'eta', 0.005)
            %struct('N_horizon', 200, 'delta', 0,   'eta', 0.05)
            %struct('N_horizon', 200, 'delta', 0.3, 'eta', 0.05)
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
                [Q, g, x_opt, L_val, m_val, ~] = polynomial_fit_qp(...
                    cfg.degree, cfg.n_data, cfg.t_range);
                N = cfg.degree + 1;
                problem_tag = sprintf('ls_deg%d', cfg.degree);
                
            case 'oid'
                [Q, g, x_opt, L_val, m_val, ~] = optimal_input_design_qp(...
                    cfg.N_horizon, cfg.delta, cfg.eta);
                N = cfg.N_horizon + 1;
                % Format tag for the filename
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
        N_IT     = numiter_conservative(RHO, mu_max, TOL, EPS_FP, N);
        
        % Skip if N_IT invalid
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
    for k = 1:length(results)
        r = results{k};
        fprintf('  %s\n', struct_to_string(r));
    end
    
    %% Generate LaTeX table
    tex_file = sprintf('results_%s.tex', problem_type);
    write_latex_table(results, tex_file, problem_type);
    fprintf('LaTeX table written to %s\n', tex_file);
end

%% ============= Helper functions =============

function write_latex_table(results, outfile, problem_type)
    fid = fopen(outfile, 'w');
    if fid == -1, error('Cannot open %s for writing.', outfile); end
    
    if strcmp(problem_type, 'ls')
        caption = ['Verification results for least-squares polynomial ' ...
                   'fitting at increasing polynomial degree.'];
        label = 'tab:ls_results';
        fprintf(fid, '\\begin{table}[t]\n');
        fprintf(fid, '  \\centering\n');
        fprintf(fid, '  \\caption{%s}\n', caption);
        fprintf(fid, '  \\label{%s}\n', label);
        fprintf(fid, '  \\begin{tabular}{|c|c|c|c|c|c|c|}\n');
        fprintf(fid, '    \\hline\n');
        fprintf(fid, '    $n$ & Dim & $L/m$ & $\\rho$ & $\\varepsilon_{FP}$ & $N_{IT}$ & Goals & Time (s) \\\\\n');
        fprintf(fid, '    \\hline\n');
        
        for k = 1:length(results)
            r = results{k};
            if isnan(r.N_IT)
                fprintf(fid, '    %d & %d  & %.4f & %.2e & --- & --- & --- \\\\\n', ...
                    r.cfg.degree, r.N, r.RHO, r.EPS_FP);
            else
                fprintf(fid, '    %d & %d & %.4f & %.2e & %d & %d/%d & %.1f \\\\\n', ...
                    r.cfg.degree, r.N, r.RHO, r.EPS_FP, r.N_IT, ...
                    r.proved, r.total, r.wall_time);
            end
        end
        
    else  % oid
        caption = ['Verification results for optimal input design with ' ...
                   '$N_h = 5$ and varying $(\\delta, \\eta)$ pairs as in ' ...
                   'Boyd \\& Vandenberghe.'];
        label = 'tab:oid_results';
        fprintf(fid, '\\begin{table}[t]\n');
        fprintf(fid, '  \\centering\n');
        fprintf(fid, '  \\caption{%s}\n', caption);
        fprintf(fid, '  \\label{%s}\n', label);
        fprintf(fid, '  \\begin{tabular}{c|c|c|c|c|c|c|c|c}\n');
        fprintf(fid, '    \\hline\n');
        fprintf(fid, '    $\\delta$ & $\\eta$ & Dim & $L/m$ & $\\rho$ & $\\varepsilon_{FP}$ & $N_{IT}$ & Goals & Time (s) \\\\\n');
        fprintf(fid, '    \\hline\n');
        
        for k = 1:length(results)
            r = results{k};
            if isnan(r.N_IT)
                fprintf(fid, '    %g & %g & %d & %.4f & %.2e & --- & --- & --- \\\\\n', ...
                    r.cfg.delta, r.cfg.eta, r.N, r.RHO, r.EPS_FP);
            else
                fprintf(fid, '    %g & %g & %d & %.4f & %.2e & %d & %d/%d & %.1f \\\\\n', ...
                    r.cfg.delta, r.cfg.eta, r.N, r.RHO, r.EPS_FP, r.N_IT, ...
                    r.proved, r.total, r.wall_time);
            end
        end
    end
    
    fprintf(fid, '    \\hline\n');
    fprintf(fid, '  \\end{tabular}\n');
    fprintf(fid, '\\end{table}\n');
    
    fclose(fid);
end

function s = struct_to_string(r)
    if isnan(r.N_IT)
        s = sprintf('N=%d  RHO=%.4f  STATUS=SKIP', r.N, r.RHO);
    else
        s = sprintf('N=%d  RHO=%.4f  N_IT=%d  goals=%d/%d  time=%.1fs  %s', ...
            r.N, r.RHO, r.N_IT, r.proved, r.total, r.wall_time, r.status);
    end
end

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