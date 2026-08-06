#include <cstdlib>
#include <gtest/gtest.h>

typedef struct LNode {
    int data;
    struct LNode *prev;
    struct LNode *next;
} LNode, *LinkList;

void InitList(LinkList &L) {
    L = (LNode *)malloc(sizeof(LNode));
    L->prev = L;
    L->next = L;
}

void InsertList(LinkList &L, int arr[], int len) {
    LNode *p = L;
    for (int i = 0; i < len; i++) {
        LNode *node = (LNode *)malloc(sizeof(LNode));
        node->data = arr[i];
        node->next = p->next;
        p->next->prev = node;
        node->prev = p;
        p->next = node;
        p = p->next;
    }
}

bool symmetry(LinkList &L) {
    LNode *p = L->next;
    LNode *q = L->prev;
    while (p != q && p->prev != q) {
        if (p->data != q->data) {
            return false;
        }
        p = p->next;
        q = q->prev;
    }
    return true;
}

TEST(Test, 1) {
    int A[]{1, 3, 4, 3, 1};

    LinkList L;
    InitList(L);
    InsertList(L, A, sizeof(A) / sizeof(A[0]));

    EXPECT_TRUE(symmetry(L));
}

TEST(Test, 2) {
    int A[]{1, 2, 2, 1};

    LinkList L;
    InitList(L);
    InsertList(L, A, sizeof(A) / sizeof(A[0]));

    EXPECT_TRUE(symmetry(L));
}

TEST(Test, 3) {
    int A[]{1, 2, 3, 1};

    LinkList L;
    InitList(L);
    InsertList(L, A, sizeof(A) / sizeof(A[0]));

    EXPECT_FALSE(symmetry(L));
}

TEST(Test, 4) {
    LinkList L;
    InitList(L);

    EXPECT_TRUE(symmetry(L));
}

TEST(Test, 5) {
    int A[]{9};

    LinkList L;
    InitList(L);
    InsertList(L, A, sizeof(A) / sizeof(A[0]));

    EXPECT_TRUE(symmetry(L));
}