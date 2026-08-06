#include <cstdlib>
#include <gtest/gtest.h>

typedef struct node {
    int data;
    struct node *lchild, *rchild;
} BTNode;

BTNode *CreateBT(int A[], int n, int i) {
    BTNode *node = (BTNode *)malloc(sizeof(BTNode));
    node->data = A[i];
    node->lchild = nullptr;
    node->rchild = nullptr;

    // 左分支够了
    if (i * 2 + 1 < n) {
        node->lchild = CreateBT(A, n, i * 2 + 1);
    }
    if ((i + 1) * 2 < n) {
        node->rchild = CreateBT(A, n, (i + 1) * 2);
    }
    return node;
}

BTNode *ans(int A[], int n) {
    BTNode *head = CreateBT(A, n, 0);
    return head;
}

void CheckBTNode(BTNode *node, int expected[], int n, int i) {
    if (i >= n) {
        EXPECT_EQ(node, nullptr);
        return;
    }
    ASSERT_NE(node, nullptr);
    EXPECT_EQ(node->data, expected[i]);

    int leftIdx = 2 * i + 1;
    int rightIdx = 2 * i + 2;
    if (leftIdx < n) {
        CheckBTNode(node->lchild, expected, n, leftIdx);
    } else {
        EXPECT_EQ(node->lchild, nullptr);
    }
    if (rightIdx < n) {
        CheckBTNode(node->rchild, expected, n, rightIdx);
    } else {
        EXPECT_EQ(node->rchild, nullptr);
    }
}

TEST(TestSuite, TestCase) {
    int A[] = {1, 2, 3, 4, 5, 6, 7};
    int n = 7;
    BTNode *head = ans(A, n);
    CheckBTNode(head, A, n, 0);
}