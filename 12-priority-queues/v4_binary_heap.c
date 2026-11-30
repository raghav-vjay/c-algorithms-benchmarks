#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/time.h>
#include <time.h>
#include <limits.h>
#include <stdbool.h>
#include <string.h>

long nano_seconds(struct timespec *t_start, struct timespec *t_stop) {
    return (t_stop->tv_nsec - t_start->tv_nsec) +
        (t_stop->tv_sec - t_start->tv_sec)*1000000000;
}

typedef struct heap {
    int *array;
    int k;
    int size;
} heap;

heap *construct_heap() {
    heap *hp = (heap*)malloc(sizeof(heap));
    hp->size = 4096;
    hp->array = (int*)malloc(sizeof(int)*hp->size);
    hp->k = 0;
    return hp;
}

void bubble_up(heap *hp, int index) {
    if (index == 0) return; 
    
    int parent;
    if (index % 2 == 0) {
        parent = (index - 2) / 2;
    } else {
        parent = (index - 1) / 2;
    } 

    if (hp->array[index] < hp->array[parent]) {
        int temp = hp->array[index];
        hp->array[index] = hp->array[parent];
        hp->array[parent] = temp;
        bubble_up(hp, parent);
    }
}

void enqueue(heap *hp, int val) {
    if (hp->k >= hp->size) {
        hp->size *= 2;
        int *new = (int*)malloc(sizeof(int)*hp->size);
        for (int i = 0; i < hp->k; i++) {
            new[i] = hp->array[i];
        }
        free(hp->array);
        hp->array = new;
    }
    hp->array[hp->k] = val;
    bubble_up(hp, hp->k);
    hp->k = hp->k + 1;
}

void sink_down(heap *hp, int index) {
    int i = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;

    if (left < hp->k && hp->array[left] < hp->array[i])
        i = left;
    if (right < hp->k && hp->array[right] < hp->array[i])
        i = right;

    if (i == index) return;

    int temp = hp->array[index];
    hp->array[index] = hp->array[i];
    hp->array[i] = temp;

    sink_down(hp, i);
}

int dequeue(heap *hp) {
    if (hp->k == 0) return -1;
    int res = hp->array[0];
    hp->k--;
    hp->array[0] = hp->array[hp->k];
    sink_down(hp, 0);
    return res;
}

int push(heap *hp, int incr) {
    if (hp->k == 0)
        return 0;

    hp->array[0] += incr;
    int depth = 0;
    int index = 0;

    while (1) {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int i = index;

        if (left < hp->k && hp->array[left] < hp->array[i])
            i = left;
        if (right < hp->k && hp->array[right] < hp->array[i])
            i = right;

        if (i == index) break;
        int temp = hp->array[index];
        hp->array[index] = hp->array[i];
        hp->array[i] = temp;
        index = i;
        depth++;
    }
    return depth;
}

int bench_depth() {
    heap *hp = construct_heap();
    for (int i = 0; i < 1024; i++) {
        enqueue(hp, rand() % 10001);
    }
    int res = push(hp, rand() % 91 + 10);
    free(hp->array);
    free(hp);
    return res;
}

long benchmark(int loop) {

    struct timespec t_start, t_stop;

    heap *hp = construct_heap();
    for (int i = 0; i < 1024; i++) {
        enqueue(hp, rand() % 10001);
    }

    int *incrs = (int*)malloc(sizeof(int)*loop);
    for (int i = 0; i < loop; i++) incrs[i] = rand() % 91 + 10;

    clock_gettime(CLOCK_MONOTONIC, &t_start);
    for (int i = 0; i < loop; i++) {
        // int val = dequeue(hp);
        // enqueue(hp, val + incrs[i]);
        push(hp, incrs[i]);
    }
    clock_gettime(CLOCK_MONOTONIC, &t_stop);

    free(hp->array);
    free(hp);
    free(incrs);
    
    long wall = nano_seconds(&t_start, &t_stop);
    return wall;
}

int main() {
    srand(time(NULL));
    int loop = 1000;
    long min = LONG_MAX;
    for (int j = 0; j < 10; j++) {
        long wall = benchmark(loop);
        if (wall < min)
            min = wall;
    }
    printf("%0.2f ns to increment\n", (double)min/loop);
    int sum = 0;
    for (int i = 0; i < 1000; i++) {
        sum += bench_depth();
    }
    printf("average depth: %d\n", sum/1000);
}