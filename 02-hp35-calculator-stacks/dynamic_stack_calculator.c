#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

/*
Run this in terminal by pasting:
gcc dynamic_stack_calculator.c -o dynamic_stack_calculator && ./dynamic_stack_calculator
*/

typedef struct stack {
    int top;
    int size;
    int *array;
} stack;

stack *new_stack(int size) {
    int *array = (int*)malloc(size*sizeof(int));
    stack *stk = (stack*)malloc(sizeof(stack));
    stk->size = size;
    stk->top = 0;
    stk->array = array;
    return stk;
}

void push(stack *stk, int val) {

    if (stk->top == stk->size) {
        int size = stk->size * 2;
        stk->size = size;
        int *copy = (int*)malloc(size*sizeof(int));
        for (int i = 0; i < stk->top; i++) {
            copy[i] = stk->array[i];
        }
        free(stk->array);
        stk->array = copy;
    }

    stk->array[stk->top] = val;
    stk->top = stk->top + 1;
}

int pop(stack *stk) {

    if (stk->top == 0){
        return -1; // empty stack
    }

    stk->top = stk->top - 1;
    int val = stk->array[stk->top];

    if (stk->top <= stk->size / 2 && stk->size >1) {
        int size = stk->size / 2;
        stk->size = size;
        int *copy = (int*)malloc(size*sizeof(int));
        for (int i = 0; i < stk->top; i++) {
            copy[i] = stk->array[i];
        }
        free(stk->array);
        stk->array = copy;
    }

    return val;
}

int main() {

    stack *stk = new_stack(10);

    printf("HP-35 pocket calculator\n");
    int n = 10;
    char *buffer = malloc(n);

    bool run = true;

    while(run) {
        printf(" > ");
        fflush(stdout);
        fgets(buffer, n, stdin);

        if (strcmp(buffer, "\n") == 0) {
            run = false;
        } else if (strcmp(buffer, "+\n") == 0) {
            int a = pop(stk);
            int b = pop(stk);
            push(stk, a+b);
        } else if (strcmp(buffer, "-\n") == 0) {
            int a = pop(stk);
            int b = pop(stk);
            push(stk, b-a);
        } else if (strcmp(buffer, "*\n") == 0) {
            int a = pop(stk);
            int b = pop(stk);
            push(stk, a*b);
        } else if (strcmp(buffer, "/\n") == 0) {
            int a = pop(stk);
            int b = pop(stk);
            push(stk, b/a);      
        } else {
            int val = atoi(buffer);
            push(stk, val);
        }
    }
    printf("the result is: %d\n\n", pop(stk));
    printf("I love reversed polish notation, don't you?\n");
}