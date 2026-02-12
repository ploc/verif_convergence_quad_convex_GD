function code = gen_framac(Q, x_opt,alpha,rho)
%GEN_FRAMAC_GD  Generate Frama-C/ACSL gradient-descent code for arbitrary dimension n.
%
% Usage:
%   Q = [2 1; 1 2];
%   x_opt = ones(size(Q,1),1);
%   code = gen_framac_gd(Q, x_opt);
%   fprintf('%s\n', code);               % print to console
%   fid=fopen('gd_generated.c','w'); fprintf(fid,'%s',code); fclose(fid);
%
% Requirements:
%   [D, V, eigvals, err, L, m] = diagonalize_Q(Q);
%   [alpha_used, rho_worst]    = lessard_gd_params(m, L);
%
% Notes:
%   - This generator assumes Q is symmetric (as in your GD setting). If not,
%     it symmetrizes it (Q=(Q+Q')/2) to keep the Frama-C code consistent with Q12=Q21 etc.
%   - It prints an unrolled update (explicit x1..xn), which is usually easier for WP.
%   - It prints "requires Q*x_opt + P == 0" as n scalar equalities, matching your pattern.
%
% Output:
%   - code: a single string containing the full C file.

  if nargin < 2 || isempty(x_opt)
    x_opt = ones(size(Q,1),1);
  end

  n = size(Q,1);
  assert(size(Q,2)==n, 'Q must be square');
  assert(numel(x_opt)==n, 'x_opt must have length n');

  % Enforce symmetry for the emitted code (matches your C update structure).
  Q = 0.5*(Q + Q.');

  % Helpers
  fmt = @(x) sprintf('%.15f', x);
  idx = @(i) sprintf('%d', i);

  % ---------- Build code lines ----------
  lines = {};
  add = @(s) assignin('caller','lines',[lines; {s}]); %#ok<NASGU>
  % (We can't directly mutate 'lines' inside nested function without this trick in older MATLAB;
  %  use a simple local function via eval-safe pattern.)
  function push(s); lines{end+1,1} = s; end %#ok<DEFNU>

  push('#include <math.h>');
  push('');
  push(sprintf('#define ALPHA %s  // from lessard_gd_params(m,L)', fmt(alpha)));
  push(sprintf('#define RHO   %s', fmt(rho)));
  push('');

  % x_opt defines
  for i = 1:n
    push(sprintf('#define x%d_opt %s', i, fmt(x_opt(i))));
  end
  push('');

  % Q constants (print upper triangle + diagonal; also print all Qij used in update as Qij)
  for i = 1:n
    for j = i:n
      push(sprintf('//static const double Q%d%d = %s;', i, j, fmt(Q(i,j))));
    end
  end
  push('');

  % pow axiomatic
  push('/*@ axiomatic PowProps {');
  push('    axiom pow_zero:');
  push('      \forall real r; \pow(r,0) == 1.0;');
  push('');
  push('    axiom pow_step:');
  push('      \forall real r; \forall integer k;');
  push('        k >= 0 ==> \pow(r, k+1) == r * \pow(r, k);');
  push('}');
  push('*/');
  push('');

  push('/*@');
  % sqr + normN
  push('    logic real sqr(real a) = a*a;');
  arglist = strjoin(arrayfun(@(k) sprintf('real a%d',k), 1:n, 'UniformOutput', false), ', ');
  push(sprintf('    logic real normN(%s) =', arglist));  % norm expression
  norm_terms = strjoin(arrayfun(@(k) sprintf('sqr(a%d)',k),1:n,'UniformOutput',false), ' + ');
  push(['      ' char(norm_terms) ';']);
  push('*/');
  push('');

  % vecN typedef
  fields = join(arrayfun(@(k) sprintf('double x%d;',k),1:n,'UniformOutput',false), ' ');
  push(sprintf('typedef struct { %s } vec%d;', char(fields), n));
  push('');

  

  % --------------------------------------------------
  % Generate stepk logic functions
  % --------------------------------------------------
    
  % --- Emit stepk logic functions (row-wise Q arguments + full e vector) ---
  push('/*@');
    
  e_args = strjoin(arrayfun(@(j) sprintf('real e%d', j), 1:n, 'UniformOutput', false), ', ');
    
  for k = 1:n
        % q-arguments for row k: qk1..qkn, but keep symmetry naming in calls later
        q_args = strjoin(arrayfun(@(j) sprintf('real q%d%d', k, j), 1:n, 'UniformOutput', false), ', ');
    
        % gradient expression: qk1*e1 + ... + qkn*en
        grad_terms = arrayfun(@(j) sprintf('q%d%d*e%d', k, j, j), 1:n, 'UniformOutput', false);
        grad_expr  = strjoin(grad_terms, ' + ');
    
        push(sprintf('  logic real step%d(%s, %s) =', k, q_args, e_args));
        push(sprintf('    e%d - ALPHA*(%s);', k, grad_expr));
        push('');
  end
    
  push('*/');
  push('');


  % --------------------------------------------------
% Contraction axiom (quantify e1..en and all upper-triangle qij)
% --------------------------------------------------

  push('/*@ axiomatic CoupledGDContraction {');
  push('  axiom one_step_contraction:');

% e-part for forall: "real e1, ..., real en"
  e_vars_forall = arrayfun(@(j) sprintf('real e%d', j), 1:n, 'UniformOutput', false);
  e_list        = arrayfun(@(j) sprintf('e%d', j),      1:n, 'UniformOutput', false);

% q-part for forall: only unique symmetric entries "real q11, real q12, ..., real qnn"
  q_vars_forall = {};
  for i = 1:n
    for j = i:n
      q_vars_forall{end+1} = sprintf('real q%d%d', i, j); %#ok<AGROW>
    end
  end

  forall_list = strjoin([e_vars_forall, q_vars_forall], ', ');
  push(sprintf('    \\forall %s;', forall_list));

% Build normN(step1(...), ..., stepN(...))
  step_calls = cell(1,n);
  for k = 1:n
    % stepk takes q(k,1..n) as arguments, but we only quantified upper triangle.
    % Map (k,j) -> q(min(k,j), max(k,j)).
    q_row_args = cell(1,n);
    for j = 1:n
      ii = min(k,j); jj = max(k,j);
      q_row_args{j} = sprintf('q%d%d', ii, jj);
    end

    step_calls{k} = sprintf('step%d(%s, %s)', ...
      k, strjoin(q_row_args, ', '), strjoin(e_list, ', '));
  end

  push(sprintf('      normN(%s)', strjoin(step_calls, ', ')));
  push(sprintf('      <= (RHO*RHO) * normN(%s);', strjoin(e_list, ', ')));

  push('}');
  push('*/');
  push('');



% Function contract header
  push('/*@');
  push('  requires 0 <= i;');
  push('  requires lambda >= 0.0;');
  push('');

  % Optimality conditions: Q*x_opt + P == 0 (n scalar eqs)
  push('  // Optimality conditions: Q*x_opt + P == 0');
  for row = 1:n
    terms = strings(0);
    for col = 1:n
      % Use symmetric naming: Qij with i<=j stored; refer accordingly
      ii = min(row,col); jj = max(row,col);
      terms(end+1) = sprintf('Q%d%d*x%d_opt', ii, jj, col); %#ok<AGROW>
    end
    lhs = strjoin(cellstr(terms), ' + ');
    push(sprintf('  requires %s + P%d == 0.0;', lhs, row));
  end
  push('');

  % Initial norm bound
  init_args = join(arrayfun(@(k) sprintf('x%d_init - x%d_opt',k,k),1:n,'UniformOutput',false), ', ');
  push(sprintf('  requires normN(%s) <= lambda;', char(init_args)));
  push('');
  push('  assigns \nothing;');
  push('');
  res_args = join(arrayfun(@(k) sprintf('\\result.x%d - x%d_opt',k,k),1:n,'UniformOutput',false), ', ');
  push(sprintf('  ensures normN(%s) <= \\pow(RHO*RHO, i) * lambda;', char(res_args)));
  push('*/');
  push('');
  
  % --- Q arguments for hidden Q: upper triangle Q11, Q12, ..., Qnn ---
  Q_args = {};
  for ii = 1:n
    for jj = ii:n
      Q_args{end+1} = sprintf('double Q%d%d', ii, jj); %#ok<AGROW>
    end
  end


  % Function signature
  args = strings(0);
  args = [args; string(Q_args(:))];
  for k = 1:n
    args(end+1) = sprintf('double x%d_init',k); %#ok<AGROW>
  end
  for k = 1:n
    args(end+1) = sprintf('double P%d',k); %#ok<AGROW>
  end
  args(end+1) = 'double lambda'; %#ok<AGROW>
  args(end+1) = 'int i'; %#ok<AGROW>
  push(sprintf('vec%d gradient_descent_%dx%d(%s) {', n, n, n, strjoin(cellstr(args), ', ')));

  push(sprintf('  vec%d out;', n));
  push('');

  % Locals xk and xk_prev
  for k = 1:n
    push(sprintf('  double x%d = x%d_init;', k, k));
  end
  push('');
  for k = 1:n
    push(sprintf('  double x%d_prev = x%d_init;', k, k));
  end
  push('');

  % Loop invariant
  push('  /*@');
  push('    loop invariant 0 <= j <= i;');
  push('');
  inv_args = join(arrayfun(@(k) sprintf('x%d - x%d_opt',k,k),1:n,'UniformOutput',false), ', ');
  push('    // Main invariant in x-space:');
  push(sprintf('    loop invariant normN(%s) <= \\pow(RHO*RHO, j) * lambda;', char(inv_args)));
  push('');
  assigns_list = ['j, ' char(join(arrayfun(@(k) sprintf('x%d',k),1:n,'UniformOutput',false), ', ')) ...
                 ', ' char(join(arrayfun(@(k) sprintf('x%d_prev',k),1:n,'UniformOutput',false), ', '))];
  push(sprintf('    loop assigns %s;', assigns_list));
  push('    loop variant i - j;');
  push('  */');

  push('  for (int j = 0; j < i; j++) {');
  push('');
  for k = 1:n
    push(sprintf('    x%d_prev = x%d;', k, k));
  end
  push('');

  % Unrolled GD update: x = x_prev - alpha*(Q*x_prev + P)
  % Use symmetric Qij constants: Qminmax
  for row = 1:n
    grad_terms = strings(0);
    for col = 1:n
      ii = min(row,col); jj = max(row,col);
      grad_terms(end+1) = sprintf('Q%d%d*x%d_prev', ii, jj, col); %#ok<AGROW>
    end
    grad = strjoin(cellstr(grad_terms), ' + ');
    push(sprintf('    x%d = x%d_prev - ALPHA * (%s + P%d);', row, row, grad, row));
  end
  % --------------------------------------------------
  % Ghost error variables inside loop
  % --------------------------------------------------
  push('');
  % e_k
  for k = 1:n
      push(sprintf('    //@ ghost double e%d  = x%d_prev - x%d_opt;', k, k, k));
  end
  push('');

  % en_k
  for k = 1:n
      push(sprintf('    //@ ghost double en%d = x%d - x%d_opt;', k, k, k));
  end
  push('');

  % --- step equalities: enk == stepk(q-row, e-vector) ---
  e_list  = strjoin(arrayfun(@(j) sprintf('e%d',  j), 1:n, 'UniformOutput', false), ', ');
    
  for k = 1:n
        % Q argument list for stepk: pass Q entries in row k order, using symmetric stored names
      q_list = cell(1,n);
      for j = 1:n
          ii = min(k,j); jj = max(k,j);
          q_list{j} = sprintf('Q%d%d', ii, jj);
      end
      q_list = strjoin(q_list, ', ');
    
      push(sprintf('    //@ assert en%d == step%d(%s, %s);', k, k, q_list, e_list));
  end
  push('');


  % contraction assertion
  push(sprintf('    //@ assert normN(%s) <= (RHO*RHO) * normN(%s);', ...
      strjoin(arrayfun(@(k) sprintf('en%d',k),1:n,'UniformOutput',false), ', '), ...
      strjoin(arrayfun(@(k) sprintf('e%d',k),1:n,'UniformOutput',false), ', ')));
  push('');

  push('  }');
  push('');

  % out assignment
  for k = 1:n
    push(sprintf('  out.x%d = x%d;', k, k));
  end
  push('  return out;');
  push('}');
  push('');

  % Join into one string
  code = strjoin(lines, newline);
end
