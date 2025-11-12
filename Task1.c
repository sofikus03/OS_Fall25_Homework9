#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

void* threadFunction(void* arg) {
    int threadNum = *((int*)arg);
    printf("Thread %d is running (Thread ID: %lu)\n", threadNum, pthread_self());
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[3];
    int threadArgs[3];
    int i;

    for (i = 0; i < 3; i++) {
        threadArgs[i] = i + 1;
        if (pthread_create(&threads[i], NULL, threadFunction, &threadArgs[i]) != 0) {
            perror("error creating thread");
            exit(1);
        }
    }

    for (i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("all threads have finished execution.\n");
    return 0;
}
