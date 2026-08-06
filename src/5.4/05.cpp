#include <cstddef>
#include <gtest/gtest.h>

using namespace std;

typedef struct CSNode {
    int data;
    struct CSNode *first_child, *next_sibling;
} CSNode, *CSTree;

int get_height(CSTree root) {
    if (root == NULL) {
        return 0;
    }

    return max(1 + get_height(root->first_child),
               get_height(root->next_sibling));
}

TEST(Test, 1) { EXPECT_EQ(get_height(nullptr), 0); }

TEST(Test, SingleNodeTree) {
    CSNode root{1, nullptr, nullptr};
    EXPECT_EQ(get_height(&root), 1);
}

TEST(Test, LinearChildChain) {
    // 1 -> 2 -> 3 -> 4 (all via first_child)
    CSNode n4{4, nullptr, nullptr};
    CSNode n3{3, &n4, nullptr};
    CSNode n2{2, &n3, nullptr};
    CSNode n1{1, &n2, nullptr};
    EXPECT_EQ(get_height(&n1), 4);
}

TEST(Test, RootWithTwoChildren) {
    // 1
    // |-2
    // |-3
    CSNode n3{3, nullptr, nullptr};
    CSNode n2{2, nullptr, &n3};
    CSNode root{1, &n2, nullptr};
    EXPECT_EQ(get_height(&root), 2);
}

TEST(Test, UnevenSubtrees) {
    // 1
    // |-2
    // | |-4
    // |-3
    CSNode n4{4, nullptr, nullptr};
    CSNode n3{3, nullptr, nullptr};
    CSNode n2{2, &n4, &n3};
    CSNode root{1, &n2, nullptr};
    EXPECT_EQ(get_height(&root), 3);
}