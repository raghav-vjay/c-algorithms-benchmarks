#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/time.h>
#include <time.h>
#include <limits.h>
#include <stdbool.h>
#include <string.h>

typedef struct area {
    char *name;
    int zip;
    int pop;
} area;

typedef struct cell {
    area area;
    struct cell *tail;
} cell;

typedef struct linked {
    cell *first;
} linked;

typedef struct codes {
    linked **areas;
    int n;
    int mod;
} codes;

// ****************************************************************************************
// Linked list implementation *************************************************************

linked *linked_create() {
    linked *new = (linked*)malloc(sizeof(linked));
    new->first = NULL;
    return new;
}

void linked_free(linked *lnk) {
    cell *nxt = lnk->first;
    while (nxt != NULL) {
        cell *tmp = nxt->tail;
        free(nxt->area.name);
        free(nxt);
        nxt = tmp;
    }
    free(lnk);
}

void linked_add(linked *lnk, area area) {
    cell *new = (cell*)malloc(sizeof(cell));
    new->area = area;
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

bool linked_find(linked *lnk, int zip) {
    cell *nxt = lnk->first;
    while (nxt != NULL) {
        if (nxt->area.zip == zip) {
            return true;
        }
        nxt = nxt->tail;
    }
    return false;
}

void linked_remove(linked *lnk, int zip) {
    cell *nxt = lnk->first;
    cell *prv = NULL;
    while (nxt != NULL) {
        if (nxt->area.zip == zip) {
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
// ****************************************************************************************
// ****************************************************************************************

#define AREAS 10000
#define BUFFER 200

long nano_seconds(struct timespec *t_start, struct timespec *t_stop) {
    return (t_stop->tv_nsec - t_start->tv_nsec) +
        (t_stop->tv_sec - t_start->tv_sec)*1000000000;
}

codes *read_postcodes(char *file, int mod) {
    codes *postnr = (codes*)malloc(sizeof(codes));

    linked **areas = (linked**)malloc(sizeof(linked*)*mod);
    for (int i = 0; i < mod; i++) areas[i] = NULL;

    FILE *fptr = fopen(file, "r");

    int k = 0;

    char *lineptr = malloc(sizeof(char)*BUFFER);
    size_t n = BUFFER;

    while((k < AREAS) && (getline(&lineptr, &n, fptr) > 0)) {
        char *copy = (char*)malloc(sizeof(char)*n);
        strcpy(copy, lineptr);

        area a;
        char *zip = strdup(strtok(copy, ","));
        a.zip = atoi(zip)*100 + atoi(zip+3);
        a.name = strdup(strtok(NULL, ","));
        a.pop = atoi(strtok(NULL, ","));

        int index = a.zip%mod;
        if (areas[index] == NULL) {
            areas[index] = linked_create();
        }
        linked_add(areas[index], a);
        k++;
    }
    fclose(fptr);

    postnr->areas = areas;
    postnr->n = k;
    postnr->mod = mod;

    return postnr;
}

bool lookup(codes *postnr, int key) {
    int index = key % postnr->mod;
    if (postnr->areas[index] == NULL) {
        return false;
    }
    return linked_find(postnr->areas[index], key);
}

long benchmark(codes *postnr, int key, int loop) {
    struct timespec t_start, t_stop;
    bool found;
    clock_gettime(CLOCK_MONOTONIC, &t_start);
    for (int i = 0; i < loop; i++) found = lookup(postnr, key);
    clock_gettime(CLOCK_MONOTONIC, &t_stop);
    long wall = nano_seconds(&t_start, &t_stop);
    return wall;
}

int main(int argc, char *argv[]) {
    int keys[] = {11115, 98499};
    int mod = 80000;
    int k = 10;
    int loop = 10000;
    codes *postnr = read_postcodes("postnummer.csv", mod);
    for (int i = 0; i < 2; i++) {
        long min = LONG_MAX;
        for (int j = 0; j < k; j++) {
            long wall = benchmark(postnr, keys[i], loop);
            if (wall < min) min = wall;
        }
        printf("%0.2f ns\n", (double)min/loop);
    }
}