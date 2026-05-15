#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../structures.h"
#include "../node_stack/node_stack_methods.h"
#include "../stack/stack_methods.h"


int priority(char operation) {
    switch (operation) {
        case '+':
        case '-':
            return 1;
        case '/':
        case '*':
            return 2;
        default:
            return 0;
    }
}


TreeNode* createLeaf(char *name) {
    TreeNode *node = malloc(sizeof(TreeNode));
    if (node == NULL) {
        return NULL;
    }
    if (strlen(name) == 1 && (name[0] == '+' || name[0] == '-' || name[0] == '*' || name[0] == '/')) {
        node->operation = name[0];
        node->operand[0] = '\0';
    } else {
        node->operation = '\0';
        strcpy(node->operand, name);
    }
    node->left = NULL;
    node->right = NULL;
    return node;
}


TreeNode* createBranch(char operation, TreeNode *left, TreeNode *right) {
    TreeNode *node = malloc(sizeof(TreeNode));
    if (node == NULL) {
        return NULL;
    }
    node->left = left;
    node->right = right;
    node->operand[0] = '\0';
    node->operation = operation;
    return node;
}


void applyOperator(Stack *opStack, NodeStack *nodeStack) {
    char operation = pop(opStack);
    TreeNode *right = popNode(nodeStack);
    TreeNode *left = popNode(nodeStack);
    TreeNode *node = createBranch(operation, left, right);
    pushNode(nodeStack, node);
}


TreeNode* parseExpression(char *expr) {
    Stack opStack;
    NodeStack nodeStack;
    initStack(&opStack, 100);
    initNodeStack(&nodeStack, 100);

    int i = 0;
    while (i < strlen(expr)) {
        char c = expr[i];
        if (c == ' ') {
            i++;
        } else if (isdigit(c) || isalpha(c)) {
            char op[100];
            int j = 0;
            while (isdigit(expr[i]) || isalpha(expr[i])) {
                op[j++] = expr[i++];
            }
            op[j] = '\0';
            pushNode(&nodeStack, createLeaf(op));
        } else if (c == '(') {
            push(&opStack, c);
            i++;
        } else if (c == ')') {
            while (!isEmpty(&opStack) && peek(&opStack) != '(') {
                applyOperator(&opStack, &nodeStack);
            }
            pop(&opStack);
            i++;
        } else if (c == '+' || c == '-' || c == '*' || c == '/') {
            while (!isEmpty(&opStack) && peek(&opStack) != '(' &&
                   priority(peek(&opStack)) >= priority(c)) {
                applyOperator(&opStack, &nodeStack);
                   }
            push(&opStack, c);
            i++;
        }
    } while (!isEmpty(&opStack)) {
        applyOperator(&opStack, &nodeStack);
    } return popNode(&nodeStack);
}


TreeNode* removeDivideByOne(TreeNode* node) {
    if (node == NULL) return NULL;
    node->right = removeDivideByOne(node->right);
    node->left = removeDivideByOne(node->left);
    if (node->operation == '/' && node->right != NULL && node->right->operation == '\0' &&
        strcmp(node->right->operand, "1") == 0) {
        TreeNode* left = node->left;
        free(node->right);
        free(node);
        return left;
    }
    return node;
}


void printTree(TreeNode* node) {
    if (node == NULL) return;

    if (node->operation == '\0') {
        printf("%s", node->operand);
    } else {
        printf("(");
        printTree(node->left);
        printf(" %c ", node->operation);
        printTree(node->right);
        printf(")");
    }
}