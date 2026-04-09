data = readmatrix("RC_Sem_PID.csv");

t = data(:,2);
ref = data(:,3);
y = data(:,4);

plot(t,ref)
hold on
plot(t,y)
legend("ref","saida")
grid on