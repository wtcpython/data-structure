#include <gtest/gtest.h>

int ans(int A[], int n, int k) {
    int count[k];
    for (int i = 0; i < k; i++) {
        count[i] = 0;
    }

    for (int i = 0; i < n; i++) {
        if (count[k - A[i]] > 0) {
            return 1;
        }
        count[A[i]]++;
    }
    return 0;
}

TEST(Test, 1) {
    int A[] = {1,2,3,7,8,11,15};
    int n = 7;
    int k = 18;
    int res = ans(A, n, k);
    EXPECT_EQ(res, 1);
}
