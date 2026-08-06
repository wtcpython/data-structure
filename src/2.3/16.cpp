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

int max_twins(LinkList &L) {
    int max_num = 0;
    LNode *slow = L;
    LNode *fast = L;
    while (fast != NULL && fast->next != NULL) {
        fast = fast->next->next;
        slow = slow->next;
    }

    LNode *head = NULL;
    LNode *p = slow;
    LNode *tmp;
    while (p != NULL) {
        tmp = p->next;
        p->next = head;
        head = p;
        p = tmp;
    }
    p = L;
    LNode *q = head;
    while (q != NULL) {
        if (p->data + q->data > max_num) {
            max_num = p->data + q->data;
        }
        p = p->next;
        q = q->next;
    }
    return max_num;
}

TEST(Test, 1) {
    int A[]{1, 2, 4, 4};
    int max_num = 6;

    LinkList L;
    InitList(L);
    InsertList(L, A, sizeof(A) / sizeof(A[0]));

    EXPECT_EQ(max_twins(L->next), max_num);
}
