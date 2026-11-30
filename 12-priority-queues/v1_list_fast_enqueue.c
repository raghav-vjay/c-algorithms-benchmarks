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

typedef struct cell {
    int value;
    struct cell *tail;
} cell;

typedef struct linked {
    cell *first;
} linked;

linked *linked_create() {
    linked *new = (linked*)malloc(sizeof(linked));
    new->first = NULL;
    return new;
}

void linked_free(linked *lnk) {
    cell *nxt = lnk->first;
    while (nxt != NULL) {
        cell *tmp = nxt->tail;
        free(nxt);
        nxt = tmp;
    }
    free(lnk);
}

void enqueue(linked *lnk, int item) {
    cell *new = (cell*)malloc(sizeof(cell));
    new->value = item;
    new->tail = lnk->first;
    lnk->first = new;
}

int dequeue(linked *lnk) {
    cell *nxt = lnk->first;
    cell *prv = NULL;

    cell *min_nxt = lnk->first;
    cell *min_prv = NULL;

    while (nxt != NULL) {
        if (nxt->value < min_nxt->value) {
            min_nxt = nxt;
            min_prv = prv;
        }
        prv = nxt;
        nxt = nxt->tail;
    }

    if (min_prv == NULL) {
        lnk->first = min_nxt->tail;
    } else {
        min_prv->tail = min_nxt->tail;
    }
    int val = min_nxt->value;
    
    free(min_nxt);
    return val;
}

linked *linked_init(int n) {
    linked *a = linked_create();
    for (int i = 0; i < n; i++) {
        enqueue(a, i);
    }
    return a;
}

long benchmark(int size, int loop) {

    struct timespec t_start, t_stop;

    linked *list = linked_init(size);

    clock_gettime(CLOCK_MONOTONIC, &t_start);
    for (int i = 0; i < loop; i++) {
        // int item = dequeue(list);
        enqueue(list, size + i);
    }
    clock_gettime(CLOCK_MONOTONIC, &t_stop);

    linked_free(list);
    
    long wall = nano_seconds(&t_start, &t_stop);
    return wall;
}

int main(int argc, char *argv[]) {
    int sizes[] = {1000,2000,4000,8000,16000,32000};
    int loop = 1000;
    int k = 10;
    for (int i = 0; i < 6; i++) {
        int size = sizes[i];
        long min = LONG_MAX;
        for (int j = 0; j < k; j++) {
            long wall = benchmark(size, loop);
            if (wall < min)
                min = wall;
        }
        printf("%d %0.2f ns\n", size, (double)min/loop);
    }
}