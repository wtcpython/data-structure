#include <gtest/gtest.h>
#include <vector>

using namespace std;

int search(vector<int> v, int low, int high, int value) {
    if (low > high) {
        return -1;
    }
    int mid = (low + high) / 2;
    if (v[mid] == value) {
        return mid;
    } else if (v[mid] < value) {
        return search(v, mid + 1, high, value);
    } else {
        return search(v, low, mid - 1, value);
    }
}

TEST(SearchTest, FindFirstElement) {
    vector<int> v = {0, 2, 4, 6, 8, 10};
    int length = 5;
    EXPECT_EQ(search(v, 1, length, 2), 1);
}

TEST(SearchTest, FindMiddleElement) {
    vector<int> v = {0, 2, 4, 6, 8, 10};
    int length = 5;
    EXPECT_EQ(search(v, 1, length, 6), 3);
}

TEST(SearchTest, FindLastElement) {
    vector<int> v = {0, 2, 4, 6, 8, 10};
    int length = 5;
    EXPECT_EQ(search(v, 1, length, 10), 5);
}

TEST(SearchTest, NotFoundSmallerThanRange) {
    vector<int> v = {0, 2, 4, 6, 8, 10};
    int length = 5;
    EXPECT_EQ(search(v, 1, length, 1), -1);
}

TEST(SearchTest, NotFoundInsideRange) {
    vector<int> v = {0, 2, 4, 6, 8, 10};
    int length = 5;
    EXPECT_EQ(search(v, 1, length, 7), -1);
}

TEST(SearchTest, NotFoundLargerThanRange) {
    vector<int> v = {0, 2, 4, 6, 8, 10};
    int length = 5;
    EXPECT_EQ(search(v, 1, length, 12), -1);
}

TEST(SearchTest, SingleElementFound) {
    vector<int> v = {0, 5};
    int length = 1;
    EXPECT_EQ(search(v, 1, length, 5), 1);
}

TEST(SearchTest, SingleElementNotFound) {
    vector<int> v = {0, 5};
    int length = 1;
    EXPECT_EQ(search(v, 1, length, 3), -1);
}
