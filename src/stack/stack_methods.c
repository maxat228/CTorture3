#include <stdlib.h>
#include <stdio.h>
#include "stack_methods.h"
#include "../structures.h"

void initStack(Stack *s, int capacity) {
    s->top = -1;
    s->capacity = capacity;
    s->arr = (char*) malloc(s->capacity * sizeof(char));
}


void push(Stack *s, char operand) {
    if (s->top == s->capacity - 1) {
        int new_capacity = s->capacity * 2;
        char *temp = realloc(s->arr, new_capacity * sizeof(char));
        if (temp == NULL) {
            printf("Stack overflow\n");
            return;
        }
        s->arr = temp;
        s->capacity = new_capacity;
    }
    s->arr[++s->top] = operand;
}


char pop(Stack *s) {
    if (s->top == -1) {
        printf("Stack underflow\n");
        return '\0';
    }
    return s->arr[s->top--];
}


char peek(Stack *s) {
    if (s->top == -1) {
        printf("Stack underflow\n");
        return '\0';
    }
    return s->arr[s->top];
}


int isEmpty(Stack *s) {
    if (s->top == -1) {
        return 1;
    }
    return 0;
}