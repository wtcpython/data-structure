// https://www.csgraduates.com/study_methods/408quiz/2013/#41
#include <gtest/gtest.h>

int ans(int A[], int n) {
    int x = A[0], m = 1;
    for (int i = 1; i < n; i++) {
        if (A[i] == x) {
            m++;
        } else {
            if (--m == 0) {
                x = A[i];
                m = 1;
            }
        }
    }
    m = 0;
    for (int i = 0; i < n; i++) {
        if (A[i] == x) {
            m++;
        }
    }
    return m > n / 2 ? x : -1;
}


TEST(TestSuite, TestCase) {
    int A[] = {0,5,5,3,5,7,5,5};
    int n = 8;
    int res = ans(A, n);
    EXPECT_EQ(res, 5);
}
