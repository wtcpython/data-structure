#include <gtest/gtest.h>

using namespace std;

typedef struct BiTNode {
    int data;
    struct BiTNode *lchild, *rchild;
} BiTNode, *BiTree;

void get_min_max(BiTree tree, int &min_data, int &max_data) {
    BiTNode *p = tree;
    BiTNode *q = tree;
    while (p != NULL) {
        min_data = p->data;
        p = p->lchild;
    }

    while (q != NULL) {
        max_data = q->data;
        q = q->rchild;
    }
}

TEST(Test, EmptyTreeKeepsSentinelValues) {
    int min_data = -1;
    int max_data = -1;

    get_min_max(nullptr, min_data, max_data);

    EXPECT_EQ(min_data, -1);
    EXPECT_EQ(max_data, -1);
}

TEST(Test, SingleNodeTreeComputesMinMax) {
    BiTNode root{42, nullptr, nullptr};
    int min_data = 0;
    int max_data = 0;

    get_min_max(&root, min_data, max_data);

    EXPECT_EQ(min_data, 42);
    EXPECT_EQ(max_data, 42);
}

TEST(Test, BalancedBSTComputesMinMax) {
    BiTNode n2{2, nullptr, nullptr};
    BiTNode n7{7, nullptr, nullptr};
    BiTNode n12{12, nullptr, nullptr};
    BiTNode n20{20, nullptr, nullptr};
    BiTNode n5{5, &n2, &n7};
    BiTNode n15{15, &n12, &n20};
    BiTNode root{10, &n5, &n15};
    int min_data = 0;
    int max_data = 0;

    get_min_max(&root, min_data, max_data);

    EXPECT_EQ(min_data, 2);
    EXPECT_EQ(max_data, 20);
}

TEST(Test, LeftSkewedBSTComputesMinMax) {
    BiTNode n1{1, nullptr, nullptr};
    BiTNode n3{3, &n1, nullptr};
    BiTNode n5{5, &n3, nullptr};
    int min_data = 0;
    int max_data = 0;

    get_min_max(&n5, min_data, max_data);

    EXPECT_EQ(min_data, 1);
    EXPECT_EQ(max_data, 5);
}
