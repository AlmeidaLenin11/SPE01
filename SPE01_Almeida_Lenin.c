#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

// Variable global segura para comunicación con manejadores de señales
volatile sig_atomic_t tiempo_restante = 0;

// Manejador de la señal SIGALRM
void manejador_alarma(int signum) {
    (void)signum; // Evita advertencia de variable sin usar al compilar con -Wall

    if (tiempo_restante > 0) {
        printf("Faltan %d segundos...\n", tiempo_restante);
        tiempo_restante--;
        alarm(1); // Reprograma la alarma para dentro de 1 segundo
    } else {
        printf("BOOM\n");
        exit(0); // Finaliza el proceso correctamente
    }
}

int main(int argc, char *argv[]) {
    // Validación de argumentos por línea de comandos
    if (argc != 2) {
        fprintf(stderr, "Uso: %s <segundos>\n", argv[0]);
        return 1;
    }

    int segundos_iniciales = atoi(argv[1]);
    if (segundos_iniciales <= 0) {
        fprintf(stderr, "Error: Ingrese un número entero mayor a 0.\n");
        return 1;
    }

    tiempo_restante = segundos_iniciales;

    // Registro del manejador para SIGALRM
    if (signal(SIGALRM, manejador_alarma) == SIG_ERR) {
        perror("Error al registrar el manejador de señal");
        return 1;
    }

    // Inicia el primer temporizador de 1 segundo
    alarm(1);

    // Bucle principal: mantiene el proceso en estado Asleep esperando señales
    while (1) {
        pause();
    }

    return 0;
}
