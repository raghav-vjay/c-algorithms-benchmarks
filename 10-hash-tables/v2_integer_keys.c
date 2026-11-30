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
} codes;

codes *read_postcodes(char *file) {
    codes *postnr = (codes*)malloc(sizeof(codes));

    area *areas = (area*)malloc(sizeof(area)*AREAS);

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

        areas[k++] = a;
    }
    fclose(fptr);

    postnr->areas = areas;
    postnr->n = k;

    return postnr;
}

bool linear_search(codes *postnr, int key) {
    for (int i = 0; i < postnr->n; i++) {
        if (postnr->areas[i].zip == key) {
            return true;
        }
    }
    return false;
}

bool binary_search(codes *postnr, int key) {
    int first = 0;
    int last = postnr->n - 1;
    while (true) {
        int index = (first + last) / 2;
        if (postnr->areas[index].zip == key) {
            return true;
        } 
        if (postnr->areas[index].zip < key && index < last) {
            first = index + 1; 
            continue;
        }
        if (postnr->areas[index].zip > key && index > first) {
            last = index - 1;
            continue;
        }
        return false;
    }
}

long benchmark(codes *postnr, int key, int loop) {
    struct timespec t_start, t_stop;
    bool found;
    clock_gettime(CLOCK_MONOTONIC, &t_start);
    for (int i = 0; i < loop; i++) found = binary_search(postnr, key);
    clock_gettime(CLOCK_MONOTONIC, &t_stop);
    long wall = nano_seconds(&t_start, &t_stop);
    return wall;
}

int main(int argc, char *argv[]) {
    int keys[] = {11115, 98499};
    int k = 10;
    int loop = 10000;
    codes *postnr = read_postcodes("postnummer.csv");
    for (int i = 0; i < 2; i++) {
        long min = LONG_MAX;
        for (int j = 0; j < k; j++) {
            long wall = benchmark(postnr, keys[i], loop);
            if (wall < min) min = wall;
        }
        printf("%0.2f ns\n", (double)min/loop);
    }
}
