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

typedef struct queue {
    int *array;
    int first;
    int last;
    int size;
    int count; // number of elements in the queue
} queue;

void queue_free(queue *q) {
    free(q->array);
    free(q);
}

queue *create_queue(int size) {
    queue *q = (queue*)malloc(sizeof(queue));
    q->size = size;
    q->array = (int*)malloc(q->size*sizeof(int));
    q->first = 0;
    q->last = -1;
    q->count = 0;
    return q;
}

bool empty(queue *q) {
    return q->count == 0;
}

bool full(queue *q) {
    return q->count == q->size;
}

void resize(queue *q) { // for enqueue
    int *new_array = (int*)malloc(2*q->size*sizeof(int));
    for (int i = 0; i < q->count; i++) {
        new_array[i] = q->array[(q->first + i) % q->size];
    }
    free(q->array);
    q->array = new_array;
    q->first = 0;
    q->last = q->count - 1;
    q->size *= 2;
}

void enqueue(queue* q, int v) {
    if (full(q)) {
        resize(q);
    }
    q->last = (q->last + 1) % q->size;
    q->array[q->last] = v;
    q->count++;
}

int dequeue(queue *q) {
    if (empty(q)) {
        return 0;
    }
    int res = q->array[q->first];
    q->first = (q->first + 1) % q->size;
    q->count = q->count - 1;
    if (empty(q)) {
        q->first = 0;
        q->last = -1;
    }
    return res;
}
        

long benchmark(int size_q) {

    struct timespec t_start, t_stop;

    queue *q = create_queue(100);

    clock_gettime(CLOCK_MONOTONIC, &t_start);
    for (int i = 0; i < size_q; i++) enqueue(q, i + 1);
    clock_gettime(CLOCK_MONOTONIC, &t_stop);

    queue_free(q);

    long wall = nano_seconds(&t_start, &t_stop);
    return wall;
}

int main(int argc, char *argv[]) {
    int sizes[] = {1000,2000,4000,8000,16000,32000};
    int k = 10;
    for (int i = 0; i < 6; i++) {
        int size_q = sizes[i];
        long min = LONG_MAX;
        for (int i = 0; i < k; i++) {
            long wall = benchmark(size_q);
            if (wall < min)
                min = wall;
        }
        printf("%d %0.2f ns\n", size_q, (double)min/size_q);
    }
}