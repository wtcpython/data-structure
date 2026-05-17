#include <cstdio>
#include <gtest/gtest.h>

using namespace std;

typedef struct BiTNode {
    int data;
    struct BiTNode *lchild, *rchild;
} BiTNode, *BiTree;

void get_more_than_k(BiTree tree, int k) {
    if (tree == NULL) {
        return;
    }
    get_more_than_k(tree->rchild, k);
    if (tree->data >= k) {
        printf("%d ", tree->data);
    }
    get_more_than_k(tree->lchild, k);
}

TEST(Test, 1) {
    ::testing::internal::CaptureStdout();
    get_more_than_k(nullptr, 10);
    string output = ::testing::internal::GetCapturedStdout();

    EXPECT_EQ(output, "");
}

TEST(Test, NoNodeMeetsThreshold) {
    BiTNode n2{2, nullptr, nullptr};
    BiTNode n7{7, nullptr, nullptr};
    BiTNode n5{5, &n2, &n7};

    ::testing::internal::CaptureStdout();
    get_more_than_k(&n5, 10);
    string output = ::testing::internal::GetCapturedStdout();

    EXPECT_EQ(output, "");
}

TEST(Test, PartialNodesMeetThreshold) {
    BiTNode n2{2, nullptr, nullptr};
    BiTNode n7{7, nullptr, nullptr};
    BiTNode n12{12, nullptr, nullptr};
    BiTNode n20{20, nullptr, nullptr};
    BiTNode n5{5, &n2, &n7};
    BiTNode n15{15, &n12, &n20};
    BiTNode root{10, &n5, &n15};

    ::testing::internal::CaptureStdout();
    get_more_than_k(&root, 10);
    string output = ::testing::internal::GetCapturedStdout();

    EXPECT_EQ(output, "20 15 12 10 ");
}

TEST(Test, AllNodesMeetThreshold) {
    BiTNode n2{2, nullptr, nullptr};
    BiTNode n7{7, nullptr, nullptr};
    BiTNode n5{5, &n2, &n7};

    ::testing::internal::CaptureStdout();
    get_more_than_k(&n5, 1);
    string output = ::testing::internal::GetCapturedStdout();

    EXPECT_EQ(output, "7 5 2 ");
}

TEST(Test, EqualToThresholdIsIncluded) {
    BiTNode n3{3, nullptr, nullptr};
    BiTNode n5{5, nullptr, nullptr};
    BiTNode root{4, &n3, &n5};

    ::testing::internal::CaptureStdout();
    get_more_than_k(&root, 4);
    string output = ::testing::internal::GetCapturedStdout();

    EXPECT_EQ(output, "5 4 ");
}