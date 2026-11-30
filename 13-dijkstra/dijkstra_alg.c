#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/time.h>
#include <time.h>
#include <limits.h>
#include <stdbool.h>
#include <string.h>
#include <stdint.h>

typedef unsigned int uint;

long nano_seconds(struct timespec *t_start, struct timespec *t_stop) {
    return (t_stop->tv_nsec - t_start->tv_nsec) +
        (t_stop->tv_sec - t_start->tv_sec)*1000000000;
}

#define MOD 127
#define BUFFER 200

typedef struct conn {
    struct city *dst ;
    uint dist ;
    struct conn *next ;
} conn ;

typedef struct city {
    char *name ;
    int id;
    conn *connections;
    struct city *next; // for the buckets
} city ;

typedef struct map {
    city **cities;
    int city_count;
} map;

typedef struct path {
    city *city;
    city *prev;
    int dist;
} path;

// ########################################################################################
// Heap Implementation ####################################################################

typedef struct heap {
    path **paths;
    int k;
    int size;
} heap;

heap *construct_heap() {
    heap *hp = (heap*)malloc(sizeof(heap));
    hp->size = 4096;
    hp->paths = (path**)malloc(sizeof(path*)*hp->size);
    hp->k = 0;
    return hp;
}

bool is_empty(heap *hp) {
    return hp->k == 0;
}

void bubble_up(heap *hp, int index) {
    if (index == 0) return; 
    
    int parent;
    if (index % 2 == 0) {
        parent = (index - 2) / 2;
    } else {
        parent = (index - 1) / 2;
    } 

    if (hp->paths[index]->dist < hp->paths[parent]->dist) {
        path *temp = hp->paths[index];
        hp->paths[index] = hp->paths[parent];
        hp->paths[parent] = temp;
        bubble_up(hp, parent);
    }
}

void enqueue(heap *hp, path *p) {
    if (hp->k >= hp->size) {
        hp->size *= 2;
        path **new = (path**)malloc(sizeof(path*)*hp->size);
        for (int i = 0; i < hp->k; i++) {
            new[i] = hp->paths[i];
        }
        free(hp->paths);
        hp->paths = new;
    }
    hp->paths[hp->k] = p;
    bubble_up(hp, hp->k);
    hp->k = hp->k + 1;
}

void sink_down(heap *hp, int index) {
    int i = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;

    if (left < hp->k && hp->paths[left]->dist < hp->paths[i]->dist)
        i = left;
    if (right < hp->k && hp->paths[right]->dist < hp->paths[i]->dist)
        i = right;

    if (i == index) return;

    path *temp = hp->paths[index];
    hp->paths[index] = hp->paths[i];
    hp->paths[i] = temp;

    sink_down(hp, i);
}

path *dequeue(heap *hp) {
    if (hp->k == 0) return NULL;
    path *res = hp->paths[0];
    hp->k--;
    hp->paths[0] = hp->paths[hp->k];
    sink_down(hp, 0);
    return res;
}

// End of Heap Implementation #############################################################
// ########################################################################################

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

city *lookup(map *trains, char *name) {
    int index = hash(name, MOD);
    city *c = trains->cities[index];
    while (c != NULL) {
        if (strcmp(c->name, name) == 0)
            return c;
        c = c->next;
    }
    // create new city
    city *new = (city*)malloc(sizeof(city));
    new->name = strdup(name);
    new->connections = NULL;
    new->id = trains->city_count;
    // add the city to the bucket
    new->next = trains->cities[index];
    trains->cities[index] = new;
    trains->city_count++;
    return new;
}

