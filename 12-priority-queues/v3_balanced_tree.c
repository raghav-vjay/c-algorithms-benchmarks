#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/time.h>
#include <time.h>
#include <limits.h>
#include <stdbool.h>
#include <string.h>

long nano_seconds(struct timespec *t_start, struct timespec *t_stop) {
    return (t_stop->tv_nsec - t_start->tv_nsec) +
        (t_stop->tv_sec - t_start->tv_sec)*1000000000;
}

typedef struct node {
    int value;
    int size;
    struct node *right;
    struct node *left;
} node;

typedef struct tree {
    node *root;
} tree;

tree *construct_tree() {
    tree *tr = (tree*)malloc(sizeof(tree));
    tr->root = NULL;
    return tr;
}

node *construct_node(int val) {
    node *nd = (node*)malloc(sizeof(node));
    nd->value = val;
    nd->size = 1;
    nd->left = NULL;
    nd->right = NULL;
    return nd;
}

void free_node(node *nd) {
    if (nd != NULL) {
        free_node(nd->left);
        free_node(nd->right);
        free(nd);
    }
}

void free_tree(tree *tr) {
    free_node(tr->root);
    free(tr);
}

int size(node *nd) {
    if (nd == NULL) {
        return 0;
    }
    return nd->size;
}

void enqueue_node(node *nd, int val) {
    nd->size++;
    if (val < nd->value) {
        int temp = nd->value;
        nd->value = val;
        val = temp;
    }
    if (size(nd->left) <= size(nd->right)) {
        if (nd->left == NULL) {
            nd->left = construct_node(val);
        } else {
            enqueue_node(nd->left, val);
        }
    } else {
        if (nd->right == NULL) {
            nd->right = construct_node(val);
        } else {
            enqueue_node(nd->right, val);
        }
    }
}

void enqueue(tree *tr, int val) {
    if (tr->root == NULL) {
        tr->root = construct_node(val);
    } else {
        enqueue_node(tr->root, val);
    }
}

node *dequeue_node(node *nd) {
    if (nd->left == NULL && nd->right == NULL) {
        free(nd);
        return NULL;
    }
    if (nd->left != NULL && nd->right != NULL) {
        if (nd->left->value < nd->right->value) {
            node *left = nd->left;
            nd->value = left->value;
            nd->left = dequeue_node(left);
        } else {
            node *right = nd->right;
            nd->value = right->value;
            nd->right = dequeue_node(right);
        }
    } else {
        if (nd->left != NULL) {
            node *left = nd->left;
            nd->value = left->value;
            nd->left = dequeue_node(left);
        } else {
            node *right = nd->right;
            nd->value = right->value;
            nd->right = dequeue_node(right);
        }
    }
    nd->size--;
    return nd;
}

int dequeue(tree *tr) {
    if (tr->root == NULL)
        return -1;
    int res = tr->root->value;
    tr->root = dequeue_node(tr->root);
    return res;
}

int push_node(node *nd, int incr, int depth) {
    if (nd == NULL) {
        return depth;
    }
    nd->value += incr;
    if (nd->left != NULL && nd->right != NULL) {
        if (nd->left->value < nd->right->value && nd->left->value < nd->value) {
            int temp = nd->value;
            nd->value = nd->left->value;
            nd->left->value = temp;
            return push_node(nd->left, 0, depth + 1);
        } else if (nd->right->value < nd->value) {
            int temp = nd->value;
            nd->value = nd->right->value;
            nd->right->value = temp;
            return push_node(nd->right, 0, depth + 1);
        }
    } else {
        if (nd->left != NULL) {
            if (nd->left->value < nd->value) {
                int temp = nd->value;
                nd->value = nd->left->value;
                nd->left->value = temp;
                return push_node(nd->left, 0, depth + 1);
            }
        } else if (nd->right != NULL) {
            if (nd->right->value < nd->value) {
                int temp = nd->value;
                nd->value = nd->right->value;
                nd->right->value = temp;
                return push_node(nd->right, 0, depth + 1);
            }
        }
    }
    return depth;
}

int push(tree *tr, int incr) {
    if (tr->root == NULL)
        return -1;
    int depth = 0;
    return push_node(tr->root, incr, depth);
}

int bench_depth() {
    tree *tr = construct_tree();
    for (int i = 0; i < 1024; i++) {
        enqueue(tr, rand() % 10001);
    }
    int res = push(tr, rand() % 91 + 10);
    free_tree(tr);
    return res;
}

long benchmark(int loop) {

    struct timespec t_start, t_stop;

    tree *tr = construct_tree();
    for (int i = 0; i < 1024; i++) {
        enqueue(tr, rand() % 10001);
    }

    int *incrs = (int*)malloc(sizeof(int)*loop);
    for (int i = 0; i < loop; i++) incrs[i] = rand() % 91 + 10;


    clock_gettime(CLOCK_MONOTONIC, &t_start);
    for (int i = 0; i < loop; i++) {
        // int val = dequeue(tr);
        // enqueue(tr, val + incrs[i]);
        push(tr, incrs[i]);
    }
    clock_gettime(CLOCK_MONOTONIC, &t_stop);

    free_tree(tr);
    free(incrs);
    
    long wall = nano_seconds(&t_start, &t_stop);
    return wall;
}

int main() {
    srand(time(NULL));
    int loop = 1000;
    long min = LONG_MAX;
    for (int j = 0; j < 10; j++) {
        long wall = benchmark(loop);
        if (wall < min)
            min = wall;
    }
    printf("%0.2f ns to increment\n", (double)min/loop);
    int sum = 0;
    for (int i = 0; i < 1000; i++) {
        sum += bench_depth();
    }
    printf("average depth: %d\n", sum/1000);
}