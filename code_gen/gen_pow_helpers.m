function block = gen_pow_helpers(N_IT)
% Generate PowHelpers axiomatic block with doubling chain up to N_IT.
% Builds powers 2, 4, 8, 16, ... up to the largest power-of-2 below N_IT,
% then chains intermediate sums (e.g., 18 = 16+2, 20 = 18+2, etc.) until
% reaching N_IT.

    lines = {'/*@ axiomatic PowHelpers {'};

    % Doubling chain
    powers = [];
    p = 2;
    while p <= N_IT
        powers(end+1) = p;
        p = p * 2;
    end

    % Emit doubling lemmas
    for k = 1:length(powers)
        p = powers(k);
        if p == 2
            lines{end+1} = sprintf('    axiom pow_RHO_2:  \\pow(RHO, 2)  == RHO * RHO;');
        else
            half = p / 2;
            lines{end+1} = sprintf('    axiom pow_RHO_%d: \\pow(RHO, %d) == \\pow(RHO, %d) * \\pow(RHO, %d);', ...
                p, p, half, half);
        end
    end

    % Chain to N_IT: build the remainder by adding 2's at a time
    current = powers(end);
    while current < N_IT
        if current + 2 <= N_IT
            next_val = current + 2;
            lines{end+1} = sprintf('    axiom pow_RHO_%d: \\pow(RHO, %d) == \\pow(RHO, %d) * \\pow(RHO, 2);', ...
                next_val, next_val, current);
            current = next_val;
        else
            % Only +1 left
            next_val = current + 1;
            lines{end+1} = sprintf('    axiom pow_RHO_%d: \\pow(RHO, %d) == \\pow(RHO, %d) * RHO;', ...
                next_val, next_val, current);
            current = next_val;
        end
    end

    lines{end+1} = '}';
    lines{end+1} = '*/';
    block = strjoin(lines, '\n');
end