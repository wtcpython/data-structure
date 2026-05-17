#include <gtest/gtest.h>

int ancestor(int arr[], int len, int i, int j) {
    if (arr[i] != 0 && arr[j] != 0) {
        while (i != j) {
            if (i > j) {
                i /= 2;
            } else {
                j /= 2;
            }
        }
        return arr[i];
    }
    return 0;
}

TEST(Test, 1) {
    int arr[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
    int len = sizeof(arr) / sizeof(arr[0]);

    EXPECT_EQ(ancestor(arr, len, 8, 9), 4);
    EXPECT_EQ(ancestor(arr, len, 8, 11), 2);
    EXPECT_EQ(ancestor(arr, len, 11, 8), 2);
    EXPECT_EQ(ancestor(arr, len, 10, 10), 10);
    EXPECT_EQ(ancestor(arr, len, 1, 15), 1);
}

TEST(Test, 2) {
    int arr[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 0};
    int len = sizeof(arr) / sizeof(arr[0]);

    EXPECT_EQ(ancestor(arr, len, 14, 15), 0);
}