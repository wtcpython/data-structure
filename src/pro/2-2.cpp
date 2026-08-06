#include <gtest/gtest.h>

void Merge(int A[], int n, int B[], int m) {
    int C[n + m];
    int i = 0, j = 0, k = 0;
    while (i < n && j < m) {
        if (A[i] < B[j]) {
            C[k++] = A[i++];
        } else {
            C[k++] = B[j++];
        }
    }

    while (i < n) {
        C[k++] = A[i++];
    }

    while (j < m) {
        C[k++] = B[j++];
    }

    printf("[");
    for (int i = 0; i < n + m - 1; i++) {
        printf("%d, ", C[i]);
    }
    printf("%d]", C[n + m - 1]);
}

TEST(Test, 1) {
    int A[] = {1, 2, 7};
    int n = 3;
    int B[] = {3, 4, 5, 10};
    int m = 4;
    testing::internal::CaptureStdout();
    Merge(A, 3, B, 4);
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_EQ(output, "[1, 2, 3, 4, 5, 7, 10]");
}
