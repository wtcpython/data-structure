// 2018 统考真题

#include <gtest/gtest.h>
#include <stdio.h>

#define MaxSize 50

int minimum_number(int A[], int n) {
    int B[n + 1];
    for (int i = 1; i <= n; i++) {
        B[i] = 0;
    }

    for (int i = 0; i < n; i++) {
        int num = A[i];
        if (num > 0) {
            B[num]++;
        }
    }

    for (int i = 1; i <= n; i++) {
        if (B[i] == 0) {
            return i;
        }
    }
    return n + 1;
}

TEST(Test, 1) {
    int A[]{-5, 3, 2, 3};
    EXPECT_EQ(minimum_number(A, 4), 1);
}

TEST(Test, 2) {
    int A[]{1, 2, 3};
    EXPECT_EQ(minimum_number(A, 3), 4);
}