#include <cstdlib>
#include <gtest/gtest.h>

typedef struct LNode {
    int data;
    struct LNode *prev;
    struct LNode *next;
    int freq;
} LNode, *LinkList;

void InitList(LinkList &L) {
    L = (LNode *)malloc(sizeof(LNode));
    L->prev = L;
    L->next = L;
    L->freq = 0;
}

void InsertList(LinkList &L, int arr[], int len) {
    LNode *p = L;
    for (int i = 0; i < len; i++) {
        LNode *node = (LNode *)malloc(sizeof(LNode));
        node->data = arr[i];
        node->next = p->next;
        node->freq = 0;
        p->next->prev = node;
        node->prev = p;
        p->next = node;
        p = p->next;
    }
}

LNode *Locate(LinkList &L, int x) {
    LNode *p = L->next;
    while (p != NULL && p->data != x) {
        p = p->next;
    }
    if (!p) {
        return NULL;
    }
    p->freq++;
    LNode *q = L->next;
    while (q->freq > p->freq) {
        q = q->next;
    }

    p->prev->next = p->next;
    p->next->prev = p->prev;

    q = q->prev;
    q->next->prev = p;
    p->next = q->next;
    q->next = p;
    p->prev = q;
    return p;
}

TEST(Test, 1) {
    int A[]{1, 2, 3, 4, 5};
    int B[]{4, 1, 2, 3, 5};
    int num = 4;

    LinkList L;
    InitList(L);
    InsertList(L, A, sizeof(A) / sizeof(A[0]));

    LNode *q = Locate(L, num);
    EXPECT_EQ(q->data, 4);

    LNode *p = L->next;
    int idx = 0;
    int len = sizeof(B) / sizeof(B[0]);
    while (p != NULL && idx < len) {
        EXPECT_EQ(p->data, B[idx]);
        p = p->next;
        idx++;
    }

    EXPECT_EQ(idx, len);
    EXPECT_EQ(p, L);
}