#include <cstdio>
#include <gtest/gtest.h>

using namespace std;

typedef struct BiTNode {
    int data;
    struct BiTNode *lchild, *rchild;
} BiTNode, *BiTree;

int get_ancetors(BiTree root, int x) {
    if (root == NULL) {
        return 0;
    }

    if (root->data == x) {
        return 1;
    }

    if (get_ancetors(root->lchild, x) || get_ancetors(root->rchild, x)) {
        printf("%d ", root->data);
        return 1;
    }

    return 0;
}

TEST(Test, MainCase) {
    BiTNode n4{4, NULL, NULL};
    BiTNode n5{5, NULL, NULL};
    BiTNode n2{2, &n4, &n5};
    BiTNode n3{3, NULL, NULL};
    BiTNode n1{1, &n2, &n3};

    testing::internal::CaptureStdout();
    int ret = get_ancetors(&n1, 5);
    string output = testing::internal::GetCapturedStdout();

    EXPECT_EQ(ret, 1);
    EXPECT_EQ(output, "2 1 ");
}

TEST(Test, EmptyTree) {
    testing::internal::CaptureStdout();
    int ret = get_ancetors(NULL, 5);
    string output = testing::internal::GetCapturedStdout();

    EXPECT_EQ(ret, 0);
    EXPECT_EQ(output, "");
}

TEST(Test, TargetIsRoot) {
    BiTNode n1{1, NULL, NULL};

    testing::internal::CaptureStdout();
    int ret = get_ancetors(&n1, 1);
    string output = testing::internal::GetCapturedStdout();

    EXPECT_EQ(ret, 1);
    EXPECT_EQ(output, "");
}

TEST(Test, ValueNotFound) {
    BiTNode n4{4, NULL, NULL};
    BiTNode n5{5, NULL, NULL};
    BiTNode n2{2, &n4, &n5};
    BiTNode n3{3, NULL, NULL};
    BiTNode n1{1, &n2, &n3};

    testing::internal::CaptureStdout();
    int ret = get_ancetors(&n1, 99);
    string output = testing::internal::GetCapturedStdout();

    EXPECT_EQ(ret, 0);
    EXPECT_EQ(output, "");
}

TEST(Test, RightSubtreeNode) {
    BiTNode n4{4, NULL, NULL};
    BiTNode n5{5, NULL, NULL};
    BiTNode n2{2, &n4, &n5};
    BiTNode n3{3, NULL, NULL};
    BiTNode n1{1, &n2, &n3};

    testing::internal::CaptureStdout();
    int ret = get_ancetors(&n1, 3);
    string output = testing::internal::GetCapturedStdout();

    EXPECT_EQ(ret, 1);
    EXPECT_EQ(output, "1 ");
}