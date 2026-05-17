#include <stdio.h>

#define MaxSize 50
#define ElemType int
typedef struct {
    ElemType data[MaxSize];
    int length;
} SqList;

void delete_repeat(SqList &L) {
    int k = 1;
    for (int i = 1; i < L.length; i++) {
        if (L.data[i] != L.data[k]) {
            L.data[k] = L.data[i];
            k++;
        }
    }

    L.length = k;
}

int main() {
    SqList L{{2, 2, 3, 3, 3, 4, 5, 6, 7, 8}, 10};
    for (int i = 0; i < L.length; i++) {
        printf("%d ", L.data[i]);
    }
    printf("\n");

    delete_repeat(L);
    for (int i = 0; i < L.length; i++) {
        printf("%d ", L.data[i]);
    }
    printf("\n");
}