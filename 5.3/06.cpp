#include <gtest/gtest.h>
#include <queue>

using namespace std;

typedef struct BiTNode {
    int data;
    struct BiTNode *lchild, *rchild;
} BiTNode, *BiTree;

void switch_left_right(BiTree root) {
    queue<BiTNode *> q;

    if (!root) {
        return;
    }

    q.push(root);

    while (!q.empty()) {
        int count = q.size();

        for (int i = 0; i < count; i++) {
            BiTNode *node = q.front();
            q.pop();

            if (node) {
                q.push(node->lchild);
                q.push(node->rchild);
                swap(node->lchild, node->rchild);
            }
        }
    }
}

TEST(Test, 1) {
    BiTree root = nullptr;

    switch_left_right(root);

    EXPECT_EQ(root, nullptr);
}

TEST(Test, 2) {
    BiTNode root{1, nullptr, nullptr};

    switch_left_right(&root);

    EXPECT_EQ(root.data, 1);
    EXPECT_EQ(root.lchild, nullptr);
    EXPECT_EQ(root.rchild, nullptr);
}

TEST(Test, 3) {
    BiTNode n2{2, nullptr, nullptr};
    BiTNode n3{3, nullptr, nullptr};
    BiTNode n1{1, &n2, &n3};

    switch_left_right(&n1);

    EXPECT_EQ(n1.lchild, &n3);
    EXPECT_EQ(n1.rchild, &n2);
    EXPECT_EQ(n1.lchild->data, 3);
    EXPECT_EQ(n1.rchild->data, 2);
}

TEST(Test, 4) {
    BiTNode n4{4, nullptr, nullptr};
    BiTNode n5{5, nullptr, nullptr};
    BiTNode n2{2, &n4, nullptr};
    BiTNode n3{3, nullptr, &n5};
    BiTNode n1{1, &n2, &n3};

    switch_left_right(&n1);

    EXPECT_EQ(n1.lchild, &n3);
    EXPECT_EQ(n1.rchild, &n2);
    EXPECT_EQ(n3.lchild, &n5);
    EXPECT_EQ(n3.rchild, nullptr);
    EXPECT_EQ(n2.lchild, nullptr);
    EXPECT_EQ(n2.rchild, &n4);
}
