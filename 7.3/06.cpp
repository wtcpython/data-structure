#include <gtest/gtest.h>

typedef struct BiTNode {
    int data;
    struct BiTNode *lchild, *rchild;
} BiTNode, *BiTree;

int getLevel(BiTree tree, int value) {
    int level = 0;
    BiTNode *node = tree;
    if (tree != NULL) {
        level++;
        while (node->data != value) {
            if (node->data > value) {
                node = node->lchild;
            } else {
                node = node->rchild;
            }
            level++;
        }
    }
    return level;
}

TEST(Test, EmptyTree) { EXPECT_EQ(getLevel(nullptr, 10), 0); }

TEST(Test, RootNodeLevelIsOne) {
    BiTNode root{10, nullptr, nullptr};

    EXPECT_EQ(getLevel(&root, 10), 1);
}

TEST(Test, LeftSubtreeLevel) {
    BiTNode n3{3, nullptr, nullptr};
    BiTNode n7{7, nullptr, nullptr};
    BiTNode n5{5, &n3, &n7};
    BiTNode n15{15, nullptr, nullptr};
    BiTNode root{10, &n5, &n15};

    EXPECT_EQ(getLevel(&root, 3), 3);
    EXPECT_EQ(getLevel(&root, 7), 3);
}

TEST(Test, RightSubtreeLevel) {
    BiTNode n12{12, nullptr, nullptr};
    BiTNode n20{20, nullptr, nullptr};
    BiTNode n15{15, &n12, &n20};
    BiTNode n5{5, nullptr, nullptr};
    BiTNode root{10, &n5, &n15};

    EXPECT_EQ(getLevel(&root, 12), 3);
    EXPECT_EQ(getLevel(&root, 20), 3);
}

TEST(Test, DeeperNodeLevel) {
    BiTNode n1{1, nullptr, nullptr};
    BiTNode n4{4, nullptr, nullptr};
    BiTNode n3{3, &n1, &n4};
    BiTNode n8{8, nullptr, nullptr};
    BiTNode n6{6, &n3, &n8};
    BiTNode root{10, &n6, nullptr};

    EXPECT_EQ(getLevel(&root, 1), 4);
}