#include <algorithm>
#include <array>
#include <gtest/gtest.h>

void InsertSort(int A[], int n) {
    for (int i = 1; i < n; i++) {
        if (A[i] < A[i - 1]) {
            int num = A[i];
            for (int j = i; j >= 0; j--) {
                if (A[j] < num) {
                    A[j + 1] = num;
                }
                A[j] = A[j - 1];
            }
        }
    }
}

TEST(Test, 1) {
    int a[] = {5, 4, 3, 2, 1};
    InsertSort(a, 5);
    EXPECT_TRUE(std::is_sorted(std::begin(a), std::end(a)));
}

TEST(Test, 2) {
    int a[] = {1, 2, 3, 4, 5};
    InsertSort(a, 5);
    EXPECT_TRUE(std::is_sorted(std::begin(a), std::end(a)));
}

TEST(Test, 3) {
    int a[] = {3, 1, 2, 3, 2, 1};
    InsertSort(a, 6);
    EXPECT_TRUE(std::is_sorted(std::begin(a), std::end(a)));
}

TEST(Test, 4) {
    int a[] = {0, -3, 7, -1, 5, -2};
    InsertSort(a, 6);
    EXPECT_TRUE(std::is_sorted(std::begin(a), std::end(a)));
}

TEST(Test, 5) {
    int a[] = {42};
    InsertSort(a, 1);
    EXPECT_EQ(a[0], 42);
}
