#include <gtest/gtest.h>
#include <utility>

void Sort(int A[], int n) {
    int L = 0, R = n - 1;

    while (true) {
        int i = L, j = R;
        int pivot = A[L];

        while (i < j) {
            while (i < j && A[j] >= pivot)
                j--;
            while (i < j && A[i] <= pivot)
                i++;
            if (i < j)
                std::swap(A[i], A[j]);
        }

        std::swap(A[0], A[i]);
        if (i == n / 2) return;
        if (i < n / 2) L = i + 1;
        else R = i - 1;
    }
}

int ans(int A[], int n) {
    Sort(A, n);
    return A[n / 2];
}

TEST(Test, 1) {
    int A[] = {-3,0,4,-2,3};
    int n = 5;
    int res = ans(A, n);
    EXPECT_EQ(res, 0);
}
