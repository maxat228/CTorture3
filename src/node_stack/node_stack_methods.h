#ifndef NODE_STACK_METHODS_H
#define NODE_STACK_METHODS_H
#include "../structures.h"

void initNodeStack(NodeStack *s, int capacity);
void pushNode(NodeStack *s, TreeNode *node);
TreeNode* popNode(NodeStack *s);
TreeNode* peekNode(NodeStack *s);
int isEmptyNode(NodeStack *s);

#endif