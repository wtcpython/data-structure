// https://www.csgraduates.com/study_methods/408quiz/2020/#41
#include <algorithm>
#include <cstdlib>
#include <gtest/gtest.h>

int ans(int S1[], int n1, int S2[], int n2, int S3[], int n3) {
    int min_d = INT_MAX;
    int i = 0;
    int j = 0;
    int k = 0;
    int a, b, c, d;
    while (i < n1 && j < n2 && k < n3) {
        a = S1[i];
        b = S2[j];
        c = S3[k];
        d = abs(a - b) + abs(b - c) + abs(c - a);
        min_d = std::min(min_d, d);
        int min_num = std::min(a, std::min(b, c));
        if (a == min_num) {
            i++;
        } else if (b == min_num) {
            j++;
        } else {
            k++;
        }
    }

    return min_d;
}

TEST(TestSuite, TestCase) {
    int S1[] = {-1, 0, 9};
    int n1 = 3;
    int S2[] = {-25,-10,10,11};
    int n2 = 4;
    int S3[] = {2,9,17,30,41};
    int n3 = 5;
    int res = ans(S1, n1, S2, n2, S3, n3);
    EXPECT_EQ(res, 2);
}
