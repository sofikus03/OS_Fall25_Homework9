#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define SIZE 10

int numbers[SIZE] = {3, 7, 2, 9, 12, 5, 7, 4, 6, 10};
int sum1 = 0;
int sum2 = 0;

void* sum_first_half(void* arg) {
    for (int i = 0; i < SIZE / 2; i++) {
        sum1 += numbers[i];
    }
    printf("thread 1 sum of first half: %d\n", sum1);
    pthread_exit(NULL);
}

void* sum_second_half(void* arg) {
    for (int i = SIZE / 2; i < SIZE; i++) {
        sum2 += numbers[i];
    }
    printf("thread 2 sum of second half: %d\n", sum2);
    pthread_exit(NULL);
}

int main() {
    pthread_t t1, t2;

    if (pthread_create(&t1, NULL, sum_first_half, NULL) != 0) {
        perror("error creating first thread");
        exit(1);
    }

    if (pthread_create(&t2, NULL, sum_second_half, NULL) != 0) {
        perror("error creating second thread");
        exit(1);
    }

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("both threads have finished execution.\n");
    return 0;
}

