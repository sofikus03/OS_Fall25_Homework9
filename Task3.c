#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

void* print_numbers(void* arg) {
    int thread_num = *((int*)arg);

    for (int i = 1; i <= 5; i++) {
        printf("thread %d (ID: %lu) prints number %d\n", thread_num, pthread_self(), i);
    }

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[3];
    int thread_nums[3] = {1, 2, 3};

    for (int i = 0; i < 3; i++) {
        if (pthread_create(&threads[i], NULL, print_numbers, &thread_nums[i]) != 0) {
            perror("error creating thread!");
            exit(1);
        }
    }

    for (int i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("all threads have finished printing!\n");
    return 0;
}

