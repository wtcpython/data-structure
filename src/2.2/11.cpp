// 2011 统考真题

#include <algorithm>
#include <cstdio>
#include <stdio.h>

#define MaxSize 50
#define ElemType int

ElemType mid_num(ElemType A[], ElemType B[], int n) {
    int i = 0;
    int j = 0;
    while (i + j < n - 1) {
        if (A[i] < B[j]) {
            i++;
        } else {
            j++;
        }
    }
    return std::min(A[i], B[j]);
}

int main() {
    ElemType A[]{11, 13, 15, 17, 19};
    ElemType B[]{2, 4, 6, 8, 20};
    ElemType num = mid_num(A, B, 5);
    printf("%d\n", num);
}