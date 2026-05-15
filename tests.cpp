#include <gtest/gtest.h>

extern "C" {
#include "src/parser/parser.h"
#include "src/structures.h"
}

TEST(RemoveDivideByOneTest, SimpleDivision) {
    TreeNode* root = parseExpression("a / 1");
    root = removeDivideByOne(root);
    EXPECT_EQ(root->operation, '\0');
    EXPECT_STREQ(root->operand, "a");
}

TEST(RemoveDivideByOneTest, NoChange) {
    TreeNode* root = parseExpression("a / 2");
    root = removeDivideByOne(root);
    EXPECT_EQ(root->operation, '/');
}

TEST(RemoveDivideByOneTest, MultipleDivisions) {
    TreeNode* root = parseExpression("a / 1 + b / 1");
    root = removeDivideByOne(root);
    EXPECT_EQ(root->operation, '+');
    EXPECT_EQ(root->left->operation, '\0');
    EXPECT_STREQ(root->left->operand, "a");
    EXPECT_EQ(root->right->operation, '\0');
    EXPECT_STREQ(root->right->operand, "b");
}

TEST(RemoveDivideByOneTest, Parentheses) {
    TreeNode* root = parseExpression("(x + 2) / 1");
    root = removeDivideByOne(root);
    EXPECT_EQ(root->operation, '+');
}

TEST(RemoveDivideByOneTest, NestedDivision) {
    TreeNode* root = parseExpression("a / (b / 1)");
    root = removeDivideByOne(root);
    EXPECT_EQ(root->operation, '/');
    EXPECT_STREQ(root->right->operand, "b");
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}