map *graph(char *file) {
    //buckets
    city **cities = (city**)malloc(sizeof(city*) * MOD);
    for(int i = 0; i < MOD; i++) cities[i] = NULL;
    
    map *trains = (map*)malloc(sizeof(map));
    trains->cities = cities;
    trains->city_count = 0;
    
    FILE *fptr = fopen(file, "r");
    if (fptr == NULL) return NULL;

    char *lineptr = malloc(sizeof(char)*BUFFER);

    size_t n = BUFFER;

    while(getline(&lineptr, &n, fptr) > 0) {
        char *copy = (char*)malloc(sizeof(char)*(strlen(lineptr)+1));
        strcpy(copy, lineptr);
        
        city *src = lookup(trains,strtok(copy, ",")); // from
        city *dst = lookup(trains, strtok(NULL, ",")); // to
        uint dist = atoi(strtok(NULL, ","));

        connect(src, dst, dist);  
        connect(dst, src, dist); // undirected graph  
    }
    fclose(fptr);
    return trains;
}

path **dijkstra_alg(city *from, city *to, int city_count) {
    path **done = (path**)malloc(sizeof(path*) * city_count);
    for (int i = 0; i < city_count; i++) done[i] = NULL;

    heap *hp = construct_heap();

    path *first = (path*)malloc(sizeof(path));
    first->city = from;
    first->prev = NULL;
    first->dist = 0;
    enqueue(hp, first);

    while (!is_empty(hp)) {
        path *p = dequeue(hp);

        if (done[p->city->id] != NULL) continue; // already visited

        done[p->city->id] = p; // add before returning

        if (p->city == to) {
            return done;
        }

        conn *connections = p->city->connections;

        while (connections != NULL) {
            path *new = (path*)malloc(sizeof(path));
            new->city = connections->dst;
            new->prev = p->city;
            new->dist = connections->dist + p->dist;
            enqueue(hp, new);

            connections = connections->next;
        }
    }
    return done; // no path found
}

int main(int argc, char *argv[]) {
    map *trains = graph("europe.csv");

    if(argc < 3) {
        printf("usage: %s <from> <to>\n", argv[0]);
        exit(1);
    }

    city *from = lookup(trains, argv[1]);
    city *to = lookup(trains, argv[2]);
    int city_count = trains->city_count;

    struct timespec t_start, t_stop;

    path **done = (path**)malloc(sizeof(path*) * city_count);

    clock_gettime(CLOCK_MONOTONIC, &t_start);
    
    done = dijkstra_alg(from, to, city_count);

    clock_gettime(CLOCK_MONOTONIC, &t_stop);
    long wall = nano_seconds(&t_start, &t_stop);

    if (done[to->id] != NULL) {
        int entries = 0;
        for (int i = 0; i < city_count; i++) {
            if (done[i] != NULL)
                entries++;
        }
        int s = done[to->id]->dist;
        printf("shortest path %d found in %.2fus\n with %d entries", s, ((double)wall)/1000, entries);
    } else {
        printf("no path found\n");
    }
}

// To run in terminal:
// cd "<this folder>"
// gcc dijkstra_alg.c -o dijkstra_alg
// ./dijkstra_alg <from> <to>
// for "trains.csv":
/*
./dijkstra_alg Malmö Göteborg
./dijkstra_alg Göteborg Stockholm
./dijkstra_alg Malmö Stockholm
./dijkstra_alg Stockholm Sundsvall
./dijkstra_alg Stockholm Umeå
./dijkstra_alg Göteborg Sundsvall
./dijkstra_alg Sundsvall Umeå
./dijkstra_alg Umeå Göteborg
./dijkstra_alg Göteborg Umeå
./dijkstra_alg Malmö Kiruna
*/
// for "europe.csv":
/*
./dijkstra_alg Malmö Göteborg
./dijkstra_alg Malmö Stockholm
./dijkstra_alg Malmö Kiruna
./dijkstra_alg Malmö Berlin
./dijkstra_alg Malmö Amsterdam
./dijkstra_alg Malmö Paris
./dijkstra_alg Malmö München
./dijkstra_alg Malmö Barcelona
./dijkstra_alg Malmö Rom
./dijkstra_alg Malmö Istanbul
./dijkstra_alg Malmö Warsawa
./dijkstra_alg Malmö Budapest
*/