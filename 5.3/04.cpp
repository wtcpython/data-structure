#include <gtest/gtest.h>
#include <queue>

using namespace std;

typedef struct BiTNode {
    int data;
    struct BiTNode *lchild, *rchild;
} BiTNode, *BiTree;

bool complete_binary_tree(BiTree root) {
    queue<BiTNode *> q;

    if (!root) {
        return true;
    }
    q.push(root);

    while (!q.empty()) {
        BiTNode *node = q.front();
        q.pop();

        if (node) {
            q.push(node->lchild);
            q.push(node->rchild);
        } else {
            while (!q.empty()) {
                node = q.front();
                q.pop();
                if (node) {
                    return false;
                }
            }
        }
    }
    return true;
}

TEST(Test, EmptyTree) { EXPECT_TRUE(complete_binary_tree(nullptr)); }

TEST(Test, PerfectTree) {
    BiTNode n4{4, nullptr, nullptr};
    BiTNode n5{5, nullptr, nullptr};
    BiTNode n6{6, nullptr, nullptr};
    BiTNode n7{7, nullptr, nullptr};
    BiTNode n2{2, &n4, &n5};
    BiTNode n3{3, &n6, &n7};
    BiTNode n1{1, &n2, &n3};

    EXPECT_TRUE(complete_binary_tree(&n1));
}

TEST(Test, LastLevelLeftAligned) {
    BiTNode n4{4, nullptr, nullptr};
    BiTNode n5{5, nullptr, nullptr};
    BiTNode n2{2, &n4, &n5};
    BiTNode n3{3, nullptr, nullptr};
    BiTNode n1{1, &n2, &n3};

    EXPECT_TRUE(complete_binary_tree(&n1));
}

TEST(Test, RightChildWithoutLeftChild) {
    BiTNode n3{3, nullptr, nullptr};
    BiTNode n1{1, nullptr, &n3};

    EXPECT_FALSE(complete_binary_tree(&n1));
}

TEST(Test, NonNullAfterNullInLevelOrder) {
    BiTNode n4{4, nullptr, nullptr};
    BiTNode n2{2, nullptr, nullptr};
    BiTNode n3{3, &n4, nullptr};
    BiTNode n1{1, &n2, &n3};

    EXPECT_FALSE(complete_binary_tree(&n1));
}
