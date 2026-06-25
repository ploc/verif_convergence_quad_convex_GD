function gen_framac_dim(outfile, params)
% Generate a Frama-C verification file for arbitrary dimension N.
%
% Required parameters:
% N, L, m, ALPHA, TOL, EPS_FP, mu_max, N_IT,RHO_best, RHO

    N = params.N;
    Q = params.Q;

    sqrt_exact = sqrt(N);
    if floor(sqrt_exact) == sqrt_exact
        SQRT_N = sqrt_exact;
    else
        SQRT_N = sqrt_exact + eps(sqrt_exact);
    end

    csl = @(prefix) strjoin(arrayfun(@(k) sprintf('%s%d', prefix, k), ...
                                     1:N, 'UniformOutput', false), ', ');
    fid = fopen(outfile, 'w');

    % === Header ===
    fprintf(fid, '#include <math.h>\n');
    fprintf(fid, '#define SQRTN %.17g\n\n', SQRT_N);

    fprintf(fid, '#define mu_max %.17g\n', params.mu_max);
    fprintf(fid, '#define EPS_FP %.17g\n', params.EPS_FP);
    fprintf(fid, '#define TOL %.17g\n', params.TOL);

    fprintf(fid, '#define N_IT %d\n', params.N_IT);
    fprintf(fid, '\n');

    % Q entries
    for r = 1:N
        for c = r:N
            fprintf(fid, '#define Q_%d_%d %.17g\n', r, c, Q(r, c));
        end
    end
    fprintf(fid, '\n');

    % ALPHA, L, m
    fprintf(fid, '#define ALPHA %.17g\n', params.ALPHA);
    fprintf(fid, '#define L %.17g\n', params.L);
    fprintf(fid, '#define m %.17g\n', params.m);

    fprintf(fid, '#define RHO_best %.17g\n', params.RHO_best);
    fprintf(fid, '#define RHO    %.17g\n\n', params.RHO);

    % Soundness lemma
    fprintf(fid, '/*@ lemma convergence_sound:\n');
    fprintf(fid, '    0.0 <= RHO_best <= RHO < 1.0;\n*/\n\n');

    % === SqrtScale axiomatic ===
    fprintf(fid, '/*@ axiomatic SqrtScale {\n');
    fprintf(fid, '    // If norm2(step) <= c^2 * norm2(e), then norm(step) <= c * norm(e).\n');
    fprintf(fid, '    lemma sqrt_norm_bound:\n');
    fprintf(fid, '      \\forall real c, real ns2, real ne2;\n');
    fprintf(fid, '        c >= 0 && ne2 >= 0 && ns2 >= 0 &&\n');
    fprintf(fid, '          ns2 <= c*c*ne2 ==>\n');
    fprintf(fid, '          \\sqrt(ns2) <= c * \\sqrt(ne2);\n');
    fprintf(fid, '}\n*/\n\n');

    % === optimal_point axiomatic ===
    fprintf(fid, '/*@ axiomatic optimal_point {\n');
    for k = 1:N
        fprintf(fid, '    logic real x%d_opt;\n', k);
    end
    for k = 1:N
        fprintf(fid, '    logic real P%d;\n', k);
    end
    fprintf(fid, '}\n*/\n\n');

    % === norm and norm2 ===
    a_args = csl('real a');
    a_sqrs = strjoin(arrayfun(@(k) sprintf('sqr(a%d)', k), 1:N, 'UniformOutput', false), ' + ');
    a_list = csl('a');

    fprintf(fid, '/*@\n');
    fprintf(fid, '    logic real sqr(real a) = a*a;\n');
    fprintf(fid, '    logic real norm2(%s) = %s;\n', a_args, a_sqrs);
    fprintf(fid, '    logic real norm (%s) = \\sqrt(norm2(%s));\n', a_args, a_list);
    fprintf(fid, '*/\n\n');

    % === PowProps ===
    fprintf(fid, '/*@ axiomatic PowProps {\n');
    fprintf(fid, '    axiom pow_zero:\n');
    fprintf(fid, '      \\forall real r; \\pow(r,0) == 1.0;\n');
    fprintf(fid, '    axiom pow_step:\n');
    fprintf(fid, '      \\forall real r; \\forall integer k;\n');
    fprintf(fid, '        k >= 0 ==> \\pow(r, k+1) == r * \\pow(r, k);\n');
    fprintf(fid, '    axiom pow_nonneg:\n');
    fprintf(fid, '      \\forall real r; \\forall integer k;\n');
    fprintf(fid, '        k >= 0 && r >= 0 ==> \\pow(r, k) >= 0;\n');
    fprintf(fid, '}\n*/\n\n');

    % === PowHelpers + N_IT_sufficient (only in with_nit mode) ===
    fprintf(fid, '%s\n', gen_pow_helpers(params.N_IT));
    fprintf(fid, '\n');
    fprintf(fid, '/*@ lemma N_IT_sufficient:\n');
    fprintf(fid, '    \\pow(RHO, N_IT) * mu_max\n');
    fprintf(fid, '    + SQRTN * EPS_FP * (1 - \\pow(RHO, N_IT)) / (1 - RHO)\n');
    fprintf(fid, '    <= TOL;\n');
    fprintf(fid, '*/\n\n');

    % === vec struct ===
    fields = strjoin(arrayfun(@(k) sprintf('double x%d;', k), 1:N, 'UniformOutput', false), ' ');
    fprintf(fid, 'typedef struct { %s } vec%d;\n\n', fields, N);

    % === step1...stepN ===
    e_args = csl('real e');
    fprintf(fid, '/*@\n');
    for k = 1:N
        Qrow_terms = {};
        for c = 1:N
            r = min(k, c); cc = max(k, c);
            Qrow_terms{end+1} = sprintf('Q_%d_%d*e%d', r, cc, c);
        end
        Qrow = strjoin(Qrow_terms, ' + ');
        fprintf(fid, '    logic real step%d(%s)\n', k, e_args);
        fprintf(fid, '        = e%d - ALPHA*(%s);\n', k, Qrow);
    end
    fprintf(fid, '*/\n\n');

    % === CoupledGDContraction ===
    e_list = csl('e');
    step_calls = strjoin(arrayfun(@(k) sprintf('step%d(%s)', k, e_list), ...
                                  1:N, 'UniformOutput', false), ', ');
    fprintf(fid, '/*@ axiomatic CoupledGDContraction {\n');
    fprintf(fid, '  lemma one_step_contraction_norm:\n');
    fprintf(fid, '    \\forall %s;\n', e_args);
    fprintf(fid, '      norm(%s)\n', step_calls);
    fprintf(fid, '        <= RHO_best * norm(%s);\n', e_list);
    fprintf(fid, '}\n*/\n\n');

    % === Function contract ===
    % Pick iteration variable: N_IT (macro) or i (runtime arg)
    iter_var = 'N_IT';

    init_args = strjoin(arrayfun(@(k) sprintf('double x%d_init', k), 1:N, ...
                                  'UniformOutput', false), ', ');
    P_args = strjoin(arrayfun(@(k) sprintf('double P%d', k), 1:N, ...
                              'UniformOutput', false), ', ');
    init_minus_opt = strjoin(arrayfun(@(k) sprintf('x%d_init - x%d_opt', k, k), ...
                                       1:N, 'UniformOutput', false), ', ');
    result_minus_opt = strjoin(arrayfun(@(k) sprintf('\\result.x%d - x%d_opt', k, k), ...
                                         1:N, 'UniformOutput', false), ', ');

    fprintf(fid, '/*@\n');
    fprintf(fid, '  requires mu >= 0.0;\n');
    fprintf(fid, '  requires 0 <= N_IT;\n');
    fprintf(fid, '  requires mu <= mu_max;\n');

    % Optimality conditions
    for r = 1:N
        terms = {};
        for c = 1:N
            rr = min(r, c); cc = max(r, c);
            terms{end+1} = sprintf('Q_%d_%d*x%d_opt', rr, cc, c);
        end
        terms{end+1} = sprintf('P%d', r);
        fprintf(fid, '  requires %s == 0.0;\n', strjoin(terms, ' + '));
    end

    fprintf(fid, '  requires norm(%s) <= mu;\n', init_minus_opt);
    fprintf(fid, '  requires \\pow(RHO, %s) * mu + SQRTN * EPS_FP * (1 - \\pow(RHO, %s)) / (1 - RHO) <= TOL;\n', iter_var, iter_var);
    fprintf(fid, '  assigns  \\nothing;\n');
    fprintf(fid, '  ensures norm(%s)\n', result_minus_opt);
    fprintf(fid, '          <= \\pow(RHO, %s) * mu + SQRTN * EPS_FP * (1 - \\pow(RHO, %s)) / (1 - RHO);\n', iter_var, iter_var);

    % Extra ensures only in with_nit: the <= TOL claim
    fprintf(fid, '  ensures norm(%s) <= TOL;\n', result_minus_opt);
    fprintf(fid, '*/\n');

    % === Function signature ===
    fprintf(fid, 'vec%d gradient_descent_%dx%d(%s,\n', N, N, N, init_args);
    fprintf(fid, '                          %s,\n', P_args);
    fprintf(fid, '                          double mu) {\n');


    fprintf(fid, '  vec%d out;\n', N);
    for k = 1:N
        fprintf(fid, '  double x%d = x%d_init, x%d_prev = x%d_init;\n', k, k, k, k);
    end
    fprintf(fid, '  //@ ghost double B = mu;\n\n');

    % Loop invariant
    x_minus_opt = strjoin(arrayfun(@(k) sprintf('x%d - x%d_opt', k, k), ...
                                    1:N, 'UniformOutput', false), ', ');
    loop_assigns_vars = strjoin([{'j'}, ...
        arrayfun(@(k) sprintf('x%d', k), 1:N, 'UniformOutput', false), ...
        arrayfun(@(k) sprintf('x%d_prev', k), 1:N, 'UniformOutput', false), ...
        {'B'}], ', ');

    fprintf(fid, '  /*@\n');
    fprintf(fid, '    loop invariant 0 <= j <= %s;\n', iter_var);
    fprintf(fid, '    loop invariant B >= 0;\n');
    fprintf(fid, '    loop invariant B == \\pow(RHO, j) * mu + SQRTN * EPS_FP * (1 - \\pow(RHO, j)) / (1 - RHO);\n');
    fprintf(fid, '    loop invariant norm(%s) <= B;\n', x_minus_opt);
    fprintf(fid, '    loop assigns %s;\n', loop_assigns_vars);
    fprintf(fid, '    loop variant %s - j;\n', iter_var);
    fprintf(fid, '  */\n');
    fprintf(fid, '  for (int j = 0; j < %s; j++) {\n', iter_var);

    save_prev = strjoin(arrayfun(@(k) sprintf('x%d_prev = x%d;', k, k), ...
                                  1:N, 'UniformOutput', false), ' ');
    fprintf(fid, '    %s\n', save_prev);

    for k = 1:N
        Qrow_terms = {};
        for c = 1:N
            r = min(k, c); cc = max(k, c);
            Qrow_terms{end+1} = sprintf('Q_%d_%d*x%d_prev', r, cc, c);
        end
        fprintf(fid, '    x%d = x%d_prev - ALPHA*(%s + P%d);\n', k, k, ...
            strjoin(Qrow_terms, ' + '), k);
    end
    fprintf(fid, '\n');

    prev_minus_opt = strjoin(arrayfun(@(c) sprintf('x%d_prev - x%d_opt', c, c), ...
                                       1:N, 'UniformOutput', false), ', ');

    fprintf(fid, '\n    //@ ghost B = RHO * B + SQRTN * EPS_FP;\n');
    fprintf(fid, '  }\n\n');

    for k = 1:N
        fprintf(fid, '  out.x%d = x%d;\n', k, k);
    end
    fprintf(fid, '  return out;\n');
    fprintf(fid, '}\n');

    fclose(fid);
end