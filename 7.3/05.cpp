#include <climits>
#include <gtest/gtest.h>

typedef struct BiTNode {
    int data;
    struct BiTNode *lchild, *rchild;
} BiTNode, *BiTree;

int num = INT_MIN;
bool judgeBST(BiTree tree) {
    if (tree == NULL) {
        return true;
    }
    bool left = judgeBST(tree->lchild);
    if (left && tree->data >= num) {
        num = tree->data;
    } else {
        return false;
    }
    return judgeBST(tree->rchild);
}

class JudgeBSTTest : public ::testing::Test {
  protected:
    void SetUp() override { num = INT_MIN; }
};

TEST_F(JudgeBSTTest, EmptyTree) { EXPECT_TRUE(judgeBST(nullptr)); }

TEST_F(JudgeBSTTest, SingleNodeTree) {
    BiTNode root{10, nullptr, nullptr};

    EXPECT_TRUE(judgeBST(&root));
}

TEST_F(JudgeBSTTest, ValidBST) {
    BiTNode n2{2, nullptr, nullptr};
    BiTNode n7{7, nullptr, nullptr};
    BiTNode n5{5, &n2, &n7};
    BiTNode n12{12, nullptr, nullptr};
    BiTNode n20{20, nullptr, nullptr};
    BiTNode n15{15, &n12, &n20};
    BiTNode root{10, &n5, &n15};

    EXPECT_TRUE(judgeBST(&root));
}

TEST_F(JudgeBSTTest, InvalidBSTLeftChildGreaterThanRoot) {
    BiTNode n12{12, nullptr, nullptr};
    BiTNode n5{5, nullptr, nullptr};
    BiTNode root{10, &n12, &n5};

    EXPECT_FALSE(judgeBST(&root));
}

TEST_F(JudgeBSTTest, InvalidBSTRightSubtreeContainsSmallerValue) {
    BiTNode n1{1, nullptr, nullptr};
    BiTNode n4{4, &n1, nullptr};
    BiTNode root{2, nullptr, &n4};

    EXPECT_FALSE(judgeBST(&root));
}

TEST_F(JudgeBSTTest, DuplicateValuesAllowedByCurrentRule) {
    BiTNode n5_left{5, nullptr, nullptr};
    BiTNode n5_right{5, nullptr, nullptr};
    BiTNode root{5, &n5_left, &n5_right};

    EXPECT_TRUE(judgeBST(&root));
}