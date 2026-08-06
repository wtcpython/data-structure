#include <gtest/gtest.h>

int B_Search(int A[], int L, int R, int x) {
    int mid;
    while (L < R) {
        mid = (L + R) / 2;
         if (A[mid] < x) {
            L = mid + 1;
        } else {
            R = mid;
        }
    }
    return L;
}

int countOccurrences(int A[], int n, int x) {
    int a = B_Search(A, 0, n - 1, x);
    int b = B_Search(A, 0, n - 1, x + 1);
    if (A[a] == x && A[b] == x + 1) {
        return b - a;
    }
    return -1;
}

TEST(Test, 1) {
    int A[] = {1,2,3,3,3,3,4,5,6};
    int n = 9;
    int res = countOccurrences(A, n, 3);
    EXPECT_EQ(res, 4);
}
