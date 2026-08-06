#include <stdio.h>

#define MaxSize 50
#define ElemType int
typedef struct {
    ElemType data[MaxSize];
    int length;
} SqList;

void delete_x(SqList &L, ElemType x) {
    int k = 0;
    for (int i = 0; i < L.length; i++) {
        if (L.data[i] != x) {
            L.data[k] = L.data[i];
            k++;
        }
    }
    L.length = k;
}

int main() {
    SqList L{{2, 2, 3, 4, 3, 5, 6, 3, 7, 8}, 10};
    for (int i = 0; i < L.length; i++) {
        printf("%d ", L.data[i]);
    }
    printf("\n");

    ElemType value = 3;
    delete_x(L, value);
    for (int i = 0; i < L.length; i++) {
        printf("%d ", L.data[i]);
    }
    printf("\n");
}