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
    struct city *dst;
    uint dist;
    struct conn *next;
} conn ;

typedef struct city {
    char *name ;
    conn *connections;
    struct city *next; // for the buckets
} city;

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

int shortest(city *from, city *to, int left) {
    if (from == to) {
        return 0;
    }
    int sofar = -1;
    conn *nxt = from->connections;
    while(nxt != NULL) {
        if (nxt->dist <= left) {
            int d = shortest(nxt->dst, to, left - nxt->dist);
            if (d >= 0 && ((sofar == -1 ) || (d + nxt->dist) < sofar))
                sofar = (d + nxt->dist);
        }
        nxt = nxt->next;
    }
    return sofar;
}

int main(int argc, char *argv[]) {
    map *trains = graph("trains.csv");

    if(argc < 4) {
        printf("usage: %s <from> <to> <limit>\n", argv[0]);
        exit(1);
    }

    city *from = lookup(trains->cities, argv[1]);
    city *to = lookup(trains->cities, argv[2]);
    int limit = atoi(argv[3]);

    struct timespec t_start, t_stop;

    clock_gettime(CLOCK_MONOTONIC, &t_start);

    int s = shortest(from, to, limit);

    clock_gettime(CLOCK_MONOTONIC, &t_stop);
    long wall = nano_seconds(&t_start, &t_stop);

    if (s > 0)
        printf("shortest path %d found in %.2fms\n", s, ((double)wall)/1000000);
    else
        printf("no path found\n");
}

// To run in terminal:
// cd "<this folder>"
// gcc v1_dfs_depth_limit.c -o v1_dfs_depth_limit
// ./v1_dfs_depth_limit <from> <to> <limit>
/*
./v1_dfs_depth_limit Malmö Göteborg
./v1_dfs_depth_limit Göteborg Stockholm
./v1_dfs_depth_limit Malmö Stockholm
./v1_dfs_depth_limit Stockholm Sundsvall
./v1_dfs_depth_limit Stockholm Umeå
./v1_dfs_depth_limit Göteborg Sundsvall
./v1_dfs_depth_limit Sundsvall Umeå
./v1_dfs_depth_limit Umeå Göteborg
./v1_dfs_depth_limit Göteborg Umeå
./v1_dfs_depth_limit Malmö Kiruna
*/