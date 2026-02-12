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
      push(sprintf('static const double Q%d%d = %s;', i, j, fmt(Q(i,j))));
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
    
  push('/*@');
    
  % logic real stepk(real e1,...,en)
  e_args = strjoin(arrayfun(@(k) sprintf('real e%d',k), 1:n, 'UniformOutput', false), ', ');
    
  for row = 1:n
    
  % Build gradient term: Qrow1*e1 + ... + Qrown*en
  grad_terms = cell(1,n);
  for col = 1:n
      ii = min(row,col);
      jj = max(row,col);
      grad_terms{col} = sprintf('Q%d%d*e%d', ii, jj, col);
  end
    
  grad_expr = strjoin(grad_terms, ' + ');
    
  push(sprintf('    logic real step%d(%s) =', row, e_args));
  push(sprintf('    e%d - ALPHA*(%s);', row, grad_expr));
  end

  push('*/');
  push('');

  % --------------------------------------------------
  % Contraction axiom
  % --------------------------------------------------

  push('/*@ axiomatic CoupledGDContraction {');

  % Build norm arguments for step
  step_args = strjoin(arrayfun(@(k) sprintf('step%d(%s)', ...
                       k, strjoin(arrayfun(@(j) sprintf('e%d',j),1:n,'UniformOutput',false), ', ')), ...
                       1:n, 'UniformOutput', false), ', ');

  e_vars = strjoin(arrayfun(@(k) sprintf('real e%d',k),1:n,'UniformOutput',false), ', ');
  e_norm = strjoin(arrayfun(@(k) sprintf('e%d',k),1:n,'UniformOutput',false), ', ');

  push(sprintf('  axiom one_step_contraction:'));
  push(sprintf('    \\forall %s;', e_vars));
  push(sprintf('      normN(%s)', step_args));
  push(sprintf('      <= (RHO*RHO) * normN(%s);', e_norm));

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

  % Function signature
  args = strings(0);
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

  % step equalities
  for k = 1:n
      push(sprintf('    //@ assert en%d == step%d(%s);', ...
          k, k, strjoin(arrayfun(@(j) sprintf('e%d',j),1:n,'UniformOutput',false), ', ')));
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
