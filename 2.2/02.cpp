#include <stdio.h>

#define MaxSize 50
#define ElemType int
typedef struct {
    ElemType data[MaxSize];
    int length;
} SqList;

void reverse(SqList &L) {
    if (L.length == 0) {
        return;
    }
    ElemType value;
    for (int i = 0; i < L.length / 2; i++) {
        value = L.data[i];
        L.data[i] = L.data[L.length - 1 - i];
        L.data[L.length - 1 - i] = value;
    }
}

int main() {
    SqList L{{5, 1, 9, 10, 6, 4, 7, 8, 2, 3}, 10};
    for (int i = 0; i < L.length; i++) {
        printf("%d ", L.data[i]);
    }
    printf("\n");

    reverse(L);
    for (int i = 0; i < L.length; i++) {
        printf("%d ", L.data[i]);
    }
    printf("\n");
}