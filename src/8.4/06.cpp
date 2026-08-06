#include <gtest/gtest.h>

bool is_min_heap(int A[], int n) {
    for (int i = 1; i <= n / 2; i++) {
        if (i * 2 <= n && A[i] > A[i * 2]) {
            return false;
        }
        if (i * 2 + 1 <= n && A[i] > A[i * 2 + 1]) {
            return false;
        }
    }
    return true;
}

TEST(IsMinHeapTest, EmptyHeapReturnsTrue) {
    int A[] = {0};
    EXPECT_TRUE(is_min_heap(A, 0));
}

TEST(IsMinHeapTest, SingleElementHeapReturnsTrue) {
    int A[] = {0, 10};
    EXPECT_TRUE(is_min_heap(A, 1));
}

TEST(IsMinHeapTest, ValidMinHeapReturnsTrue) {
    int A[] = {0, 1, 3, 2, 7, 8, 5, 9};
    EXPECT_TRUE(is_min_heap(A, 7));
}

TEST(IsMinHeapTest, RootGreaterThanChildReturnsFalse) {
    int A[] = {0, 5, 2, 3, 7, 8, 9, 10};
    EXPECT_FALSE(is_min_heap(A, 7));
}

TEST(IsMinHeapTest, InternalNodeGreaterThanChildReturnsFalse) {
    int A[] = {0, 1, 2, 3, 4, 0, 6, 7};
    EXPECT_FALSE(is_min_heap(A, 7));
}

TEST(IsMinHeapTest, AllowsEqualParentAndChild) {
    int A[] = {0, 1, 1, 1, 2, 2, 3, 3};
    EXPECT_TRUE(is_min_heap(A, 7));
}
