#include <gtest/gtest.h>

int ans(int A[], int n, int key) {
    int L = 0, R = n - 1;
    while (L < R) {
        if (A[L] == key) {
            return L;
        } else if (A[R] == key) {
            return R;
        }
        L++;
        R--;
    }
    return -1;
}

TEST(Test, 1) {
    int A[] = {10,7,5,2,6,13,15};
    int key = 5;
    int expect = 2;
    int res = ans(A, 7, key);
    EXPECT_EQ(res, expect);
}

TEST(Test, 2) {
    int A[] = {10,7,5,2,6,13,15};
    int key = 8;
    int expect = -1;
    int res = ans(A, 7, key);
    EXPECT_EQ(res, expect);
}
