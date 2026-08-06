#include <gtest/gtest.h>
#include <queue>

using namespace std;

typedef struct BiTNode {
    int data;
    struct BiTNode *lchild, *rchild;
} BiTNode, *BiTree;

int height(BiTree root) {
    queue<BiTNode *> q;
    int res = 0;

    if (root) {
        q.push(root);
    }

    while (!q.empty()) {
        int size = q.size();

        for (int i = 0; i < size; i++) {
            BiTNode *node = q.front();
            q.pop();

            if (node->lchild) {
                q.push(node->lchild);
            }
            if (node->rchild) {
                q.push(node->rchild);
            }
        }
        res += 1;
    }
    return res;
}

TEST(Test, EmptyTree) { EXPECT_EQ(height(nullptr), 0); }

TEST(Test, SingleNodeTree) {
    BiTNode root{1, nullptr, nullptr};

    EXPECT_EQ(height(&root), 1);
}

TEST(Test, ThreeLevelTree) {
    BiTNode n4{4, nullptr, nullptr};
    BiTNode n5{5, nullptr, nullptr};
    BiTNode n2{2, &n4, &n5};
    BiTNode n3{3, nullptr, nullptr};
    BiTNode n1{1, &n2, &n3};

    EXPECT_EQ(height(&n1), 3);
}

TEST(Test, LeftSkewedTree) {
    BiTNode n4{4, nullptr, nullptr};
    BiTNode n3{3, &n4, nullptr};
    BiTNode n2{2, &n3, nullptr};
    BiTNode n1{1, &n2, nullptr};

    EXPECT_EQ(height(&n1), 4);
}