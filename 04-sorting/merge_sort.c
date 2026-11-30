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

void merge(int *org, int *aux, int lo, int mid, int hi) {
    
    // copy all items from lo to hi from org to aux
    for (int i = lo; i <= hi; i++) {
        aux[i] = org[i];
    }

    int i = lo; // the index in the first part
    int j = mid+1; // the index in the second part

    // for all indices from lo to hi
    for ( int k = lo; k <= hi; k++) {

        if (i > mid) { // left part is fully used
            org[k] = aux[j];
            j++;
        } else if (j > hi) { // right part is fully used
            org[k] = aux[i];
            i++;
        } else if (aux[i] <= aux[j]) { 
            org[k] = aux[i]; 
            i++;
        } else { // aux[j] < aux[i]
            org[k] = aux[j]; 
            j++;
        }
    }
}

void merge_sort(int *org, int *aux, int lo, int hi) {
    if (lo != hi) {
        int mid = (lo + hi)/2;

        // sort the items from lo to mid
        merge_sort(org, aux, lo, mid);
        
        // sort the items from mid+1 to hi
        merge_sort(org, aux, mid + 1, hi);
        
        // merge the two sections using the additional array
        merge(org, aux, lo, mid, hi);
    }
}

long benchmark(int n) {

    struct timespec t_start, t_stop;

    int *array = generate_array(n);
    int *aux = (int*)malloc(n*sizeof(int));

    // warm up cache
    for (int i = 0; i < 5; i++) {
        int *trial = generate_array(n);
        int *trialAux = (int*)malloc(n*sizeof(int));
        merge_sort(trial, trialAux, 0, n - 1);
        free(trial);
        free(trialAux);
    }

    clock_gettime(CLOCK_MONOTONIC, &t_start);
    merge_sort(array, aux, 0, n - 1);
    clock_gettime(CLOCK_MONOTONIC, &t_stop);

    free(array);
    free(aux);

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