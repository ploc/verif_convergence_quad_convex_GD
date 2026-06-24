clc; clear;

%% Data
N_IT_values = [74,169,1166];   % replace with your actual N_IT
eta = [0.05,0.05,0.005];
delta = [0.3,0.0,0.0];

display_names = {'Total execution time', ...
                 'One-step contraction', ...
                 'Loop invariants',...
                 'Hoare Triple'};

% 2272.2s scheduling the obj.

data_matrix = [
  % total one_step  ensures      L4 
  38.27  9.57   2.19   0.40         ;     % N_IT = 74
  86.29  11.11  4.9    1.25         ;     % N_IT = 169
  98.83 21.37  11.19  3.59        ;     % N_IT = 1166 %run 145 again
];


n_configs = size(data_matrix, 1);
n_obj = size(data_matrix, 2);

%% Plot
figure('Position', [100, 100, 900, 500]);
hold on;

colors = [0.2 0.6 0.9;
          0.9 0.5 0.2;
          0.4 0.7 0.4;
          0.7 0.3 0.7];

for j = 1:n_obj
    scatter(1:n_configs, data_matrix(:, j), 150, '*', ...
            'MarkerEdgeColor', colors(j, :), ...
            'LineWidth', 2, ...
            'DisplayName', display_names{j});
end

% Build x-tick labels
xtick_labels = cell(n_configs, 1);
for k = 1:n_configs
    xtick_labels{k} = sprintf('N_{IT} = %d (\\delta= %.3f, \\eta=%.3f)', N_IT_values(k),delta(k),eta(k));
end

set(gca, 'XTick', 1:n_configs, ...
         'XTickLabel', xtick_labels, ...
         'TickLabelInterpreter', 'tex', ...
         'FontSize', 11);
xlim([0.5, n_configs + 0.5]);
ylim([0, max(data_matrix(:)) * 1.15]);

xlabel('Number of iterations', 'Interpreter', 'latex', 'FontSize', 12);
ylabel('Runtime (s)', 'Interpreter', 'latex', 'FontSize', 12);
legend('Location', 'best', 'FontSize', 10);
title('Verification runtime by proof objective', 'Interpreter', 'latex');
grid on;

saveas(gcf, 'oid_runtime_NIT_grouped.png');