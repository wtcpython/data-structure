// 2025 统考真题

#include <cstdlib>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <stdio.h>

#define MaxSize 50

void calMulMax(int A[], int res[], int n) {
    int max_num = 0;
    int min_num = 0;
    for (int i = 0; i < n; i ++) {
        if (A[i] > max_num) {
            max_num = A[i];
        } else if (A[i] < min_num) {
            min_num = A[i];
        }
    }

    for (int i = 0; i < n; i ++) {
        if (A[i] > 0) {
            res[i] = A[i] * max_num;
        } else {
            res[i] = A[i] * min_num;
        }
    }
}

TEST(Test, 1) {
    int A[]{1, 4, -9, 6};
    int n = 4;
    int res[4] = {0};

    calMulMax(A, res, n);

    int expected[] = {6, 24, 81, 36};

    EXPECT_THAT(res, testing::ElementsAreArray(expected));
}
