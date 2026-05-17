#include <gtest/gtest.h>
#include <utility>

void move(int A[], int n) {
    int i, j;
    for (i = 1; i < n; i++) {
        int num = A[i];
        // 奇数往前移
        if (A[i] % 2 == 1) {
            for (j = i - 1; j >= 0 && A[j] % 2 == 0; j--) {
                A[j + 1] = A[j];
            }
            A[j + 1] = num;
        }
    }
}

void move_quick(int A[], int n) {
    int i = 0, j = n - 1;
    while (i < j) {
        while (i < j && A[j] % 2 == 0)
            j--;
        while (i < j && A[i] % 2 == 1)
            i++;
        std::swap(A[i], A[j]);
        i++;
        j--;
    }
}

TEST(MoveTest, EmptyArray) {
    move(nullptr, 0);
    SUCCEED();
}

TEST(MoveTest, SingleOddElement) {
    int A[] = {7};
    move(A, 1);
    EXPECT_EQ(A[0], 7);
}

TEST(MoveTest, SingleEvenElement) {
    int A[] = {8};
    move(A, 1);
    EXPECT_EQ(A[0], 8);
}

TEST(MoveTest, AllEvenNumbersRemainUnchanged) {
    int A[] = {2, 4, 6, 8};
    move(A, 4);

    int expected[] = {2, 4, 6, 8};
    for (int i = 0; i < 4; ++i) {
        EXPECT_EQ(A[i], expected[i]);
    }
}

TEST(MoveQuickTest, AllOddNumbersRemainUnchanged) {
    int A[] = {1, 3, 5, 7};
    move_quick(A, 4);

    int expected[] = {1, 3, 5, 7};
    for (int i = 0; i < 4; ++i) {
        EXPECT_EQ(A[i], expected[i]);
    }
}

TEST(MoveQuickTest, MixedOddEvenNumbers) {
    int A[] = {2, 1, 4, 3, 6, 5};
    move_quick(A, 6);

    int first_even = 6;
    for (int i = 0; i < 6; ++i) {
        if (A[i] % 2 == 0) {
            first_even = i;
            break;
        }
    }
    for (int i = 0; i < first_even; ++i) {
        EXPECT_EQ(A[i] % 2, 1);
    }
    for (int i = first_even; i < 6; ++i) {
        EXPECT_EQ(A[i] % 2, 0);
    }
}

TEST(MoveTest, KeepsRelativeOrderWithinOddAndEvenGroups) {
    int A[] = {8, 1, 6, 3, 4, 5, 2, 7};
    move(A, 8);

    int expected[] = {1, 3, 5, 7, 8, 6, 4, 2};
    for (int i = 0; i < 8; ++i) {
        EXPECT_EQ(A[i], expected[i]);
    }
}

TEST(MoveQuickTest, AllEvenNumbersRemainUnchanged) {
    int A[] = {2, 4, 6, 8};
    move_quick(A, 4);

    int expected[] = {2, 4, 6, 8};
    for (int i = 0; i < 4; ++i) {
        EXPECT_EQ(A[i], expected[i]);
    }
}