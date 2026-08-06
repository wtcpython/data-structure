#include <cstdlib>
#include <gtest/gtest.h>

typedef struct ListNode {
    int val;
    struct ListNode *next;
} ListNode;

ListNode *CreateList(int A[], int n) {
    ListNode *head = new ListNode{0, nullptr};
    ListNode *tail = head;
    for (int i = 0; i < n; ++i) {
        tail->next = new ListNode{A[i], nullptr};
        tail = tail->next;
    }
    return head;
}

void CheckList(ListNode *head, int A[], int n) {
    ASSERT_NE(head, nullptr);
    ListNode *cur = head->next;
    for (int i = 0; i < n; ++i) {
        ASSERT_NE(cur, nullptr) << "list ended at index: " << i;
        EXPECT_EQ(cur->val, A[i]) << "index: " << i;
        cur = cur->next;
    }
    EXPECT_EQ(cur, nullptr) << "list has extra nodes";
}

ListNode *Merge(ListNode *L1, ListNode *L2) {
    ListNode *p1 = L1->next;
    ListNode *p2 = L2->next;

    ListNode *L3 = (ListNode *)malloc(sizeof(ListNode));
    ListNode *p3 = L3;
    while (p1 != nullptr && p2 != nullptr) {
        if (p1->val > p2->val) {
            p3->next = p2;
            p3 = p3->next;
            p2 = p2->next;
        } else {
            p3->next = p1;
            p3 = p3->next;
            p1 = p1->next;
        }
    }

    if (p1 != nullptr) {
        p3->next = p1;
    }

    if (p2 != nullptr) {
        p3->next = p2;
    }

    return L3;
}

TEST(TestSuite, TestCase) {
    int A[] = {1, 3, 5, 7, 9};
    int B[] = {2, 4, 6, 8, 10};
    int C[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    ListNode *L1 = CreateList(A, 5);
    ListNode *L2 = CreateList(B, 5);
    ListNode *L3 = Merge(L1, L2);
    CheckList(L3, C, 10);
}