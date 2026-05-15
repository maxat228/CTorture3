#include <stdlib.h>
#include <stdio.h>
#include "node_stack_methods.h"
#include "../structures.h"

void initNodeStack(NodeStack *s, int capacity) {
    s->top = -1;
    s->capacity = capacity;
    s->arr = malloc(s->capacity * sizeof(char));
}


void pushNode(NodeStack *s, TreeNode *node) {
    if (s->top == s->capacity - 1) {
        int new_capacity = s->capacity * 2;
        TreeNode **temp = realloc(s->arr, new_capacity * sizeof(char));
        if (temp == NULL) {
            printf("NodeStack overflow\n");
            return;
        }
        s->capacity = new_capacity;
        s->arr = temp;
    }
    s->arr[++s->top] = node;
}


TreeNode* popNode(NodeStack *s) {
    if (s->top == -1) {
        printf("NodeStack underflow\n");
        return NULL;
    }
    return s->arr[s->top--];
}


TreeNode* peekNode(NodeStack *s) {
    if (s->top == -1) {
        printf("NodeStack underflow\n");
        return NULL;
    }
    return s->arr[s->top];
}


int isEmptyNode(NodeStack *s) {
    if (s->top == -1) {
        return 1;
    }
    return 0;
}