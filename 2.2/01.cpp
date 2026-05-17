#include <stdio.h>

#define MaxSize 50
#define ElemType int
typedef struct {
    ElemType data[MaxSize];
    int length;
} SqList;

bool del_min(SqList &L, ElemType &value) {
    if (L.length <= 0) {
        return false;
    }
    value = L.data[0];
    int pos = 0;
    for (int i = 1; i < L.length; i++) {
        if (L.data[i] < value) {
            value = L.data[i];
            pos = i;
        }
    }

    L.data[pos] = L.data[L.length - 1];
    L.length--;
    return true;
}

int main() {
    SqList L{{5, 1, 9, 10, 6, 4, 7, 8, 2, 3}, 10};
    for (int i = 0; i < L.length; i++) {
        printf("%d ", L.data[i]);
    }
    printf("\n");

    ElemType value;
    del_min(L, value);
    for (int i = 0; i < L.length; i++) {
        printf("%d ", L.data[i]);
    }
    printf("\n");
}