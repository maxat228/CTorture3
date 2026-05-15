#include <stdio.h>
#include "src/parser/parser.h"

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Usage: cli \"expression\"\n");
        return 1;
    }

    TreeNode* root = parseExpression(argv[1]);
    printf("Source: %s\n", argv[1]);
    printf("Tree:   ");
    printTree(root);
    printf("\n");

    root = removeDivideByOne(root);
    printf("After:  ");
    printTree(root);
    printf("\n");

    return 0;
}