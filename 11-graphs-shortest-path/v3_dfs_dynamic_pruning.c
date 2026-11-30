#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/time.h>
#include <time.h>
#include <limits.h>
#include <stdbool.h>
#include <string.h>
#include <stdint.h>

long nano_seconds(struct timespec *t_start, struct timespec *t_stop) {
    return (t_stop->tv_nsec - t_start->tv_nsec) +
        (t_stop->tv_sec - t_start->tv_sec)*1000000000;
}

typedef unsigned int uint;

#define MOD 127
#define BUFFER 200

typedef struct conn {
    struct city *dst ;
    uint dist ;
    struct conn *next ;
} conn ;

typedef struct city {
    char *name ;
    conn *connections;
    struct city *next; // for the buckets
} city ;

typedef struct map {
    city **cities;
} map;

void connect(city *src, city *dst, int dist) {
    conn *new = (conn*)malloc(sizeof(conn));
    new->dst = dst;
    new->dist = dist;
    // add the connection from src to dst
    new->next = src->connections;
    src->connections = new;
}

int hash(char *name, int mod) {
    int h = 0;
    int i = 0;
    unsigned char c = 0;
    while((c = name[i]) != 0) {
        h = (h*31 + c) % mod;
        i++;
    }
    return h;
}

city *lookup(city **cities, char *name) {
    int index = hash(name, MOD);
    city *c = cities[index];
    while (c != NULL) {
        if (strcmp(c->name, name) == 0)
            return c;
        c = c->next;
    }
    // create new city
    city *new = (city*)malloc(sizeof(city));
    new->name = strdup(name);
    new->connections = NULL;
    // add the city to the bucket
    new->next = cities[index];
    cities[index] = new;
    return new;
}

map *graph(char *file) {
    //buckets
    city **cities = (city**)malloc(sizeof(city*) * MOD);
    for(int i = 0; i < MOD; i++) cities[i] = NULL;
    
    map *trains = (map*)malloc(sizeof(map));
    trains->cities = cities;
    
    FILE *fptr = fopen(file, "r");
    if (fptr == NULL) return NULL;

    char *lineptr = malloc(sizeof(char)*BUFFER);

    size_t n = BUFFER;

    while(getline(&lineptr, &n, fptr) > 0) {
        char *copy = (char*)malloc(sizeof(char)*(strlen(lineptr)+1));
        strcpy(copy, lineptr);
        
        city *src = lookup(cities,strtok(copy, ",")); // from
        city *dst = lookup(cities, strtok(NULL, ",")); // to
        uint dist = atoi(strtok(NULL, ","));

        connect(src, dst, dist);  
        connect(dst, src, dist); // undirected graph  
    }
    fclose(fptr);
    return trains;
}

int loop(city **path, int k, city *c) {
    for (int i = 0; i < k; i++) {
        if (path[i] == c)
            return true;
    }
    return false;
}

int shortest_path(city *from, city *to, city **path, int k, int max) {
    if (from == to) {
        return 0;
    }
    path[k] = from;
    int sofar = -1;
    conn *nxt = from->connections;
    while(nxt != NULL) {
        if (!loop(path, k, nxt->dst) && (max == -1 || (nxt->dist <= max))) {
            int d;
            if (max == -1) {
                d = shortest_path(nxt->dst, to, path, k+1, -1);
            } else {
                d = shortest_path(nxt->dst, to, path, k+1, max - nxt->dist);
            }
            if (d >= 0 && ((sofar == -1 ) || (d + nxt->dist) < sofar)) {
                sofar = (d + nxt->dist);
                if (max == -1 || sofar < max)
                    max = sofar;
            }
        }
        nxt = nxt->next;
    }
    return sofar;
}

int main(int argc, char *argv[]) {
    map *trains = graph("trains.csv");

    if(argc < 3) {
        printf("usage: %s <from> <to>\n", argv[0]);
        exit(1);
    }

    city *from = lookup(trains->cities, argv[1]);
    city *to = lookup(trains->cities, argv[2]);

    struct timespec t_start, t_stop;

    city *path[1000];

    clock_gettime(CLOCK_MONOTONIC, &t_start);
    
    int s = shortest_path(from, to, path, 0, -1);

    clock_gettime(CLOCK_MONOTONIC, &t_stop);
    long wall = nano_seconds(&t_start, &t_stop);

    if (s > 0)
        printf("shortest path %d found in %.2fms\n", s, ((double)wall)/1000000);
    else
        printf("no path found\n");
}

// To run in terminal:
// cd "<this folder>"
// gcc v3_dfs_dynamic_pruning.c -o v3_dfs_dynamic_pruning
// ./v3_dfs_dynamic_pruning <from> <to>
/*
./v3_dfs_dynamic_pruning Malmö Göteborg
./v3_dfs_dynamic_pruning Göteborg Stockholm
./v3_dfs_dynamic_pruning Malmö Stockholm
./v3_dfs_dynamic_pruning Stockholm Sundsvall
./v3_dfs_dynamic_pruning Stockholm Umeå
./v3_dfs_dynamic_pruning Göteborg Sundsvall
./v3_dfs_dynamic_pruning Sundsvall Umeå
./v3_dfs_dynamic_pruning Umeå Göteborg
./v3_dfs_dynamic_pruning Göteborg Umeå
./v3_dfs_dynamic_pruning Malmö Kiruna
*/