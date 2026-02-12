function T = run_auto_framac(minN, maxN, use_hidden_Q, timeout_sec)
%BENCH_GEN_AND_RUN Generate C files for N=minN..maxN and run Frama-C from a login shell.
%
% Requires:
%   - gen_framac(...) and/or gen_framac_hid(...)
%   - diagonalize_Q(...)
%   - lessard_gd_params(...)
%   - frama-c + alt-ergo available in your normal Terminal PATH
%
% Output:
%   T: table with N, filename, exit status, max Alt-Ergo ms, proved ratio line.

  if nargin < 1, minN = 2; end
  if nargin < 2, maxN = 20; end
  if nargin < 3, use_hidden_Q = false; end
  if nargin < 4, timeout_sec = 1000; end

  Ns = (minN:maxN).';
  files = strings(numel(Ns),1);
  exitStatus = nan(numel(Ns),1);
  altMaxMs = nan(numel(Ns),1);
  provedLine = strings(numel(Ns),1);
  FRAMAC = "/Users/umutufkukurnaz/.opam/frama-wp/bin/frama-c";
  ALTERGO = "/Users/umutufkukurnaz/.opam/frama-wp/bin/alt-ergo";
  
  for t = 1:numel(Ns)
    N = Ns(t);
    fprintf('\n==== N=%d ====\n', N);

    % ---- Generate random SPD Q ----
    A = randn(N);
    Q = A'*A + 1e-3*eye(N);
    x_opt = ones(N,1);

    % ---- Params ----
    [~,~,~,~,L,m] = diagonalize_Q(Q);
    [alpha_used, rho_worst] = lessard_gd_params(m,L);

    % ---- Codegen ----
    if use_hidden_Q
      code = gen_framac_hid(Q, x_opt, alpha_used, rho_worst);
      filename = sprintf('%d_by_%d_free_Q.c', N, N);
    else
      code = gen_framac(Q, x_opt, alpha_used, rho_worst);
      filename = sprintf('%d_by_%d.c', N, N);
    end

    fid = fopen(filename,'w');
    assert(fid ~= -1, 'Could not open %s', filename);
    fprintf(fid,'%s',code);
    fclose(fid);

    files(t) = filename;
    fprintf('Generated %s\n', filename);

    % ---- Run Frama-C from a login shell (uses your Terminal PATH) ----
    % Capture both stdout+stderr.
    cmd = sprintf('%s -wp -wp-timeout %d -wp-model real "%s" 2>&1', FRAMAC, timeout_sec, filename);

    [st, out] = system(cmd);
    exitStatus(t) = st;


    % ---- Extract "Proved goals" line (optional) ----
    pl = regexp(out, 'Proved goals:[^\n]*', 'match', 'once');
    if ~isempty(pl)
      provedLine(t) = string(strtrim(pl));
      fprintf('%s\n', provedLine(t));
    end

    altMaxMs(t) = extract_alt_ergo_last_time_seconds(out);
    
    if isnan(altMaxMs(t))
        fprintf('Alt-Ergo timing not found.\n');
    else
        fprintf('Alt-Ergo max = %.4f seconds\n', altMaxMs(t));
    end


  end

  T = table(Ns, files, exitStatus, altMaxMs, provedLine, ...
            'VariableNames', {'N','File','ExitStatus','AltErgoMax_s','ProvedLine'});

  disp(T);
  writetable(T, 'framac_bench.csv');
  fprintf('\nSaved: framac_bench.csv\n');
end

function seconds = extract_alt_ergo_last_time_seconds(out)
% Extract the LAST time token from the Alt-Ergo summary line.
% Supports "...ms" and "...s" (including decimals).
% Returns time always in seconds.

seconds = NaN;

% Remove ANSI color codes and carriage returns
out = regexprep(out, '\x1B\[[0-9;]*[A-Za-z]', '');
out = strrep(out, char(13), '');

% Find Alt-Ergo line(s)
lines = splitlines(string(out));
ae = lines(contains(lines, "Alt-Ergo"));

if isempty(ae)
    return;
end

line = char(ae(end));  % take last Alt-Ergo line

% Extract all time tokens like "57ms", "1.2s", etc.
tok = regexp(line, '(\d+(?:\.\d+)?)(ms|s)', 'tokens');
if isempty(tok)
    return;
end

last = tok{end};
value = str2double(last{1});
unit = last{2};

if strcmp(unit, 'ms')
    seconds = value / 1000;
else
    seconds = value;
end
end
