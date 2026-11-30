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

bool binary_search(int array[], int length, int key) {
    int first = 0;
    int last = length - 1;

    while (true) {
        int index = (first + last) / 2;

        if (array[index] == key) {
            return true;
        } 

        if (array[index] < key && index < last) {
            first = index + 1; 
            continue;
        }

        if (array[index] > key && index > first) {
            last = index - 1;
            continue;
        }

        return false;
    }
}

int *sorted(int n) {
    int *array = (int*)malloc(n*sizeof(int));
    int nxt = 0;
    for (int i = 0; i < n ; i++) {
        nxt += rand()%10 + 1; // range 1 to 10*n
        array[i] = nxt;
    }
    return array;
}

long benchmark(int n, int loop) {

    struct timespec t_start, t_stop;

    int *array = sorted(n);
    int *keys = (int*)malloc(n*sizeof(int)); // unsorted keys
    for (int i = 0; i < n; i++) keys[i] = rand()%(10*n) + 1; 

    bool found;

    clock_gettime(CLOCK_MONOTONIC, &t_start);
    for (int i = 0; i < loop; i++) found = binary_search(array, n, keys[i]);
    clock_gettime(CLOCK_MONOTONIC, &t_stop);

    free(array);
    free(keys);

    long wall = nano_seconds(&t_start, &t_stop);
    return wall;
}

int main(int argc, char *argv[]) {
    int sizes[] = {1000,2000,4000,8000,16000,32000,1000000};
    int k = 10;
    int loop = 1000;
    for (int i = 0; i < 7; i++) {
        int n = sizes[i];
        long min = LONG_MAX;
        for (int i = 0; i < k; i++) {
            long wall = benchmark(n, loop);
            if (wall < min)
                min = wall;
        }
        printf("%d %0.2f ns\n", n, (double)min/loop);
    }
}