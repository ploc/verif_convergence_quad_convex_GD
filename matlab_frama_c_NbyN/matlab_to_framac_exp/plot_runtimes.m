clc; clear;

%% Data
N_IT_values = [74,169,1166];   % replace with your actual N_IT
eta = [0.05,0.005,0.05];
delta = [0.3,0,0];
display_names = {'One-step contraction', ...
                 'N\_IT sufficient', ...
                 'Loop invariants', ...
                 'Function contract'};

data_matrix = [
  % total one_step  ensures      L4 
  38.27  9.57      0.40         2.19;     % N_IT = 74
  86.29  11.11     1.25         4.9;     % N_IT = 169
  145.34 21.37     3.59        11.19;     % N_IT = 1166
];

%% Plot
figure();
hold on;

colors = [0.2 0.6 0.9;
          0.9 0.5 0.2;
          0.7 0.3 0.7];

n_configs = size(data_matrix, 1);
n_obj = size(data_matrix, 2);

for j = 1:n_obj
    scatter(N_IT_values, data_matrix(:, j), 150, '*', ...
            'MarkerEdgeColor', colors(j, :), ...
            'LineWidth', 2, ...
            'DisplayName', display_names{j});
end

xlabel('Number of iterations $N_{IT}$', 'Interpreter', 'latex', 'FontSize', 12);

xlabel('Number of iterations $N_{IT}$', 'Interpreter', 'latex', 'FontSize', 12);

% xtick_labels = {sprintf('N_{IT} = 127\n(\\delta=0, \\eta=0.005)'), ...
%                 sprintf('N_{IT} = 532\n(\\delta=0, \\eta=0.05)'), ...
%                 sprintf('N_{IT} = 1023\n(\\delta=0.3, \\eta=0.05)')};
% Build x-tick labels: N_IT values
xtick_labels = cell(n_configs, 1);
for k = 1:n_configs
    xtick_labels{k} = sprintf('N_{IT} = %d (\\delta= %d, \\eta=%d)', N_IT_values(k),delta(k),eta(k));
end

set(gca, 'XTick', 1:n_configs, ...
         'XTickLabel', xtick_labels, ...
         'TickLabelInterpreter', 'tex', ...
         'FontSize', 11);
xlim([0.5, n_configs + 0.5]);
ylim([0, max(data_matrix(:)) * 1.15]);
xlabel('Number of iterations', 'Interpreter', 'latex', 'FontSize', 12);
ylabel('Runtime (min)', 'Interpreter', 'latex', 'FontSize', 12);
legend('Location', 'best', 'FontSize', 10);
title('Verification runtime by proof objective', 'Interpreter', 'latex');
grid on;

saveas(gcf, 'oid_runtime_NIT_grouped.png');