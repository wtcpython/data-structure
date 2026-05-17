#include <gtest/gtest.h>
#include <utility>

typedef enum { RED, WHITE, BLUE } color;

void Flag_Arrange(color a[], int n) {
    int i = 0;
    int j = 0;
    int k = n - 1;
    while (j <= k) {
        switch (a[j]) {
        case RED:
            std::swap(a[i], a[j]);
            i++;
            j++;
            break;
        case WHITE:
            j++;
            break;
        case BLUE:
            std::swap(a[j], a[k]);
            k--;
        }
    }
}

TEST(Test, 1) {
    color a[] = {RED, WHITE, BLUE};
    Flag_Arrange(a, 3);

    EXPECT_EQ(a[0], RED);
    EXPECT_EQ(a[1], WHITE);
    EXPECT_EQ(a[2], BLUE);
}

TEST(FlagArrangeTest, AlreadyOrdered) {
    color a[] = {RED, RED, WHITE, WHITE, BLUE, BLUE};
    Flag_Arrange(a, 6);

    color expected[] = {RED, RED, WHITE, WHITE, BLUE, BLUE};
    for (int i = 0; i < 6; ++i) {
        EXPECT_EQ(a[i], expected[i]);
    }
}

TEST(FlagArrangeTest, ReverseOrdered) {
    color a[] = {BLUE, BLUE, WHITE, WHITE, RED, RED};
    Flag_Arrange(a, 6);

    color expected[] = {RED, RED, WHITE, WHITE, BLUE, BLUE};
    for (int i = 0; i < 6; ++i) {
        EXPECT_EQ(a[i], expected[i]);
    }
}

TEST(FlagArrangeTest, MixedInput) {
    color a[] = {WHITE, BLUE, RED, BLUE, WHITE, RED};
    Flag_Arrange(a, 6);

    color expected[] = {RED, RED, WHITE, WHITE, BLUE, BLUE};
    for (int i = 0; i < 6; ++i) {
        EXPECT_EQ(a[i], expected[i]);
    }
}

TEST(FlagArrangeTest, AllSingleColorArrays) {
    color all_red[] = {RED, RED, RED};
    color all_white[] = {WHITE, WHITE};
    color all_blue[] = {BLUE, BLUE, BLUE, BLUE};

    Flag_Arrange(all_red, 3);
    Flag_Arrange(all_white, 2);
    Flag_Arrange(all_blue, 4);

    for (int i = 0; i < 3; ++i) {
        EXPECT_EQ(all_red[i], RED);
    }
    for (int i = 0; i < 2; ++i) {
        EXPECT_EQ(all_white[i], WHITE);
    }
    for (int i = 0; i < 4; ++i) {
        EXPECT_EQ(all_blue[i], BLUE);
    }
}

TEST(FlagArrangeTest, EmptyArray) {
    Flag_Arrange(nullptr, 0);
    SUCCEED();
}

TEST(FlagArrangeTest, KeepsCountsAfterArrange) {
    color a[] = {BLUE, RED, WHITE, BLUE, RED, WHITE, BLUE};

    int red_count = 0;
    int white_count = 0;
    int blue_count = 0;
    for (int i = 0; i < 7; ++i) {
        if (a[i] == RED)
            red_count++;
        else if (a[i] == WHITE)
            white_count++;
        else
            blue_count++;
    }

    Flag_Arrange(a, 7);

    int seen_white = 0;
    int seen_blue = 0;
    int red_after = 0;
    int white_after = 0;
    int blue_after = 0;

    for (int i = 0; i < 7; ++i) {
        if (a[i] == RED) {
            EXPECT_EQ(seen_white, 0);
            EXPECT_EQ(seen_blue, 0);
            red_after++;
        } else if (a[i] == WHITE) {
            seen_white = 1;
            EXPECT_EQ(seen_blue, 0);
            white_after++;
        } else {
            seen_blue = 1;
            blue_after++;
        }
    }

    EXPECT_EQ(red_after, red_count);
    EXPECT_EQ(white_after, white_count);
    EXPECT_EQ(blue_after, blue_count);
}