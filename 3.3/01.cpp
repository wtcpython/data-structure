#include <gtest/gtest.h>
#include <stack>

using namespace std;

bool is_match(char arr[]) {
    stack<char> s;
    char ch;
    int index = 0;
    while ((ch = arr[index++]) != '\0') {
        if (ch == '[' || ch == '(' || ch == '{') {
            s.push(ch);
        } else if (ch == ']' || ch == ')' || ch == '}') {
            if (s.empty()) {
                return false;
            }
            char c = s.top();
            if ((c == '[' && ch == ']') || (c == '(' && ch == ')') ||
                (c == '{' && ch == '}')) {
                s.pop();
            } else {
                return false;
            }
        }
    }
    return s.empty();
}

TEST(Test, 1) {
    char arr[]{"{([()])}"};

    EXPECT_TRUE(is_match(arr));
}

TEST(Test, 2) {
    char arr[]{""};

    EXPECT_TRUE(is_match(arr));
}

TEST(Test, 3) {
    char arr[]{"("};

    EXPECT_FALSE(is_match(arr));
}

TEST(Test, 4) {
    char arr[]{")"};

    EXPECT_FALSE(is_match(arr));
}

TEST(Test, 5) {
    char arr[]{"([)]"};

    EXPECT_FALSE(is_match(arr));
}

TEST(Test, 6) {
    char arr[]{"{[(])}"};

    EXPECT_FALSE(is_match(arr));
}