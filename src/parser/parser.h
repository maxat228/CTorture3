#ifndef PARSER_H
#define PARSER_H
#include "../structures.h"

TreeNode* createLeaf(char *name);
TreeNode* createBranch(char operation, TreeNode *left, TreeNode *right);
int priority(char op);
void applyOperator(Stack *opStack, NodeStack *nodeStack);
TreeNode* parseExpression(char *expr);
TreeNode* removeDivideByOne(TreeNode *node);
void printTree(TreeNode *node);

#endif