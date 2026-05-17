#include <stdio.h>

#define MaxSize 50
#define ElemType int
typedef struct {
    ElemType data[MaxSize];
    int length;
} SqList;

SqList merge(SqList L1, SqList L2) {
    SqList L;
    int i = 0;
    int j = 0;
    int k = 0;
    while (i < L1.length && j < L2.length) {
        if (L1.data[i] < L2.data[j]) {
            L.data[k] = L1.data[i];
            i++;
            k++;
        } else {
            L.data[k] = L2.data[j];
            j++;
            k++;
        }
    }

    while (i < L1.length) {
        L.data[k] = L1.data[i];
        i++;
        k++;
    }

    while (j < L2.length) {
        L.data[k] = L2.data[j];
        j++;
        k++;
    }

    L.length = k;
    return L;
}

int main() {
    SqList L1{{2, 2, 3, 3, 3, 4, 5, 6, 7, 8}, 10};
    for (int i = 0; i < L1.length; i++) {
        printf("%d ", L1.data[i]);
    }
    printf("\n");

    SqList L2{{1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, 10};
    for (int i = 0; i < L2.length; i++) {
        printf("%d ", L2.data[i]);
    }
    printf("\n");

    SqList L3 = merge(L1, L2);
    for (int i = 0; i < L3.length; i++) {
        printf("%d ", L3.data[i]);
    }
    printf("\n");
}