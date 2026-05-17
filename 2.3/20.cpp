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

LNode *rearrange(LinkList &L) {
    LNode *slow = L->next;
    LNode *fast = L->next->next;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }
    LNode *head = NULL;
    LNode *p = slow->next;
    slow->next = NULL;
    LNode *tmp;

    while (p != NULL) {
        tmp = p->next;
        p->next = head;
        head = p;
        p = tmp;
    }
    p = L->next;
    LNode *q = head;

    LNode *newL = L;
    LNode *newp = L;
    LNode *pn;
    LNode *qn;
    while (p != NULL || q != NULL) {
        if (p != NULL) {
            pn = p->next;
            p->next = NULL;
            newp->next = p;
            newp = newp->next;
        }

        if (q != NULL) {
            qn = q->next;
            q->next = NULL;
            newp->next = q;
            newp = newp->next;
        }

        p = pn;
        q = qn;
    }

    return newL;
}

TEST(Test, 1) {
    int A[]{1, 2, 3, 4, 5, 6};
    int B[]{1, 6, 2, 5, 3, 4};

    LinkList L;
    InitList(L);
    InsertList(L, A, sizeof(A) / sizeof(A[0]));

    L = rearrange(L);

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