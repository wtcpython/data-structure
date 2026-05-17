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

void move_right(LinkList &A, int n, int k) {
    LNode *p = A;
    LNode *q = A->next;
    for (int i = 0; i < n - k - 1; i++) {
        p = p->next;
        q = q->next;
    }
    p->next = NULL;
    LNode *end = q;
    while (end->next != NULL) {
        end = end->next;
    }
    end->next = A;
    A = q;
}

TEST(Test, 1) {
    int A[]{0, 1, 2, 3};
    int B[]{3, 0, 1, 2};
    int k = 1;

    LinkList L;
    InitList(L);
    InsertList(L, A, sizeof(A) / sizeof(A[0]));

    move_right(L->next, 4, k);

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