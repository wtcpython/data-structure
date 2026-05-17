#include <algorithm>
#include <gtest/gtest.h>
#include <queue>

using namespace std;

typedef struct BiTNode {
    int data;
    struct BiTNode *lchild, *rchild;
} BiTNode, *BiTree;

int width(BiTree root) {
    if (!root) {
        return 0;
    }

    int width = 0;
    queue<BiTNode *> q;

    q.push(root);

    while (!q.empty()) {
        int size = q.size();
        width = max(width, size);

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
    }

    return width;
}

TEST(Test, EmptyTree) { EXPECT_EQ(width(nullptr), 0); }

TEST(Test, SingleNodeTree) {
    BiTNode n1{1, nullptr, nullptr};

    EXPECT_EQ(width(&n1), 1);
}

TEST(Test, PerfectThreeLevelTree) {
    BiTNode n4{4, nullptr, nullptr};
    BiTNode n5{5, nullptr, nullptr};
    BiTNode n6{6, nullptr, nullptr};
    BiTNode n7{7, nullptr, nullptr};
    BiTNode n2{2, &n4, &n5};
    BiTNode n3{3, &n6, &n7};
    BiTNode n1{1, &n2, &n3};

    EXPECT_EQ(width(&n1), 4);
}

TEST(Test, LeftSkewedTree) {
    BiTNode n4{4, nullptr, nullptr};
    BiTNode n3{3, &n4, nullptr};
    BiTNode n2{2, &n3, nullptr};
    BiTNode n1{1, &n2, nullptr};

    EXPECT_EQ(width(&n1), 1);
}

TEST(Test, IncompleteTreeMaxOnThirdLevel) {
    BiTNode n4{4, nullptr, nullptr};
    BiTNode n5{5, nullptr, nullptr};
    BiTNode n6{6, nullptr, nullptr};
    BiTNode n2{2, &n4, &n5};
    BiTNode n3{3, &n6, nullptr};
    BiTNode n1{1, &n2, &n3};

    EXPECT_EQ(width(&n1), 3);
}
