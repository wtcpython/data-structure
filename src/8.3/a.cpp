#include <algorithm>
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

void QuickSort(int A[], int low, int high) {
    if (low < high) {
        int pivot = Partition(A, low, high);
        QuickSort(A, low, pivot - 1);
        QuickSort(A, pivot + 1, high);
    }
}

TEST(PartitionTest, PlacesPivotAndPartitionsArray) {
    int A[] = {4, 1, 3, 2, 5};
    int pivot_index = Partition(A, 0, 4);

    EXPECT_EQ(A[pivot_index], 4);
    for (int i = 0; i < pivot_index; ++i) {
        EXPECT_LT(A[i], 4);
    }
    for (int i = pivot_index + 1; i <= 4; ++i) {
        EXPECT_GE(A[i], 4);
    }
}

TEST(QuickSortTest, HandlesEmptyRange) {
    QuickSort(nullptr, 0, -1);
    SUCCEED();
}

TEST(QuickSortTest, SingleElementArray) {
    int A[] = {42};
    QuickSort(A, 0, 0);
    EXPECT_EQ(A[0], 42);
}

TEST(QuickSortTest, AlreadySortedArray) {
    int A[] = {1, 2, 3, 4, 5, 6};
    QuickSort(A, 0, 5);
    EXPECT_TRUE(std::is_sorted(std::begin(A), std::end(A)));
}

TEST(QuickSortTest, ReverseSortedArray) {
    int A[] = {9, 7, 5, 3, 1};
    QuickSort(A, 0, 4);

    int expected[] = {1, 3, 5, 7, 9};
    for (int i = 0; i < 5; ++i) {
        EXPECT_EQ(A[i], expected[i]);
    }
}

TEST(QuickSortTest, ContainsDuplicates) {
    int A[] = {3, 1, 2, 3, 2, 1, 3};
    QuickSort(A, 0, 6);

    int expected[] = {1, 1, 2, 2, 3, 3, 3};
    for (int i = 0; i < 7; ++i) {
        EXPECT_EQ(A[i], expected[i]);
    }
}

TEST(QuickSortTest, MixedNegativeAndPositiveNumbers) {
    int A[] = {0, -5, 8, -2, 3, -1};
    QuickSort(A, 0, 5);

    int expected[] = {-5, -2, -1, 0, 3, 8};
    for (int i = 0; i < 6; ++i) {
        EXPECT_EQ(A[i], expected[i]);
    }
}
