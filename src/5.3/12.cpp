#include <gtest/gtest.h>
#include <vector>

using namespace std;

void get_post(vector<int> pre, int pre_left, int pre_right, vector<int> &post,
              int post_left, int post_right) {
    if (pre_right - pre_left == 3) {
        post[post_left] = pre[pre_left + 1];
        post[post_left + 1] = pre[pre_left + 2];
        post[post_left + 2] = pre[pre_left];
    } else {
        post[post_right - 1] = pre[pre_left];
        get_post(pre, pre_left + 1, (pre_left + 1 + pre_right) / 2, post,
                 post_left, (post_left + post_right) / 2);
        get_post(pre, (pre_left + 1 + pre_right) / 2, pre_right, post,
                 (post_left + post_right) / 2, post_right - 1);
    }
}

TEST(Test, FullBinaryTreeThreeNodes) {
    vector<int> pre{1, 2, 3};
    vector<int> post(pre.size());

    get_post(pre, 0, static_cast<int>(pre.size()), post, 0,
             static_cast<int>(post.size()));

    vector<int> expected{2, 3, 1};
    EXPECT_EQ(post, expected);
}

TEST(Test, FullBinaryTreeSevenNodes) {
    vector<int> pre{1, 2, 4, 5, 3, 6, 7};
    vector<int> post(pre.size());

    get_post(pre, 0, static_cast<int>(pre.size()), post, 0,
             static_cast<int>(post.size()));

    vector<int> expected{4, 5, 2, 6, 7, 3, 1};
    EXPECT_EQ(post, expected);
}

TEST(Test, FullBinaryTreeFifteenNodes) {
    vector<int> pre{1, 2, 4, 8, 9, 5, 10, 11, 3, 6, 12, 13, 7, 14, 15};
    vector<int> post(pre.size());

    get_post(pre, 0, static_cast<int>(pre.size()), post, 0,
             static_cast<int>(post.size()));

    vector<int> expected{8, 9, 4, 10, 11, 5, 2, 12, 13, 6, 14, 15, 7, 3, 1};
    EXPECT_EQ(post, expected);
}
