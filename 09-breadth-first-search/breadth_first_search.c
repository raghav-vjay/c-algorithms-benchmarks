#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/time.h>
#include <time.h>
#include <limits.h>
#include <stdbool.h>
#include <string.h>

typedef struct node {
    int value;
    struct node *right;
    struct node *left;
} node;

typedef struct tree {
    node *root;
} tree;

// code for queue implementation --------------------------------------------------------
// ------------------------------------------------------------------------------------------------------

typedef struct cell {
    node *value;
    struct cell *next;
} cell;

typedef struct queue {
    cell *first;
    cell *last;
} queue;

queue *create_queue() {
    queue *q = (queue*)malloc(sizeof(queue));
    q->first = NULL;
    q->last = NULL;
    return q;
}

void queue_free(queue *q) {
    cell *nd = q->first;
    while (nd != NULL) {
        cell *tmp = nd->next;
        free(nd);
        nd = tmp;
    }
    free(q);
}

bool empty(queue *q) {
    return q->first == NULL;
}

void enqueue(queue* q, node *v) {
    cell *nd = malloc(sizeof(cell));
    nd->value = v;
    nd->next = NULL;
    if (q->last != NULL) {
        q->last->next = nd;
    } else {
        q->first = nd;
    }
    q->last = nd;
}

node *dequeue(queue *q) {
    node *res = NULL;
    if (!empty(q)) {
        cell *nd = q->first;
        res = nd->value;
        q->first = nd->next;
        if (empty(q)) {
            q->last = NULL;
        }
        free(nd);
    }
    return res;
}

// ------------------------------------------------------------------------------------------------------
// end of queue implementation --------------------------------------------------------------------------

tree *construct_tree() {
    tree *tr = (tree*)malloc(sizeof(tree));
    tr->root = NULL;
    return tr;
}

node *construct_node(int val) {
    node *nd = (node*)malloc(sizeof(node));
    nd->value = val;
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

void add(tree *tr, int value) {
    node *nd = construct_node(value);
    if (tr->root == NULL) {
        tr->root = nd;
        return;
    }
    node *cur = tr->root;
    while (true) {
        if (value == cur->value) {
            free_node(nd);
            return;
        }
        if (value < cur->value) {
            if (cur->left == NULL) {
                cur->left = nd;
                return;
            } else {
                cur = cur->left;
            }
        } else {
            if (cur->right == NULL) {
                cur->right = nd;
                return;
            } else {
                cur = cur->right;
            }
        }
    }
}

void print_q(tree *tr) { // breadth first
    if (tr->root == NULL) {
        return;
    }
    queue *q = create_queue();
    enqueue(q, tr->root);
    while (!empty(q)) {
        node *nd = dequeue(q);
        printf("%d ", nd->value);
        if (nd->left != NULL) {
            enqueue(q, nd->left);
        }
        if (nd->right != NULL) {
            enqueue(q, nd->right);
        }
    }
}

typedef struct sequence {
    queue *q;
} sequence;

sequence *create_sequence(tree *tr) {
    if (tr->root == NULL) {
        return NULL;
    }
    sequence *seq = (sequence*)malloc(sizeof(sequence));
    seq->q = create_queue();
    enqueue(seq->q, tr->root);
    return seq;
}

int next(sequence* seq) {
    if (empty(seq->q) || seq == NULL) {
        return -1;
    }
    node *nd = dequeue(seq->q);
    if (nd->left != NULL) {
        enqueue(seq->q, nd->left);
    }
    if (nd->right != NULL) {
        enqueue(seq->q, nd->right);
    }
    return nd->value;
}

void free_sequence(sequence *seq) {
    queue_free(seq->q);
    free(seq);
}

int main() {
    tree *tr = construct_tree();
    add(tr, 4);
    add(tr, 2);
    add(tr, 6);
    add(tr, 1);
    add(tr, 3);
    add(tr, 5);
    add(tr, 7);

    sequence *seq = create_sequence(tr);
    for (int i = 0; i < 7; i++) {
        printf("%d ", next(seq));
    }
    free_sequence(seq);
    free_tree(tr);
}