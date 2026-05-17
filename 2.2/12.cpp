// 2013 统考真题
// Boyer-Moore 投票算法

#include <cstdio>
#include <stdio.h>

#define MaxSize 50
#define ElemType int

ElemType main_elem(ElemType A[], int n) {
    int num = A[0], count = 1;
    for (int i = 1; i < n; i++) {
        if (A[i] == num) {
            count++;
        } else {
            count--;
            if (count == 0) {
                num = A[i];
                count++;
            }
        }
    }
    if (count > 0) {
        count = 0;
        for (int i = 0; i < n; i++) {
            if (A[i] == num) {
                count++;
            }
        }
    }
    if (count > n / 2)
        return num;
    else
        return -1;
}

int main() {
    ElemType A[]{0, 5, 5, 3, 5, 7, 5, 5};
    ElemType num = main_elem(A, 8);
    printf("%d\n", num);
}