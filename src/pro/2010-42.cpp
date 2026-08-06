// https://www.csgraduates.com/study_methods/408quiz/2010/#42
#include <gtest/gtest.h>

void Reverse(int A[], int L, int R) {
    int mid = (R - L) / 2;
    for (int i = 0; i <= mid; i ++) {
        std::swap(A[L + i], A[R - i]);
    }
}

void ans(int A[], int n, int p) {
    Reverse(A, 0, n - 1);
    Reverse(A, 0, p);
    Reverse(A, p + 1, n - 1);
}

TEST(TestSuite, TestCase) {
    int A[] = {1,2,3,4,5,6,7};
    int n = 7;
    int p = 3;
    int B[] = {4,5,6,7,1,2,3};
    ans(A, n, p);
    for (std::size_t i = 0; i < n; ++i) {
        EXPECT_EQ(A[i], B[i]) << "index: " << i;
    }
}