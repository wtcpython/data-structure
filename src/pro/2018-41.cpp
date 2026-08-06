// https://www.csgraduates.com/study_methods/408quiz/2018/#41
#include <gtest/gtest.h>

int ans(int A[], int n) {
    int arr[n + 2];
    for (int i = 0; i < n + 2; i++) {
        arr[i] = 0;
    }

    for (int i = 0; i < n; i++) {
        if (A[i] > 0) {
            arr[A[i]]++;
        }
    }

    for (int i = 1; i < n + 2; i++) {
        if (arr[i] == 0) {
            return i;
        }
    }
    return -1;
}

TEST(TestSuite, TestCase) {
    int A[] = {-5, 3, 2, 3};
    int res = ans(A, 4);
    EXPECT_EQ(res, 1);
}

TEST(TestSuite, TestCase2) {
    int A[] = {1, 2, 3};
    int res = ans(A, 3);
    EXPECT_EQ(res, 4);
}
