#include <gtest/gtest.h>

int ans(int A[], int n, int k) {
    int prefix[n + 1];
    for (int i = 1; i <= n; i++) {
        prefix[i] = A[i - 1] + prefix[i - 1];
    }

    int count = 0;
    for (int i = 0; i <= n; i++) {
        for (int j = i + 1; j <= n; j++) {
            if (prefix[j] - prefix[i] <= k) {
                count++;
            }
        }
    }

    return count;
}

TEST(Test, 1) {
    int A[] = {1,2,3,4,5};
    int n = 5;
    int k = 6;
    int res = ans(A, n, k);
    EXPECT_EQ(res, 8);
}
