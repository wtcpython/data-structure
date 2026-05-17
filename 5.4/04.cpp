#include <cstddef>
#include <gtest/gtest.h>
typedef struct CSNode {
    int data;
    struct CSNode *first_child, *next_sibling;
} CSNode, *CSTree;

int get_child_count(CSTree root) {
    if (root == NULL) {
        return 0;
    }

    if (root->first_child == NULL) {
        return 1 + get_child_count(root->next_sibling);
    }

    return get_child_count(root->first_child) +
           get_child_count(root->next_sibling);
}

TEST(Test, EmptyTree) { EXPECT_EQ(get_child_count(nullptr), 0); }

TEST(Test, SingleNode) {
    CSNode n1{1, nullptr, nullptr};
    EXPECT_EQ(get_child_count(&n1), 1);
}

TEST(Test, RegularChildSiblingTree) {
    // Tree:
    // 1
    // |-2
    // | |-4
    // |-3
    CSNode n4{4, nullptr, nullptr};
    CSNode n3{3, nullptr, nullptr};
    CSNode n2{2, &n4, &n3};
    CSNode root{1, &n2, nullptr};
    EXPECT_EQ(get_child_count(&root), 2);
}

TEST(Test, SiblingChainFromRootPointer) {
    // Forest-like sibling chain from root pointer: 10 -> 11 -> 12
    CSNode f3{12, nullptr, nullptr};
    CSNode f2{11, nullptr, &f3};
    CSNode f1{10, nullptr, &f2};
    EXPECT_EQ(get_child_count(&f1), 3);
}

TEST(Test, MixedChildAndSiblingStructure) {
    // Mixed child/sibling structure
    // 20
    // |-21
    // | |-22
    // 23 (sibling of 20)
    CSNode m22{22, nullptr, nullptr};
    CSNode m21{21, &m22, nullptr};
    CSNode m23{23, nullptr, nullptr};
    CSNode m20{20, &m21, &m23};
    EXPECT_EQ(get_child_count(&m20), 2);
}