#include <gtest/gtest.h>

int Partition(int A[], int low, int high) {
    int pivot = A[low];
    while (low < high) {
        while (low < high && A[high] >= pivot)
            high--;
        A[low] = A[high];
        while (low < high && A[low] < pivot)
            low++;
        A[high] = A[low];
    }
    A[low] = pivot;
    return low;
}

int find_k_min(int A[], int k, int low, int high) {
    int pivot = Partition(A, low, high);
    if (k == pivot) {
        return A[k];
    }
    if (k < pivot) {
        return find_k_min(A, k, low, pivot - 1);
    } else {
        return find_k_min(A, k, pivot + 1, high);
    }
}

TEST(Test, 1) {
    int A[] = {4, 1, 3, 2, 5};
    int value = find_k_min(A, 3, 0, 4);
    EXPECT_EQ(value, 4);
}

TEST(FindKMinTest, FindsMinimumAtIndexZero) {
    int A[] = {7, 4, 6, 1, 9, 3};
    int value = find_k_min(A, 0, 0, 5);

    EXPECT_EQ(value, 1);
}

TEST(FindKMinTest, FindsMaximumAtLastIndex) {
    int A[] = {7, 4, 6, 1, 9, 3};
    int value = find_k_min(A, 5, 0, 5);

    EXPECT_EQ(value, 9);
}

TEST(FindKMinTest, WorksWithDuplicates) {
    int A[] = {5, 2, 2, 8, 3, 3};
    int value = find_k_min(A, 2, 0, 5);

    EXPECT_EQ(value, 3);
}

TEST(FindKMinTest, SingleElementArray) {
    int A[] = {42};
    int value = find_k_min(A, 0, 0, 0);

    EXPECT_EQ(value, 42);
}