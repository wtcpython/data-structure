// 2010 统考真题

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

void left_move(ElemType A[], int n, int p) {
    reverse(A, 0, n - 1);
    reverse(A, 0, n - p - 1);
    reverse(A, n - p, n - 1);
}

int main() {
    ElemType A[]{1, 2, 3, 4, 5, 6, 7};
    left_move(A, 7, 3);
    for (int i = 0; i < 7; i++) {
        printf("%d ", A[i]);
    }
    printf("\n");
}