#include <algorithm>
#include <climits>
#include <cstdlib>
#include <gtest/gtest.h>

using namespace std;

typedef struct BiTNode {
    int data;
    struct BiTNode *lchild, *rchild;
} BiTNode, *BiTree;

int checkAVL(BiTree tree, int min_val, int max_val) {
    if (tree == NULL) {
        return 0;
    }
    if (tree->data <= min_val || tree->data >= max_val) {
        return -1;
    }
    int left = checkAVL(tree->lchild, min_val, tree->data);
    if (left == -1)
        return -1;
    int right = checkAVL(tree->rchild, tree->data, max_val);
    if (right == -1)
        return -1;
    if (abs(left - right) > 1) {
        return -1;
    }
    return 1 + max(left, right);
}

bool judgeAVL(BiTree tree) { return checkAVL(tree, INT_MIN, INT_MAX) != -1; }

TEST(Test, EmptyTree) { EXPECT_TRUE(judgeAVL(nullptr)); }

TEST(Test, PerfectThreeLevelTreeIsAVL) {
    BiTNode n4{4, nullptr, nullptr};
    BiTNode n6{6, nullptr, nullptr};
    BiTNode n12{12, nullptr, nullptr};
    BiTNode n14{14, nullptr, nullptr};
    BiTNode n5{5, &n4, &n6};
    BiTNode n13{13, &n12, &n14};
    BiTNode root{10, &n5, &n13};

    EXPECT_TRUE(judgeAVL(&root));
}

TEST(Test, NotBSTBecauseLeftChildGreaterThanRoot) {
    BiTNode n8{8, nullptr, nullptr};
    BiTNode n12{12, nullptr, nullptr};
    BiTNode n9{9, &n8, &n12};
    BiTNode n18{18, nullptr, nullptr};
    BiTNode n22{22, nullptr, nullptr};
    BiTNode n20{20, &n18, &n22};
    BiTNode root{10, &n9, &n20};

    EXPECT_FALSE(judgeAVL(&root));
}

TEST(Test, NotBSTBecauseRightChildSmallerThanRoot) {
    BiTNode n2{2, nullptr, nullptr};
    BiTNode n8{8, nullptr, nullptr};
    BiTNode n5{5, &n2, &n8};
    BiTNode n4{4, nullptr, nullptr};
    BiTNode n12{12, nullptr, nullptr};
    BiTNode n6{6, &n4, &n12};
    BiTNode root{10, &n5, &n6};

    EXPECT_FALSE(judgeAVL(&root));
}

TEST(Test, EqualHeightsButCrossSubtreeOrderViolation) {
    BiTNode n2{2, nullptr, nullptr};
    BiTNode n12{12, nullptr, nullptr};
    BiTNode n5{5, &n2, &n12};
    BiTNode n11{11, nullptr, nullptr};
    BiTNode n20{20, nullptr, nullptr};
    BiTNode n15{15, &n11, &n20};
    BiTNode root{10, &n5, &n15};

    EXPECT_FALSE(judgeAVL(&root));
}
