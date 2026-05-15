#include <stdio.h>
#include <time.h>
#include "parser/parser.h"

double measure(char* expr) {
    clock_t start = clock();
    TreeNode* root = parseExpression(expr);
    root = removeDivideByOne(root);
    clock_t end = clock();
    return (double)(end - start) / CLOCKS_PER_SEC * 1000.0;
}

int main() {
    printf("Benchmark: RemoveDivideByOne\n");
    printf("CPU: AMD Ryzen 7 8840HS (8 cores, 3.30 GHz) | RAM: 16 GB\n\n");
    printf("%-55s %s\n", "Expression", "Time (ms)");

    char* tests[] = {
        "a / 1",
        "a / 2",
        "a / 1 + b / 1",
        "a / 1 + b / 1 + c / 1",
        "a / 1 + b / 1 + c / 1 + d / 1 + e / 1",
        "(a + b) / 1 * (c / 1)",
        "a / 1 / 1",
        "(a / 1) / (b / 1)",
        "((a / 1) + (b / 1)) * ((c / 1) - (d / 1))",
        "a / 1 + b / 1 + c / 1 + d / 1 + e / 1 + f / 1 + g / 1 + h / 1",
        "a / (b / 1)",
        "((a / 1) + (b / 1) + (c / 1)) * ((d / 1) / (e / 1) - (f / 1))",
"a / 1 + b / 1 + c / 1 + d / 1 + e / 1 + f / 1 + g / 1 + h / 1 + i / 1 + j / 1 + k / 1 + l / 1 + m / 1 + n / 1 + o / 1 + p / 1",
    };
    int n = 13;
    for (int i = 0; i < n; i++) {
        double t = 0;
        for (int j = 0; j < 10000; j++) t += measure(tests[i]);
        printf("%-55s %.4f ms\n", tests[i], t / 10000.0);
    }
    return 0;
}