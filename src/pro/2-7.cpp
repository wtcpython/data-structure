#include <algorithm>
#include <gtest/gtest.h>

int ans(int A[], int n, int B[], int m) {
    int d = INT_MAX;
    int i = 0, j = 0;
    while (i < n && j < m) {
        d = std::min(d, abs(A[i] - B[j]));
        if (A[i] < B[j]) i++;
        else j++;
    }

    return d;
}

TEST(Test, 1) {
    int A[] = {-16,-8,5,8,13};
    int n = 5;
    int B[] = {-2,0,2,6,10};
    int m = 5;
    int res = ans(A, n, B, m);
    EXPECT_EQ(res, 1);
}
