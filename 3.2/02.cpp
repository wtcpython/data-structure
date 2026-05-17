#include <gtest/gtest.h>
#include <queue>
#include <stack>

using namespace std;

void reverse_queue(queue<int> &q, stack<int> &s) {
    while (!q.empty()) {
        auto value = q.front();
        q.pop();
        s.push(value);
    }

    while (!s.empty()) {
        auto value = s.top();
        s.pop();
        q.push(value);
    }
}

TEST(Test, 1) {
    queue<int> q({1, 2, 3, 4, 5});
    queue<int> q2({5, 4, 3, 2, 1});
    stack<int> s;
    reverse_queue(q, s);

    EXPECT_EQ(q, q2);
}