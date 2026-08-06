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

LinkList public_elements(LinkList A, LinkList B) {
    LinkList C = (LNode *)malloc(sizeof(LNode));
    C->next = NULL;
    LNode *p_a = A->next;
    LNode *p_b = B->next;
    LNode *p_c = C;
    while (p_a != NULL && p_b != NULL) {
        if (p_a->data < p_b->data) {
            p_a = p_a->next;
        } else if (p_a->data > p_b->data) {
            p_b = p_b->next;
        } else {
            LNode *node = (LNode *)malloc(sizeof(LNode));
            node->data = p_a->data;
            node->next = NULL;
            p_c->next = node;
            p_c = p_c->next;
            p_a = p_a->next;
            p_b = p_b->next;
        }
    }

    return C;
}

void ExpectListEquals(LinkList L, const int *arr, int len) {
    LNode *p = L->next;
    int idx = 0;
    while (p != NULL && idx < len) {
        EXPECT_EQ(p->data, arr[idx]);
        p = p->next;
        idx++;
    }

    EXPECT_EQ(idx, len);
    EXPECT_EQ(p, nullptr);
}

TEST(Test, 1) {
    int A[]{1, 2, 3, 5, 6};
    int B[]{2, 3, 4, 5};
    int C[]{2, 3, 5};

    LinkList LA;
    LinkList LB;
    InitList(LA);
    InitList(LB);
    InsertList(LA, A, sizeof(A) / sizeof(A[0]));
    InsertList(LB, B, sizeof(B) / sizeof(B[0]));

    LinkList LC = public_elements(LA, LB);
    ExpectListEquals(LC, C, sizeof(C) / sizeof(C[0]));
}

TEST(Test, 2) {
    int A[]{1, 3, 5};
    int B[]{2, 4, 6};

    LinkList LA;
    LinkList LB;
    InitList(LA);
    InitList(LB);
    InsertList(LA, A, sizeof(A) / sizeof(A[0]));
    InsertList(LB, B, sizeof(B) / sizeof(B[0]));

    LinkList LC = public_elements(LA, LB);
    ExpectListEquals(LC, nullptr, 0);
}

TEST(Test, 3) {
    int A[]{1, 2, 2, 3, 5};
    int B[]{2, 2, 2, 3, 4};
    int C[]{2, 2, 3};

    LinkList LA;
    LinkList LB;
    InitList(LA);
    InitList(LB);
    InsertList(LA, A, sizeof(A) / sizeof(A[0]));
    InsertList(LB, B, sizeof(B) / sizeof(B[0]));

    LinkList LC = public_elements(LA, LB);
    ExpectListEquals(LC, C, sizeof(C) / sizeof(C[0]));
}