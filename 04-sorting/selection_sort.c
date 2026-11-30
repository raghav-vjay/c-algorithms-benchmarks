#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/time.h>
#include <time.h>
#include <limits.h>
#include <stdbool.h>

long nano_seconds(struct timespec *t_start, struct timespec *t_stop) {
    return (t_stop->tv_nsec - t_start->tv_nsec) +
        (t_stop->tv_sec - t_start->tv_sec)*1000000000;
}

int *generate_array(int n) {
    // generate an array of n random integers between 1 and 10*n
    int *array = (int*)malloc(n*sizeof(int));
    for (int i = 0; i < n; i++) {
        array[i] = rand()%(10*n) + 1; 
    }
    return array;
}

void selection_sort(int *array, int length) {
    for (int i = 0; i < length - 1; i++) {
        int candidate = i;
        for (int j = i + 1; j < length; j++) {
            if (array[j] < array[candidate]) {
                candidate = j; // update candidate index
            }
        }
        // swap 
        int temp = array[i];
        array[i] = array[candidate];
        array[candidate] = temp;
    }
}

long benchmark(int n) {

    struct timespec t_start, t_stop;

    int *array = generate_array(n);

    // warm up cache
    for (int i = 0; i < 5; i++) {
        int *trial = generate_array(n);
        selection_sort(trial, n);
        free(trial);
    }

    clock_gettime(CLOCK_MONOTONIC, &t_start);
    selection_sort(array, n);
    clock_gettime(CLOCK_MONOTONIC, &t_stop);

    free(array);

    long wall = nano_seconds(&t_start, &t_stop);
    return wall;
}

int main(int argc, char *argv[]) {
    srand(time(NULL));
    int size = 32000;
    long min = LONG_MAX;
    for (int i = 0; i < 25; i++) {
        long wall = benchmark(size);
        if (wall < min) {
            min = wall;
        }
    }
    printf("%d %0.2f ns\n", size, (double)min);
}