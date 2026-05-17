#include <stdio.h>

#define MaxSize 50
#define ElemType int

void reverse(ElemType A[], int left, int right) {
    int mid = (left + right) / 2;
    for (int i = 0; i <= mid - left; i++) {
        ElemType temp = A[left + i];
        A[left + i] = A[right - i];
        A[right - i] = temp;
    }
}

void exchange(ElemType A[], int m, int n) {
    reverse(A, 0, m + n - 1);
    reverse(A, 0, n - 1);
    reverse(A, n, m + n - 1);
}

int main() {
    ElemType A[]{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18};
    exchange(A, 10, 8);
    for (int i = 0; i < 18; i++) {
        printf("%d ", A[i]);
    }
    printf("\n");
}