#ifndef STRUCTURES_H
#define STRUCTURES_H

typedef struct TreeNode {
    char operation;
    char operand[50];
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;


typedef struct {
    char *arr;
    int top;
    int capacity;
} Stack;


typedef struct {
    TreeNode **arr;
    int top;
    int capacity;
} NodeStack;


#endif
