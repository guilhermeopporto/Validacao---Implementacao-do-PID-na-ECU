#include <stdio.h>
#include "pid.h"

int main() {

    PID_t pid;

    // parâmetros do PID
    double Kp = 1.04052105251523;
    double Ki = 2818.34533973027;
    double Ti = Kp/Ki;
    double Td = 0.0;
    double Ts = 0.0001; //alta amostragem

    // parâmetros do circuito RC
    double R = 1000.0;       // 1k ohm
    double C = 0.000001;     // 1uF

    printf("modo,t,ref,y,u\n");

    // SIMULAÇÃO SEM CONTROLADOR
    double y = 0.0;
    double u;

    for(int i = 0; i < 100; i++) {

        double t = i * Ts;

        // entrada degrau
        u = 1.0;

        // dinâmica do RC
        y = y + Ts * (1.0/(R*C)) * (u - y);

       // printf("sem_pid,%f,%f,%f,%f\n", t, 1.0, y, u);
    }


    // SIMULAÇÃO COMM CONTROLADOR
    printf("=================================\n");
    printf("modo,t,ref,y,u\n");
    y = 0;
    PID_init(&pid, 1, Kp, Ti, 0, 100, -100, Ts);
    double setpoint = 1;
    PID_set_setpoint(&pid, setpoint);
    double pid_result;

    for(int a = 0; a < 9000; a++) {

        double tempo = a * (Ts/100);

        // entrada
        pid_result = PID_compute(&pid, y);

        // dinâmica do RC
        y = y + Ts * (1.0/(R*C)) * (pid_result - y);

        printf("com_pid,%f,%f,%f,%f\n", tempo, 1.0, y, u);
    }

}
