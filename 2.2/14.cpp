// 2020 统考真题

#include <algorithm>
#include <climits>
#include <cstdlib>
#include <gtest/gtest.h>
#include <stdio.h>

#define MaxSize 50

int triplet(int A[], int B[], int C[], int a, int b, int c) {
    int ia = 0, ib = 0, ic = 0;
    int distance = INT_MAX;
    while (ia < a && ib < b && ic < c) {
        int a_num = A[ia];
        int b_num = B[ib];
        int c_num = C[ic];
        int d = abs(a_num - b_num) + abs(a_num - c_num) + abs(b_num - c_num);
        if (d < distance) {
            distance = d;
        }
        int min_num = std::min(a_num, std::min(b_num, c_num));
        if (a_num == min_num)
            ia++;
        if (b_num == min_num)
            ib++;
        if (c_num == min_num)
            ic++;
    }
    return distance;
}

TEST(Test, 1) {
    int A[]{-1, 0, 9};
    int B[]{-25, -10, 10, 11};
    int C[]{2, 9, 17, 30, 41};
    EXPECT_EQ(triplet(A, B, C, 3, 4, 5), 2);
}
