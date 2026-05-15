#ifndef STACK_METHODS_H
#define STACK_METHODS_H

#include "../structures.h"

void initStack(Stack *s, int capacity);
void push(Stack *s, char operand);
char pop(Stack *s);
char peek(Stack *s);
int isEmpty(Stack *s);
#endif