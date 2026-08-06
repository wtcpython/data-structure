#include <cstdlib>
#include <gtest/gtest.h>
#include <queue>

using namespace std;

typedef struct BiTNode {
    int data;
    struct BiTNode *lchild, *rchild;
} BiTNode, *BiTree;

void remove_node(BiTree root) {
    if (root) {
        remove_node(root->lchild);
        remove_node(root->rchild);
        free(root);
    }
}

void delete_x(BiTree root, int x) {
    queue<BiTNode *> q;

    q.push(root);

    while (!q.empty()) {
        BiTNode *node = q.front();
        q.pop();

        if (node) {
            if (node->data == x) {
                remove_node(node);
            } else {
                q.push(node->lchild);
                q.push(node->rchild);
            }
        }
    }
}

TEST(Test, EmptyTree) {
    BiTree root = nullptr;
    delete_x(root, 5);
    EXPECT_EQ(root, nullptr);
}

TEST(Test, SingleNodeTree) {
    BiTNode n1{1, nullptr, nullptr};
    delete_x(&n1, 2);
    EXPECT_EQ(n1.data, 1);
    EXPECT_EQ(n1.lchild, nullptr);
    EXPECT_EQ(n1.rchild, nullptr);
}

TEST(Test, DeleteNonExistentValue) {
    BiTNode n2{2, nullptr, nullptr};
    BiTNode n3{3, nullptr, nullptr};
    BiTNode n1{1, &n2, &n3};

    delete_x(&n1, 99);
    EXPECT_EQ(n1.lchild, &n2);
    EXPECT_EQ(n1.rchild, &n3);
    EXPECT_EQ(n1.lchild->data, 2);
    EXPECT_EQ(n1.rchild->data, 3);
}

TEST(Test, TreeWithMultipleNodes) {
    BiTNode n4{4, nullptr, nullptr};
    BiTNode n5{5, nullptr, nullptr};
    BiTNode n2{2, &n4, &n5};
    BiTNode n3{3, nullptr, nullptr};
    BiTNode n1{1, &n2, &n3};

    delete_x(&n1, 99);
    EXPECT_EQ(n1.data, 1);
    EXPECT_EQ(n1.lchild, &n2);
    EXPECT_EQ(n1.rchild, &n3);
}

TEST(Test, LeftSkewedTree) {
    BiTNode n4{4, nullptr, nullptr};
    BiTNode n3{3, &n4, nullptr};
    BiTNode n2{2, &n3, nullptr};
    BiTNode n1{1, &n2, nullptr};

    delete_x(&n1, 99);
    EXPECT_EQ(n1.lchild, &n2);
    EXPECT_EQ(n1.lchild->lchild, &n3);
}
