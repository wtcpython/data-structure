#include <gtest/gtest.h>

void ans(int A[], int B[], int n, int C[]) {
    int i = 0, j = 0, k = 0;
    while (i < n || j < n) {
        if (A[i] == B[j]) {
            C[k++] = A[i];
            i++;
            j++;
        } else if (A[i] > B[j]) {
            j++;
        } else {
            i++;
        }
    }
}

TEST(Test, 1) {
    int A[] = {1,2,3,4,5,6};
    int B[] = {2,3,5,6,7,8};
    int C[6] = {0};
    int D[] = {2,3,5,6};
    ans(A, B, 6, C);
    for (int i = 0; i < 4; i++) {
        EXPECT_EQ(C[i], D[i]);
    }
}
