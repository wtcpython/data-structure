#include <stdio.h>

#define MaxSize 50
#define ElemType int

void search_exchange_insert(ElemType A[], int size, ElemType x) {
    int left = 0;
    int right = size;
    int mid;
    while (left < right) {
        mid = (left + right) / 2;
        if (A[mid] == x) {
            // 和后继元素交换
            ElemType temp = A[mid];
            A[mid] = A[mid + 1];
            A[mid + 1] = temp;
            break;
        } else if (A[mid] < x) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    if (left >= right) {
        // 没找到
        for (int i = size - 1; i > right; i--) {
            A[i + 1] = A[i];
        }
        A[right + 1] = x;
    }
}

int main() {
    ElemType A[]{1, 2, 3, 4, 6, 7, 8, 9};
    search_exchange_insert(A, 8, 5);
    for (int i = 0; i < 9; i++) {
        printf("%d ", A[i]);
    }
    printf("\n");
}