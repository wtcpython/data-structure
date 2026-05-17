#include <gtest/gtest.h>
#include <vector>

using namespace std;

bool exist(vector<vector<int>> v, int n, int value) {
    int i = 0, j = n - 1;
    while (i < n && j >= 0) {
        if (v[i][j] < value) {
            i++;
        } else if (v[i][j] > value) {
            j--;
        } else {
            return true;
        }
    }
    return false;
}

TEST(Test, 1) {
    vector<vector<int>> v = {
        {1, 4, 7, 11}, {2, 5, 8, 12}, {3, 6, 9, 16}, {10, 13, 14, 17}};

    EXPECT_TRUE(exist(v, 4, 11));
}

TEST(Test, 2) {
    vector<vector<int>> v = {
        {1, 4, 7, 11}, {2, 5, 8, 12}, {3, 6, 9, 16}, {10, 13, 14, 17}};

    EXPECT_TRUE(exist(v, 4, 6));
}

TEST(Test, 3) {
    vector<vector<int>> v = {
        {1, 4, 7, 11}, {2, 5, 8, 12}, {3, 6, 9, 16}, {10, 13, 14, 17}};

    EXPECT_TRUE(exist(v, 4, 14));
}

TEST(Test, 4) {
    vector<vector<int>> v = {
        {1, 4, 7, 11}, {2, 5, 8, 12}, {3, 6, 9, 16}, {10, 13, 14, 17}};

    EXPECT_FALSE(exist(v, 4, 0));
}

TEST(Test, 5) {
    vector<vector<int>> v = {
        {1, 4, 7, 11}, {2, 5, 8, 12}, {3, 6, 9, 16}, {10, 13, 14, 17}};

    EXPECT_FALSE(exist(v, 4, 15));
}

TEST(Test, 6) {
    vector<vector<int>> v = {
        {1, 4, 7, 11}, {2, 5, 8, 12}, {3, 6, 9, 16}, {10, 13, 14, 17}};

    EXPECT_FALSE(exist(v, 4, 20));
}

TEST(Test, 7) {
    vector<vector<int>> v = {{5}};

    EXPECT_TRUE(exist(v, 1, 5));
}

TEST(Test, 8) {
    vector<vector<int>> v = {{5}};

    EXPECT_FALSE(exist(v, 1, 2));
}