#include <cstdlib>
#include <gtest/gtest.h>

typedef struct LNode {
    char data;
    struct LNode *next;
} LNode, *LinkList;

void InitList(LinkList &L) {
    L = (LNode *)malloc(sizeof(LNode));
    L->next = NULL;
}

void InsertList(LinkList &L, char arr[], int len) {
    LNode *p = L;
    for (int i = 0; i < len; i++) {
        LNode *node = (LNode *)malloc(sizeof(LNode));
        node->data = arr[i];
        node->next = NULL;
        p->next = node;
        p = p->next;
    }
}

bool symmetry(LinkList L, int n) {
    char arr[n / 2];
    int index = -1;
    LNode *p = L->next;
    for (int i = 0; i < n / 2; i++) {
        arr[++index] = p->data;
        p = p->next;
    }
    if (n % 2 != 0) {
        p = p->next;
    }
    while (p != NULL) {
        if (p->data != arr[index]) {
            return false;
        }

        p = p->next;
        index--;
    }
    return true;
}

TEST(Test, 1) {
    char A[]{"xyx"};

    LinkList L;
    InitList(L);
    InsertList(L, A, sizeof(A) / sizeof(A[0]));

    EXPECT_TRUE(symmetry(L, 3));
}

TEST(Test, 2) {
    char A[]{"xyyx"};

    LinkList L;
    InitList(L);
    InsertList(L, A, sizeof(A) / sizeof(A[0]));

    EXPECT_TRUE(symmetry(L, 4));
}

TEST(Test, 3) {
    char A[]{"abcd"};

    LinkList L;
    InitList(L);
    InsertList(L, A, sizeof(A) / sizeof(A[0]));

    EXPECT_FALSE(symmetry(L, 4));
}
