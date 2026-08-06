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

bool loop(LinkList &A) {
    LNode *p = A->next;
    LNode *q = A->next;
    while (p && q) {
        if (p->next == NULL || q->next == NULL) {
            return false;
        }
        p = p->next;
        q = q->next->next;
        if (p == q) {
            return true;
        }
    }
    return false;
}

TEST(Test, 1) {
    LinkList L;
    InitList(L);

    EXPECT_FALSE(loop(L));
}

TEST(Test, 2) {
    int A[]{42};

    LinkList L;
    InitList(L);
    InsertList(L, A, sizeof(A) / sizeof(A[0]));

    EXPECT_FALSE(loop(L));
}

TEST(Test, 3) {
    int A[]{0, 1, 2, 3, 4};

    LinkList L;
    InitList(L);
    InsertList(L, A, sizeof(A) / sizeof(A[0]));

    EXPECT_FALSE(loop(L));
}

TEST(Test, 4) {
    int A[]{0, 1, 2, 3, 4};

    LinkList L;
    InitList(L);
    InsertList(L, A, sizeof(A) / sizeof(A[0]));

    LNode *entry = L->next->next;
    LNode *tail = L->next;
    while (tail->next != NULL) {
        tail = tail->next;
    }
    tail->next = entry;

    EXPECT_TRUE(loop(L));
}