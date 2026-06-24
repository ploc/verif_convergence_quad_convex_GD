function eps_fp = run_tiny(outfile, Q, P, ALPHA, x_opt, LAMBDA_MAX)
% Generate a Tiny .tiny file for one step of gradient descent,
% run Tiny, and extract the maximum floating-point error bound on the
% output variables nx1, nx2, ...
% Returns the largest ± error reported for any nx_i.

  N = length(x_opt);
    
    %% Write the .tiny file
    fid = fopen(outfile, 'w');
    if fid == -1
        error('Cannot open %s for writing.', outfile);
    end
    
    for i = 1:N
        fprintf(fid, 'real x%d;\n', i);
    end
    for i = 1:N
        fprintf(fid, 'real nx%d;\n', i);
    end
    fprintf(fid, 'real alpha;\n\n');
    
    fprintf(fid, 'alpha = %s;\n\n', real_str(ALPHA));
    
    for i = 1:N
        lo = x_opt(i) - LAMBDA_MAX;
        hi = x_opt(i) + LAMBDA_MAX;
        fprintf(fid, 'x%d = rand_real(%s, %s);\n', i, real_str(lo), real_str(hi));
    end
    fprintf(fid, '\n');
    
    for i = 1:N
        terms = {};
        for j = 1:N
            terms{end+1} = sprintf('%s*x%d', real_str(Q(i, j)), j);
        end
        rhs = strjoin(terms, ' + ');
        
        p_val = P(i);
        if p_val >= 0
            fprintf(fid, 'nx%d = x%d - alpha * (%s + %s);\n', ...
                i, i, rhs, real_str(p_val));
        else
            fprintf(fid, 'nx%d = x%d - alpha * (%s - %s);\n', ...
                i, i, rhs, real_str(-p_val));
        end
    end
    
    fclose(fid);
    fprintf('Wrote %s\n', outfile);
    
    %% Run Tiny
    TINY_BIN = '/Users/umutufkukurnaz/.opam/frama-wp/bin/tiny';
    cmd = sprintf('%s -v 2 -a intervals_double_err %s 2>&1', TINY_BIN, outfile);
    [status, output] = system(cmd);
    
    if status ~= 0
        fprintf('Tiny failed (exit %d). Output:\n%s\n', status, output);
        error('Tiny analysis failed.');
    end
    
    log_file = strrep(outfile, '.tiny', '.log');
    fid_log = fopen(log_file, 'w');
    fprintf(fid_log, '%s', output);
    fclose(fid_log);
    fprintf('Tiny log saved to %s\n', log_file);
    
    %% Parse output: find max ± error for nx1, nx2, ..., nxN
    % Match lines like:  nx1 : [...] + ±2.013861E-08
    % We grab the value after the ± symbol.
    
    eps_fp = 0;
    
    for i = 1:N
        % Pattern: nxN : [...] + ±<value>
        pattern = sprintf('nx%d\\s*:\\s*\\[[^\\]]*\\]\\s*\\+\\s*±([-+]?\\d*\\.?\\d+(?:[eE][-+]?\\d+)?)', i);
        tokens = regexp(output, pattern, 'tokens');
        
        if isempty(tokens)
            warning('Could not find error bound for nx%d in Tiny output.', i);
            continue;
        end
        
        % Take the last occurrence (most recent in the analysis)
        last_tok = tokens{end};
        err_val = abs(str2double(last_tok{1}));
        
        fprintf('  nx%d error: %.6e\n', i, err_val);
        
        if err_val > eps_fp
            eps_fp = err_val;
        end
    end
    
    if eps_fp == 0
        error('Failed to extract any error bound from Tiny. Check %s.', log_file);
    end
    
    fprintf('Extracted EPS_FP = %.6e from Tiny (max over nx_i)\n', eps_fp);
end


function s = real_str(val)
%REAL_STR  Format a number as a Tiny-compatible real literal.
    if val == floor(val) && abs(val) < 1e15
        s = sprintf('%d.0', val);
    else
        s = sprintf('%.17g', val);
    end
end