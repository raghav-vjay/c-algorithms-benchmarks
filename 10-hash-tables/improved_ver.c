#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/time.h>
#include <time.h>
#include <limits.h>
#include <stdbool.h>
#include <string.h>

#define AREAS 10000
#define BUFFER 200

long nano_seconds(struct timespec *t_start, struct timespec *t_stop) {
    return (t_stop->tv_nsec - t_start->tv_nsec) +
        (t_stop->tv_sec - t_start->tv_sec)*1000000000;
}

typedef struct area {
    char *name;
    int zip;
    int pop;
} area;

typedef struct codes {
    area *areas;
    int n;
    int mod;
} codes;

codes *read_postcodes(char *file, int mod) {
    codes *postnr = (codes*)malloc(sizeof(codes));
    postnr->areas = malloc(sizeof(area) * mod); // just allocate memory
    postnr->mod = mod;

    area *areas = (area*)malloc(sizeof(area)*mod);
    for (int i = 0; i < mod; i++) {
        areas[i].zip = 0;
        areas[i].name = NULL;
        areas[i].pop = 0;
    }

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
        while (true) {
            if (areas[index].zip == 0) {
                break;
            }
            index = (index + 1) % mod;
        }
        areas[index] = a;
        k++;
    }
    fclose(fptr);

    postnr->areas = areas;
    postnr->n = k;

    return postnr;
}

bool lookup(codes *postnr, int key) {
    int index = key % postnr->mod;
    while (true) {
        if (postnr->areas[index].zip == key) {
            return true;
        }
        if (postnr->areas[index].zip == 0) {
            return false;
        }
        index = (index + 1) % postnr->mod;
    }
}

int step_through(codes *postnr, int key) {
    int steps = 0;
    int index = key % postnr->mod;
    while (true) {
        steps++;
        if (postnr->areas[index].zip == key) {
            return steps;
        }
        if (postnr->areas[index].zip == 0) {
            return steps;
        }
        index = (index + 1) % postnr->mod;
    }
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
    bool found;
    int steps = 0;
    int k = 10;
    int loop = 10000;
    codes *postnr = read_postcodes("postnummer.csv", mod);
    for (int i = 0; i < 2; i++) {
        found = lookup(postnr, keys[i]);
        steps = step_through(postnr, keys[i]);
        long min = LONG_MAX;
        for (int j = 0; j < k; j++) {
            long wall = benchmark(postnr, keys[i], loop);
            if (wall < min) min = wall;
        }
        printf("Key: %d, Steps: %d, runtime: %0.2f ns\n", keys[i], steps, (double)min/loop);
    }
}
