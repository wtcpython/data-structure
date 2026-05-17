#include <gtest/gtest.h>
#include <utility>
#include <vector>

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

void simple_sort(LinkList &L) {
    LNode *p = L->next;
    while (p->next != NULL) {
        LNode *min = p;
        LNode *q = p->next;
        while (q != NULL) {
            if (q->data < min->data) {
                min = q;
            }
            q = q->next;
        }
        if (min != p) {
            std::swap(min->data, p->data);
        }
        p = p->next;
    }
}

static std::vector<int> ToVector(LinkList L) {
    std::vector<int> values;
    for (LNode *p = L->next; p != NULL; p = p->next) {
        values.push_back(p->data);
    }
    return values;
}

static void DestroyList(LinkList &L) {
    if (L == NULL)
        return;
    LNode *p = L;
    while (p != NULL) {
        LNode *next = p->next;
        free(p);
        p = next;
    }
    L = NULL;
}

TEST(ListTest, InitListCreatesHeadNode) {
    LinkList L = NULL;
    InitList(L);

    ASSERT_NE(L, nullptr);
    EXPECT_EQ(L->next, nullptr);

    DestroyList(L);
}

TEST(ListTest, InsertListBuildsSequenceInOrder) {
    LinkList L = NULL;
    InitList(L);
    int arr[] = {3, 1, 4, 1, 5};

    InsertList(L, arr, 5);

    std::vector<int> expected = {3, 1, 4, 1, 5};
    EXPECT_EQ(ToVector(L), expected);

    DestroyList(L);
}

TEST(ListTest, InsertListWithZeroLengthKeepsEmptyList) {
    LinkList L = NULL;
    InitList(L);

    InsertList(L, nullptr, 0);

    EXPECT_TRUE(ToVector(L).empty());

    DestroyList(L);
}

TEST(SimpleSortTest, SingleElementListRemainsUnchanged) {
    LinkList L = NULL;
    InitList(L);
    int arr[] = {42};
    InsertList(L, arr, 1);

    simple_sort(L);

    std::vector<int> expected = {42};
    EXPECT_EQ(ToVector(L), expected);

    DestroyList(L);
}