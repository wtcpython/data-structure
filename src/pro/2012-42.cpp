// https://www.csgraduates.com/study_methods/408quiz/2012/#42
#include <gtest/gtest.h>

typedef struct ListNode {
    char val;
    struct ListNode *next;
} ListNode;

ListNode *CreateList(char A[], int n) {
    ListNode *head = new ListNode{0, nullptr};
    ListNode *tail = head;
    for (int i = 0; i < n; ++i) {
        tail->next = new ListNode{A[i], nullptr};
        tail = tail->next;
    }
    return head;
}

ListNode *suffix(ListNode *L1, ListNode *L2) {
    ListNode *p1 = L1->next;
    ListNode *p2 = L2->next;
    ListNode *p3 = L1->next;
    ListNode *p4 = L2->next;

    while (p1 != nullptr && p2 != nullptr) {
        p1 = p1->next;
        p2 = p2->next;
    }

    int num = 0;
    if (p1 != nullptr) {
        while (p1 != nullptr) {
            num++;
            p1 = p1->next;
        }
        for (int i = 0; i < num; i++) {
            p3 = p3->next;
        }
    }

    if (p2 != nullptr) {
        while (p2 != nullptr) {
            num++;
            p2 = p2->next;
        }
        for (int i = 0; i < num; i++) {
            p4 = p4->next;
        }
    }

    ListNode *p = p3;

    while (p3 != nullptr && p4 != nullptr) {
        if (p3->val != p4->val) {
            p = p3->next;
        }
        p3 = p3->next;
        p4 = p4->next;
    }

    return p;
}

TEST(TestSuite, TestCase) {
    char str1[] = "loading";
    char str2[] = "being";
    ListNode *L1 = CreateList(str1, 7);
    ListNode *L2 = CreateList(str2, 5);
    ListNode *p = suffix(L1, L2);
    EXPECT_EQ(p->val, 'i');
}