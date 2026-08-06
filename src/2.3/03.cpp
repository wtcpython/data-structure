#include <cstdlib>
#include <gtest/gtest.h>

typedef struct LNode {
    int data;
    struct LNode *next;
} LNode, *LinkList;

void InitList(LinkList &L) {
    L = (LNode *)malloc(sizeof(LNode));
    L->next = NULL;
}

void InsertList(LinkList &L, int arr[], int len) {
    LNode *p = L;
    for (int i = 0; i < len; i++) {
        LNode *node = (LNode *)malloc(sizeof(LNode));
        node->data = arr[i];
        node->next = NULL;
        p->next = node;
        p = p->next;
    }
}

LinkList reverse(LinkList L) {
    LNode *p, *r;
    p = L->next;
    L->next = NULL;
    while (p != NULL) {
        r = p->next;
        p->next = L->next;
        L->next = p;
        p = r;
    }
    return L;
}

TEST(Test, 1) {
    int A[]{5, 6, 2, 1, 3, 4};
    int B[]{4, 3, 1, 2, 6, 5};

    LinkList L;
    InitList(L);
    InsertList(L, A, sizeof(A) / sizeof(A[0]));

    L = reverse(L);

    LNode *p = L->next;
    int idx = 0;
    int len = sizeof(B) / sizeof(B[0]);
    while (p != NULL && idx < len) {
        EXPECT_EQ(p->data, B[idx]);
        p = p->next;
        idx++;
    }

    EXPECT_EQ(idx, len);
    EXPECT_EQ(p, nullptr);
}