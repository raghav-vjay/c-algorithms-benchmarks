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

// code for (dynamic array) stack implementation --------------------------------------------------------
// ------------------------------------------------------------------------------------------------------

typedef struct stack {
    int top;
    int size;
    node **array;
} stack;

stack *create_stack() {
    node **array = (node**)malloc(100*sizeof(node*));
    stack *stk = (stack*)malloc(sizeof(stack));
    stk->size = 100;
    stk->top = 0;
    stk->array = array;
    return stk;
}

void push(stack *stk, node *nd) {
    if (stk->top == stk->size) {
        int size = stk->size * 2;
        stk->size = size;
        node **copy = (node**)malloc(size*sizeof(node*));
        for (int i = 0; i < stk->top; i++) {
            copy[i] = stk->array[i];
        }
        free(stk->array);
        stk->array = copy;
    }
    stk->array[stk->top] = nd;
    stk->top = stk->top + 1;
}

node *pop(stack *stk) {
    if (stk->top == 0){
        return NULL; // empty stack
    }
    stk->top = stk->top - 1;
    node *nd = stk->array[stk->top];
    if (stk->top <= stk->size / 2 && stk->size >1) {
        int size = stk->size / 2;
        stk->size = size;
        node **copy = (node**)malloc(size*sizeof(node*));
        for (int i = 0; i < stk->top; i++) {
            copy[i] = stk->array[i];
        }
        free(stk->array);
        stk->array = copy;
    }
    return nd;
}

// ------------------------------------------------------------------------------------------------------
// end of stack implementation --------------------------------------------------------------------------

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

bool lookup(tree *tr, int value) {
    node *cur = tr->root;
    while (cur != NULL) {
        if (cur->value == value) {
            return true;
        }
        if (value < cur->value) {
            cur = cur->left;
        } else {
            cur = cur->right;
        }
    }
    return false;
}

static void print(node *nd) {
    if (nd != NULL) {
        print(nd->left);
        printf("%d ", nd->value);
        print(nd->right);
    }
}

void print_tree(tree *tr) {
    if (tr->root != NULL)
        print(tr->root);
}

void print_s(tree *tr) {
    stack *stk = create_stack();
    node *cur = tr->root;
    while (cur->left != NULL) {
        push(stk, cur);
        cur = cur->left;
    }
    while(cur != NULL) {
        printf("%d ", cur->value);
        if( cur->right != NULL) {
            cur = cur->right;
            while (cur->left != NULL) {
                push(stk, cur);
                cur = cur->left;
            }
        } else {
            cur = pop(stk); // returns NULL if stack is empty
        }
    }
}

int main() {
    tree *tr = construct_tree();
    add(tr, 5);
    add(tr, 3);
    add(tr, 7);
    add(tr, 2);
    add(tr, 4);
    add(tr, 6);
    add(tr, 8);

    print_tree(tr);

    free_tree(tr);
}