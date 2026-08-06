#include <cstdlib>
#include <gtest/gtest.h>

int n = 100;
int *B = (int *)std::malloc(sizeof(int) * n);

void Merge(int A[], int low, int mid, int high) {
    // [low, mid], [mid + 1, high]
    int i, j, k;
    for (k = low; k <= high; k++) {
        B[k] = A[k];
    }

    for (i = low, j = mid + 1, k = i; i <= mid && j <= high; k++) {
        if (B[i] <= B[j]) {
            A[k] = B[i++];
        } else {
            A[k] = B[j++];
        }
    }

    while (i <= mid)
        A[k++] = B[i++];
    while (j <= high)
        A[k++] = B[j++];
}

void MergeSort(int A[], int low, int high) {
    if (low < high) {
        int mid = (low + high) / 2;
        MergeSort(A, low, mid);
        MergeSort(A, mid + 1, high);
        Merge(A, low, mid, high);
    }
}

TEST(MergeSortTest, SortsAlreadySortedArray) {
    int arr[] = {1, 2, 3, 4, 5};

    MergeSort(arr, 0, 4);

    int expected[] = {1, 2, 3, 4, 5};
    for (int i = 0; i < 5; ++i) {
        EXPECT_EQ(arr[i], expected[i]);
    }
}

TEST(MergeSortTest, SortsReverseOrderedArray) {
    int arr[] = {9, 7, 5, 3, 1};

    MergeSort(arr, 0, 4);

    int expected[] = {1, 3, 5, 7, 9};
    for (int i = 0; i < 5; ++i) {
        EXPECT_EQ(arr[i], expected[i]);
    }
}

TEST(MergeSortTest, SortsArrayWithDuplicatesAndNegatives) {
    int arr[] = {3, -1, 2, -1, 0, 2};

    MergeSort(arr, 0, 5);

    int expected[] = {-1, -1, 0, 2, 2, 3};
    for (int i = 0; i < 6; ++i) {
        EXPECT_EQ(arr[i], expected[i]);
    }
}

TEST(MergeSortTest, HandlesSingleElementRange) {
    int arr[] = {42};

    MergeSort(arr, 0, 0);

    EXPECT_EQ(arr[0], 42);
}

TEST(MergeTest, MergesTwoSortedHalves) {
    int arr[] = {1, 4, 6, 2, 3, 5};

    Merge(arr, 0, 2, 5);

    int expected[] = {1, 2, 3, 4, 5, 6};
    for (int i = 0; i < 6; ++i) {
        EXPECT_EQ(arr[i], expected[i]);
    }
}