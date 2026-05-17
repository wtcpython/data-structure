// 时间复杂度：O(n)，空间复杂度：O(1)

#include <algorithm>
#include <stdio.h>

#define MaxSize 50
#define ElemType int

void exist(ElemType A[], ElemType B[], ElemType C[], int n) {
    int ia = 0;
    int ib = 0;
    int ic = 0;
    while (ia < n && ib < n && ic < n) {
        if (A[ia] == B[ib] && B[ib] == C[ic]) {
            printf("%d\n", A[ia]);
            ia++;
            ib++;
            ic++;
        } else {
            ElemType maxnum = std::max(A[ia], std::max(B[ib], C[ic]));
            if (A[ia] < maxnum) ia++;
            if (B[ib] < maxnum) ib++;
            if (C[ic] < maxnum) ic++;
        }
    }
}

int main() {
    ElemType A[]{1, 2, 3};
    ElemType B[]{2, 3, 4};
    ElemType C[]{-1, 0, 2};

    exist(A, B, C, 3);
}