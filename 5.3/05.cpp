#include <gtest/gtest.h>

using namespace std;

typedef struct BiTNode {
    int data;
    struct BiTNode *lchild, *rchild;
} BiTNode, *BiTree;

int dual_branch_count(BiTree root) {
    if (!root) {
        return 0;
    }

    int left = dual_branch_count(root->lchild);
    int right = dual_branch_count(root->rchild);
    return left + right + ((root->lchild && root->rchild) ? 1 : 0);
}

TEST(Test, 1) { EXPECT_EQ(dual_branch_count(nullptr), 0); }

TEST(Test, 2) {
    BiTNode root{1, nullptr, nullptr};

    EXPECT_EQ(dual_branch_count(&root), 0);
}

TEST(Test, 3) {
    BiTNode n2{2, nullptr, nullptr};
    BiTNode n3{3, nullptr, nullptr};
    BiTNode n1{1, &n2, &n3};

    EXPECT_EQ(dual_branch_count(&n1), 1);
}

TEST(Test, 4) {
    BiTNode n4{4, nullptr, nullptr};
    BiTNode n5{5, nullptr, nullptr};
    BiTNode n6{6, nullptr, nullptr};
    BiTNode n7{7, nullptr, nullptr};
    BiTNode n2{2, &n4, &n5};
    BiTNode n3{3, &n6, &n7};
    BiTNode n1{1, &n2, &n3};

    EXPECT_EQ(dual_branch_count(&n1), 3);
}

TEST(Test, 5) {
    BiTNode n5{5, nullptr, nullptr};
    BiTNode n6{6, nullptr, nullptr};
    BiTNode n4{4, &n5, nullptr};
    BiTNode n3{3, &n4, &n6};
    BiTNode n2{2, nullptr, nullptr};
    BiTNode n1{1, &n2, &n3};

    EXPECT_EQ(dual_branch_count(&n1), 2);
}