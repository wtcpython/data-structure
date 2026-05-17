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

bool sub_link(LinkList &A, LinkList &B) {
    LNode *p = A->next;
    LNode *q = B->next;
    while (p != NULL && q != NULL) {
        if (p->data != q->data) {
            p = p->next;
        } else {
            p = p->next;
            q = q->next;
        }
    }
    if (q == NULL) {
        return true;
    } else {
        return false;
    }
}

TEST(Test, 1) {
    int A[]{2, 1, 4, 3, 2, 5};
    int B[]{1, 4, 3, 2};

    LinkList LA;
    LinkList LB;
    InitList(LA);
    InitList(LB);
    InsertList(LA, A, sizeof(A) / sizeof(A[0]));
    InsertList(LB, B, sizeof(B) / sizeof(B[0]));

    EXPECT_TRUE(sub_link(LA, LB));
}

TEST(Test, 2) {
    int A[]{2, 1, 4, 3, 2, 5};
    int B[]{1, 2, 4};

    LinkList LA;
    LinkList LB;
    InitList(LA);
    InitList(LB);
    InsertList(LA, A, sizeof(A) / sizeof(A[0]));
    InsertList(LB, B, sizeof(B) / sizeof(B[0]));

    EXPECT_FALSE(sub_link(LA, LB));
}

TEST(Test, 3) {
    int A[]{2, 1, 4, 3, 2, 5};

    LinkList LA;
    LinkList LB;
    InitList(LA);
    InitList(LB);
    InsertList(LA, A, sizeof(A) / sizeof(A[0]));

    EXPECT_TRUE(sub_link(LA, LB));
}

TEST(Test, 4) {
    int B[]{1, 2};

    LinkList LA;
    LinkList LB;
    InitList(LA);
    InitList(LB);
    InsertList(LB, B, sizeof(B) / sizeof(B[0]));

    EXPECT_FALSE(sub_link(LA, LB));
}