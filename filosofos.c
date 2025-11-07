#include <stdio.h>      // printf
#include <stdlib.h>     // malloc, free, exit
#include <pthread.h>    // pthreads: threads, mutex, cond
#include <unistd.h>     // usleep

#define N 5
#define PENSANDO 0
#define HAMBRIENTO 1
#define COMIENDO 2

/* Estado compartido */
int estado[N];                  // estado de cada filósofo
pthread_mutex_t mutex;          // mutex (candado) para proteger estado[]
pthread_cond_t condicion[N];    // una variable de condición por filósofo

/* Funciones para vecinos (mesa circular) */
int izquierda(int i) { return (i + N - 1) % N; }
int derecha(int i)    { return (i + 1) % N; }

/* probar: si un filósofo está hambriento y ambos vecinos no comen,
   entonces puede pasar a COMIENDO y se le hace signal */
void probar(int i) {
    // IMPORTANTE: llamar a probar() solo dentro de una sección con mutex tomado
    if (estado[i] == HAMBRIENTO &&
        estado[izquierda(i)] != COMIENDO &&
        estado[derecha(i)] != COMIENDO) {

        estado[i] = COMIENDO;
        // despierta al filósofo i si estaba esperando en su condicion[i]
        pthread_cond_signal(&condicion[i]);
    }
}

/* intentar tomar tenedores */
void tomar_tenedores(int i) {
    pthread_mutex_lock(&mutex);   // entrar a la sección crítica

    estado[i] = HAMBRIENTO;
    printf("Filosofo %d tiene hambre.\n", i);

    probar(i); // ver si puede comer ahora

    // si no logró comer, se queda esperando en su condición
    // pthread_cond_wait libera el mutex mientras espera, y lo recupera al despertar
    while (estado[i] != COMIENDO) {
        pthread_cond_wait(&condicion[i], &mutex);
    }

    pthread_mutex_unlock(&mutex); // salir de la sección crítica
}

/* soltar tenedores (fin de comer) */
void soltar_tenedores(int i) {
    pthread_mutex_lock(&mutex);

    estado[i] = PENSANDO;
    printf("Filosofo %d terminó de comer.\n", i);

    // Al liberar los 'tenedores', quizá los vecinos hambrientos puedan comer
    probar(izquierda(i));
    probar(derecha(i));

    pthread_mutex_unlock(&mutex);
}

/* función que ejecuta cada hilo (filósofo) */
void *filosofo(void *num) {
    int i = *(int*)num; // convertir void* a int* y desreferenciar para obtener id
    free(num);          // liberar la memoria reservada al crear el hilo

    while (1) {
        printf("Filosofo %d está pensando.\n", i);
        usleep(300000); // duerme 300 ms (simula pensar)

        tomar_tenedores(i); // intenta comer

        printf("Filosofo %d está COMIENDO.\n", i);
        usleep(300000); // duerme 300 ms (simula comer)

        soltar_tenedores(i); // termina de comer
    }
    return NULL; // nunca llega aquí en el ejemplo actual
}

int main() {
    pthread_t hilos[N];
    int i;

    // inicializar mutex y condiciones
    pthread_mutex_init(&mutex, NULL);
    for (i = 0; i < N; i++) {
        pthread_cond_init(&condicion[i], NULL);
        estado[i] = PENSANDO;
    }

    // crear hilos
    for (i = 0; i < N; i++) {
        // usar malloc para pasar un id distinto y estable a cada hilo
        int *id = malloc(sizeof(int));
        if (id == NULL) { perror("malloc"); exit(1); }
        *id = i;

        if (pthread_create(&hilos[i], NULL, filosofo, id) != 0) {
            perror("pthread_create");
            exit(1);
        }
    }

    // esperar a los hilos (en este ejemplo los hilos nunca terminan)
    for (i = 0; i < N; i++) {
        pthread_join(hilos[i], NULL);
    }

    // buena práctica: destruir mutex y condiciones (aunque en este programa no se llega)
    pthread_mutex_destroy(&mutex);
    for (i = 0; i < N; i++) {
        pthread_cond_destroy(&condicion[i]);
    }

    return 0;
}
