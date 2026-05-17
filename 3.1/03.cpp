#include "gtest/gtest.h"

bool is_legal(char opers[], int len) {
    int num = 0;
    for (int i = 0; i < len; i++) {
        char op = opers[i];
        if (op == 'I') {
            num++;
        } else {
            num--;
        }
        if (num < 0) {
            return false;
        }
    }
    return num == 0;
}

TEST(Test, 1) {
    char arr[]{"IOIIOIOO"};

    EXPECT_TRUE(is_legal(arr, 8));
}

TEST(Test, 2) {
    char arr[]{"IOOIOIIO"};

    EXPECT_FALSE(is_legal(arr, 8));
}

TEST(Test, 3) {
    char arr[]{"IIIOIOIO"};

    EXPECT_FALSE(is_legal(arr, 8));
}

TEST(Test, 4) {
    char arr[]{"IIIOOIOO"};

    EXPECT_TRUE(is_legal(arr, 8));
}