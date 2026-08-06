#include <gtest/gtest.h>

int ans(int A[], int n) {
    int res = INT_MIN;
    int left = 0, right = 1;

    while (right < n) {
        int diff = A[left] - A[right];
        if (diff > res) {
            res = diff;
        }
        if (diff < 0) {
            left = right;
        }
        right++;
    }
    return res;
}

TEST(Test, 1) {
    int A[] = {2, 4, 1, 16, 7, 5, 11, 9};
    int n = 8;
    int res = ans(A, n);
    EXPECT_EQ(res, 11);
}
