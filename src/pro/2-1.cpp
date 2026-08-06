#include <gtest/gtest.h>

int B_Search(int A[], int L, int R, int x) {
    int mid;
    while (L <= R) {
        mid = (L + R) / 2;
        if (A[mid] == x)
            return mid;
        else if (A[mid] < x)
            L = mid + 1;
        else
            R = mid - 1;
    }

    return -1;
}

int ans(int A[], int n, int x)
{
    int res = B_Search(A, 0, n - 1, x);
    return res;
}

TEST(Test, 1)
{
    int A[] = {1,2,3,7,8,11,15};
    int n = 7;
    int x = 8;
    int res = ans(A, n, x);
    EXPECT_EQ(res, 4);
}
