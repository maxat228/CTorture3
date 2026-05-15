#include <stdio.h>
#include <windows.h>
#include "src/parser/parser.h"


int main() {
    SetConsoleOutputCP(65001);
    // Тестовые выражения
    char* tests[] = {
        "a / 1",
        "a / 2",
        "a / 1 + b / 1",
        "(x + 2) / 1",
        "a / 1 * c",
        "a / (b / 1)"
    };
    int n = 6;

    for (int i = 0; i < n; i++) {
        printf("Исходное: %s\n", tests[i]);

        TreeNode* root = parseExpression(tests[i]);

        printf("Дерево: ");
        printTree(root);
        printf("\n");

        root = removeDivideByOne(root);

        printf("После:   ");
        printTree(root);
        printf("\n\n");
    }

    return 0;
}