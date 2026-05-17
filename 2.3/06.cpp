#include <cstddef>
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

LinkList split(LinkList &A) {
    LinkList B = (LinkList)malloc(sizeof(LNode));
    B->next = NULL;
    LNode* p = A->next, *q;
    LNode* ra = A;
    while (p != NULL) {
        ra->next = p;
        ra = p;
        p = p->next;
        if (p != NULL) {
            q = p->next;
            p->next = B->next;
            B->next = p;
            p = q;
        }
    }
    ra->next = NULL;
    return B;
}

TEST(Test, 1) {
    int A[]{5, 6, 2, 1, 3, 4};
    int EA[]{5, 2, 3};
    int EB[]{4, 1, 6};

    LinkList L;
    InitList(L);
    InsertList(L, A, sizeof(A) / sizeof(A[0]));

    LinkList B = split(L);

    LNode *p = L->next;
    int idx = 0;
    int len = sizeof(EA) / sizeof(EA[0]);
    while (p != NULL && idx < len) {
        EXPECT_EQ(p->data, EA[idx]);
        p = p->next;
        idx++;
    }

    EXPECT_EQ(idx, len);
    EXPECT_EQ(p, nullptr);

    p = B->next;
    idx = 0;
    len = sizeof(EB) / sizeof(EB[0]);
    while (p != NULL && idx < len) {
        EXPECT_EQ(p->data, EB[idx]);
        p = p->next;
        idx++;
    }

    EXPECT_EQ(idx, len);
    EXPECT_EQ(p, nullptr);
}