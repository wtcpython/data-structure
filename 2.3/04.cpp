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

void delete_between(LinkList &L, int a, int b) {
    LNode * p = L;
    LNode * q = L->next;
    while (q != NULL) {
        if (q->data >= a && q->data <= b) {
            p->next = q->next;
            q = q->next;
        } else {
            p = p->next;
            q = p->next;
        }
    }
}

TEST(Test, 1) {
    int A[]{5, 6, 2, 1, 3, 4};
    int B[]{6,2,1};

    LinkList L;
    InitList(L);
    InsertList(L, A, sizeof(A) / sizeof(A[0]));

    delete_between(L, 3, 5);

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