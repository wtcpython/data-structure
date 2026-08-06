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
            p2 = p2->next;
        } else if (p1->val == p2->val) {
            p3->next = p1;
            p3 = p3->next;
            p1 = p1->next;
            p2 = p2->next;
        } else {
            p1 = p1->next;
        }
    }

    return L3;
}

TEST(TestSuite, TestCase) {
    int A[] = {1, 2, 3, 4, 5, 6};
    int n1 = 6;
    int B[] = {2, 3, 5, 6};
    int n2 = 4;
    int C[] = {2, 3, 5, 6};
    int n3 = 4;
    auto L1 = CreateList(A, n1);
    auto L2 = CreateList(B, n2);
    auto L3 = Merge(L1, L2);
    CheckList(L3, C, n3);
}
