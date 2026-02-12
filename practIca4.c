#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>


int suma(int inicio, int fin) {
    int total = 0;
    for (int i = inicio; i <= fin; i++) {
        total += i;
    }
    return total;
}

int main() {
    int N;
    int fd[3][2];      
    pid_t pid;

    printf("Ingrese el número N: ");
    scanf("%d", &N);

    int rango = N / 3;

    for (int i = 0; i < 3; i++) {
        pipe(fd[i]);
        pid = fork();

        if (pid == 0) {
           
            close(fd[i][0]);  

            int inicio = i * rango + 1;
            int fin = (i == 2) ? N : (i + 1) * rango;

            int parcial = suma(inicio, fin);

            write(fd[i][1], &parcial, sizeof(parcial));
            close(fd[i][1]);

            printf("Hijo %d (PID %d) suma de %d a %d = %d\n",
                   i + 1, getpid(), inicio, fin, parcial);

            exit(0);
        }
    }

    
    int total = 0;
    for (int i = 0; i < 3; i++) {
        close(fd[i][1]);  

        int parcial;
        read(fd[i][0], &parcial, sizeof(parcial));
        total += parcial;

        close(fd[i][0]);
        wait(NULL);
    }

    printf("\nProceso padre (PID %d)\n", getpid());
    printf("Acumulado total de 1 a %d = %d\n", N, total);

    return 0;
}
