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

void linked_add(linked *lnk, int item) {
    cell *new = (cell*)malloc(sizeof(cell));
    new->value = item;
    new->tail = lnk->first;
    lnk->first = new;
}

int linked_length(linked *lnk) {
    cell *nxt = lnk->first;
    int length = 0;
    while (nxt != NULL) {
        length++;
        nxt = nxt->tail;
    }
    return length;
}

bool linked_find(linked *lnk, int item) {
    cell *nxt = lnk->first;
    while (nxt != NULL) {
        if (nxt->value == item) {
            return true;
        }
        nxt = nxt->tail;
    }
    return false;
}

void linked_remove(linked *lnk, int item) {
    cell *nxt = lnk->first;
    cell *prv = NULL;
    while (nxt != NULL) {
        if (nxt->value == item) {
            if (prv == NULL) {
                lnk->first = nxt->tail;
            } else {
                prv->tail = nxt->tail;
            }
            free(nxt);
            return;
        }
        prv = nxt;
        nxt = nxt->tail;
    }
}

linked *linked_init(int n) {
    linked *a = linked_create();
    for (int i = 0; i < n; i++) {
        linked_add(a, i);
    }
    return a;
}

void linked_append(linked *a, linked *b) {
    cell *nxt = a->first;
    cell *prv = NULL;
    while(nxt != NULL) {
        prv = nxt;
        nxt = nxt->tail;
    }
    if (prv != NULL) {
        prv->tail = b->first; 
    } else {
        a->first = b->first;

    }
    b->first = NULL;
}

long benchmark(int size_a, int size_b) {

    struct timespec t_start, t_stop;

    linked *a = linked_init(size_a);
    linked *b = linked_init(size_b);

    // warmup cache
    for (int i = 0; i <= 5; i++) {
        linked *x = linked_init(size_a);
        linked *y = linked_init(size_b);
        linked_append(x, y);
        linked_free(x);
        linked_free(y);
    }

    clock_gettime(CLOCK_MONOTONIC, &t_start);
    linked_append(a, b);
    clock_gettime(CLOCK_MONOTONIC, &t_stop);

    linked_free(a);
    linked_free(b);

    long wall = nano_seconds(&t_start, &t_stop);
    return wall;
}

int main(int argc, char *argv[]) {
    int sizes[] = {10000,20000,40000,80000,160000,320000};
    int a_size = 10000;
    int k = 10;
    for (int i = 0; i < 6; i++) {
        int b_size = sizes[i];
        long min = LONG_MAX;
        for (int i = 0; i < k; i++) {
            long wall = benchmark(a_size, b_size);
            if (wall < min)
                min = wall;
        }
        printf("%d %0.2f ns\n", b_size, (double)min);
    }
}