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

typedef struct node {
    int value;
    struct node *next;
} node;

typedef struct queue {
    node *first;
} queue;

void queue_free(queue *q) {
    node *nd = q->first;
    while (nd != NULL) {
        node *tmp = nd->next;
        free(nd);
        nd = tmp;
    }
    free(q);
}

queue *create_queue() {
    queue *q = (queue*)malloc(sizeof(queue));
    q->first = NULL;
    return q;
}

bool empty(queue *q) { // is the queue empty?
    return q->first == NULL;
}

void enqueue(queue* q, int v) {
    node *nd = malloc(sizeof(node));
    nd->value = v;
    nd->next = NULL;
    node *prv = NULL;
    node *nxt = q->first;
    while (nxt != NULL) {
        prv = nxt;
        nxt = nxt->next;
    }
    if (prv != NULL) {
        prv->next = nd;
    } else {
        q->first = nd;
    }
}

int dequeue(queue *q) {
    int res = 0;
    if (!empty(q)) {
        node *nd = q->first;
        res = nd->value;
        q->first = nd->next;
        free(nd);
    }
    return res;
}
        

long benchmark(int size_q) {

    struct timespec t_start, t_stop;

    queue *q = create_queue();

    clock_gettime(CLOCK_MONOTONIC, &t_start);
    for (int i = 0; i <= size_q; i++) enqueue(q, i + 1);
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