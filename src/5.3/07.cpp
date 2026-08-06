#include <gtest/gtest.h>
#include <stack>

using namespace std;

typedef struct BiTNode {
    int data;
    struct BiTNode *lchild, *rchild;
} BiTNode, *BiTree;

int get_data(BiTree root, int k) {
    stack<BiTNode *> s;

    s.push(root);

    while (!s.empty()) {
        BiTNode *node = s.top();
        k--;
        if (k == 0) {
            return node->data;
        }
        s.pop();
        if (node->rchild) {
            s.push(node->rchild);
        }
        if (node->lchild) {
            s.push(node->lchild);
        }
    }
    return -1;
}

TEST(Test, SingleNodeTree) {
    BiTNode root{42, nullptr, nullptr};

    EXPECT_EQ(get_data(&root, 1), 42);
}

TEST(Test, PreorderSequence) {
    BiTNode n4{4, nullptr, nullptr};
    BiTNode n5{5, nullptr, nullptr};
    BiTNode n6{6, nullptr, nullptr};
    BiTNode n2{2, &n4, &n5};
    BiTNode n3{3, nullptr, &n6};
    BiTNode n1{1, &n2, &n3};

    EXPECT_EQ(get_data(&n1, 1), 1);
    EXPECT_EQ(get_data(&n1, 2), 2);
    EXPECT_EQ(get_data(&n1, 3), 4);
    EXPECT_EQ(get_data(&n1, 4), 5);
    EXPECT_EQ(get_data(&n1, 5), 3);
    EXPECT_EQ(get_data(&n1, 6), 6);
}

TEST(Test, KExceedsNodeCount) {
    BiTNode n2{2, nullptr, nullptr};
    BiTNode n3{3, nullptr, nullptr};
    BiTNode n1{1, &n2, &n3};

    EXPECT_EQ(get_data(&n1, 4), -1);
}

TEST(Test, NonPositiveK) {
    BiTNode n2{2, nullptr, nullptr};
    BiTNode n1{1, &n2, nullptr};

    EXPECT_EQ(get_data(&n1, 0), -1);
    EXPECT_EQ(get_data(&n1, -3), -1);
}
