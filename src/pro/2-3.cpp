#include <cstdio>
#include <gtest/gtest.h>

void Hash(int A[], int n) {
    // int count[n] = {0};
    int count[n];
    for (int i = 0; i < n; i++) {
        count[i] = 0;
    }

    for (int i = 0; i < n; i++) {
        if (count[A[i]] > 0) {
            printf("%d", A[i]);
            return;
        }
        count[A[i]]++;
    }
}

TEST(Test, 1) {
    int A[] = {1, 2, 5, 2, 4, 3};
    int n = 6;
    testing::internal::CaptureStdout();
    Hash(A, n);
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_EQ(output, "2");
}
