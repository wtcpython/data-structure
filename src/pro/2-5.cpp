#include <gtest/gtest.h>
#include <utility>

void ans(int A[], int n, int k) {
    int i = 0, j = n - 1;
    int pivot = k;

    while (i < j) {
        while (i < j && A[j] <= pivot)
            j--;
        while (i < j && A[i] >= pivot)
            i++;
        if (i < j)
            std::swap(A[i], A[j]);
    }
}

TEST(Test, 1) {
    int A[] = {4, 5, 9, 3, 7, 10, 1};
    int n = 7;
    int k = 6;
    int B[] = {10, 7, 9, 3, 5, 4, 1};
    ans(A, n, k);
    for (int i = 0; i < n; i++) {
        EXPECT_EQ(A[i], B[i]);
    }
}
