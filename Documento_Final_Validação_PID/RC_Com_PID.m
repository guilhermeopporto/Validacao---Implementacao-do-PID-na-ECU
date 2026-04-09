data = readmatrix("RC_Sem_PID.csv");

t = data(:,2);
ref = data(:,3);
y = data(:,4);

plot(t, ref, 'y', 'LineWidth', 2) % amarelo, espessura 2
hold on
plot(t, y, 'b', 'LineWidth', 2)   % azul, espessura 2

legend("Step","Transfer Fcn RC")
grid on