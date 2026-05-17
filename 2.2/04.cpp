#include <stdio.h>

#define MaxSize 50
#define ElemType int
typedef struct {
    ElemType data[MaxSize];
    int length;
} SqList;

bool delete_s_t(SqList &L, ElemType s, ElemType t) {
    if (L.length <= 0) {
        return false;
    }

    if (s >= t) {
        return false;
    }

    int k = 0;
    for (int i = 0; i < L.length; i++) {
        if (L.data[i] < s || L.data[i] > t) {
            L.data[k] = L.data[i];
            k++;
        }
    }

    L.length = k;
    return true;
}

int main() {
    SqList L{{2, 2, 3, 4, 3, 5, 6, 3, 7, 8}, 10};
    for (int i = 0; i < L.length; i++) {
        printf("%d ", L.data[i]);
    }
    printf("\n");

    ElemType s = 3;
    ElemType t = 4;
    delete_s_t(L, s, t);
    for (int i = 0; i < L.length; i++) {
        printf("%d ", L.data[i]);
    }
    printf("\n");
}