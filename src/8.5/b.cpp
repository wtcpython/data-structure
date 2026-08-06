#include <gtest/gtest.h>

void countSort(int A[], int B[], int n, int k) {
    int i, C[k];
    for (i = 0; i < k; i++) {
        C[i] = 0;
    }
    for (int i = 0; i < n; i++) {
        C[A[i]]++;
    }
    for (int i = 1; i < k; i++) {
        C[i] += C[i - 1];
    }
    for (int i = 0; i < n; i++) {
        C[A[i]]--;
        B[C[A[i]]] = A[i];
    }
}

TEST(Test, 1) {
    int A[] = {2, 5, 3, 0, 2, 3, 0, 3};
    int B[8] = {0};

    countSort(A, B, 8, 6);

    int expected[] = {0, 0, 2, 2, 3, 3, 3, 5};
    for (int i = 0; i < 8; i++) {
        EXPECT_EQ(B[i], expected[i]);
    }
}

TEST(Test, 2) {
    int A[] = {4, 4, 4, 4, 4};
    int B[5] = {0};

    countSort(A, B, 5, 5);

    int expected[] = {4, 4, 4, 4, 4};
    for (int i = 0; i < 5; i++) {
        EXPECT_EQ(B[i], expected[i]);
    }
}

TEST(Test, 3) {
    int A[] = {0};
    int B[1] = {-1};

    countSort(A, B, 1, 1);

    EXPECT_EQ(B[0], 0);
}

TEST(Test, 4) {
    int A[] = {1, 0, 1, 0, 1, 0};
    int B[6] = {0};

    countSort(A, B, 6, 2);

    int expected[] = {0, 0, 0, 1, 1, 1};
    for (int i = 0; i < 6; i++) {
        EXPECT_EQ(B[i], expected[i]);
    }
}