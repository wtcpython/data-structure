#include <algorithm>
#include <gtest/gtest.h>

void ShellSort(int A[], int n) {
    int d, i, j;
    for (int d = n / 2; d >= 1; d /= 2) {
        for (int i = 1 + d; i <= n; i++) {
            if (A[i] < A[i - d]) {
                A[0] = A[i];
                for (int j = i - d; j > 0 && A[0] < A[j]; j -= d) {
                    A[j + d] = A[j];
                }
                A[j + d] = A[0];
            }
        }
    }
}

TEST(Test, AlreadySortedWithSentinel) {
    int a[] = {0, 1, 2, 3, 4, 5};
    ShellSort(a, 5);
    EXPECT_TRUE(std::is_sorted(std::begin(a) + 1, std::end(a)));
    EXPECT_EQ(a[0], 0);
}

TEST(Test, DuplicatesAlreadySortedWithSentinel) {
    int a[] = {0, 1, 1, 2, 2, 3, 3};
    ShellSort(a, 6);
    EXPECT_TRUE(std::is_sorted(std::begin(a) + 1, std::end(a)));
    EXPECT_EQ(a[0], 0);
}

TEST(Test, SingleElementWithSentinel) {
    int a[] = {0, 42};
    ShellSort(a, 1);
    EXPECT_EQ(a[1], 42);
    EXPECT_EQ(a[0], 0);
}
