#include <algorithm>
#include <array>
#include <gtest/gtest.h>

template <size_t N>
void ExpectSortedPayloadEquals(int (&a)[N],
                               const std::array<int, N - 1> &expected) {
    EXPECT_TRUE(std::is_sorted(std::begin(a) + 1, std::end(a)));
    EXPECT_TRUE(std::equal(std::begin(a) + 1, std::end(a), expected.begin()));
}

void BInsertSort(int A[], int n) {
    for (int i = 2; i < n; i++) {
        if (A[i] < A[i - 1]) {
            A[0] = A[i];
            int low = 1;
            int high = i - 1;
            while (low <= high) {
                int mid = (low + high) / 2;
                if (A[mid] > A[0]) {
                    high = mid - 1;
                } else {
                    low = mid + 1;
                }
            }
            // low > high
            // [low, i - 1]
            for (int j = i - 1; j >= low; j--) {
                A[j + 1] = A[j];
            }
            A[low] = A[0];
        }
    }
}

TEST(Test, ReverseOrderWithSentinel) {
    int a[] = {0, 5, 4, 3, 2, 1};
    BInsertSort(a, 6);
    std::array<int, 5> expected = {1, 2, 3, 4, 5};
    ExpectSortedPayloadEquals(a, expected);
}

TEST(Test, AlreadySortedWithSentinel) {
    int a[] = {0, 1, 2, 3, 4, 5};
    BInsertSort(a, 6);
    std::array<int, 5> expected = {1, 2, 3, 4, 5};
    ExpectSortedPayloadEquals(a, expected);
    EXPECT_EQ(a[0], 0);
}

TEST(Test, DuplicatesWithSentinel) {
    int a[] = {0, 3, 1, 2, 3, 2, 1};
    BInsertSort(a, 7);
    std::array<int, 6> expected = {1, 1, 2, 2, 3, 3};
    ExpectSortedPayloadEquals(a, expected);
}

TEST(Test, MixedSignsWithSentinel) {
    int a[] = {0, -3, 7, -1, 5, -2};
    BInsertSort(a, 6);
    std::array<int, 5> expected = {-3, -2, -1, 5, 7};
    ExpectSortedPayloadEquals(a, expected);
}

TEST(Test, SingleElementWithSentinel) {
    int a[] = {0, 42};
    BInsertSort(a, 2);
    std::array<int, 1> expected = {42};
    ExpectSortedPayloadEquals(a, expected);
    EXPECT_EQ(a[0], 0);
}
