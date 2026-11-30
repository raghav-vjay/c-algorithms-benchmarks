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

void collisions(codes *postnr, int mod) {
    int mx = 20;

    int *data = (int*)malloc(sizeof(int)*mod);
    int *cols = (int*)malloc(sizeof(int)*mx);
    for(int i = 0; i < mod; i++) data[i] = 0;
    for(int i = 0; i < mx; i++) cols[i] = 0;

    for (int i = 0; i < postnr->n; i++) {
        int index = (postnr->areas[i].zip)%mod;
        data[index]++;
    }

    for(int i = 0; i < mod; i++) {
        if (data[i] < mx)
            cols[data[i]]++;
    }

    printf("mod: %d   sum: %d\n", mod, postnr->n);
    printf("Collisions | Number of buckets\n");
    printf("-------------------------------\n");
    for (int i = 1; i < mx; i++) {
        printf("%10d | %17d\n", i, cols[i]);
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    codes *postnr = read_postcodes("postnummer.csv");
    collisions(postnr, 80000);
}
