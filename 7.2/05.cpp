#include <gtest/gtest.h>
#include <vector>

using namespace std;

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

int search(vector<int> &v, int value) {
    for (int i = 0; i < v.size() - 1; i++) {
        if (v[i] == value) {
            swap(v[i], v[i - 1]);
            return i - 1;
        }
    }
    return -1;
}

bool search(LinkList L, int value) {
    LNode *p = L;
    LNode *q = L->next;
    while (q != NULL) {
        if (q->data == value) {
            int temp = q->data;
            q->data = p->data;
            p->data = temp;
            return true;
        }
        p = p->next;
        q = q->next;
    }
    return false;
}

static vector<int> ToVector(LinkList L) {
    vector<int> result;
    LNode *p = L->next;
    while (p != NULL) {
        result.push_back(p->data);
        p = p->next;
    }
    return result;
}

TEST(SequenceStructure, FoundThenSwapWithPredecessor) {
    vector<int> v = {1, 2, 3, 4, 5};

    int pos = search(v, 3);

    EXPECT_EQ(pos, 1);
    EXPECT_EQ(v, (vector<int>{1, 3, 2, 4, 5}));
}

TEST(SequenceStructure, NotFoundKeepOriginalOrder) {
    vector<int> v = {1, 2, 3, 4, 5};

    int pos = search(v, 9);

    EXPECT_EQ(pos, -1);
    EXPECT_EQ(v, (vector<int>{1, 2, 3, 4, 5}));
}

TEST(LinkedStructure, FoundThenSwapWithPredecessor) {
    LinkList L;
    InitList(L);
    int arr[] = {1, 2, 3, 4, 5};
    InsertList(L, arr, 5);

    bool ok = search(L, 3);

    EXPECT_TRUE(ok);
    EXPECT_EQ(ToVector(L), (vector<int>{1, 3, 2, 4, 5}));
}

TEST(LinkedStructure, NotFoundKeepOriginalOrder) {
    LinkList L;
    InitList(L);
    int arr[] = {1, 2, 3, 4, 5};
    InsertList(L, arr, 5);

    bool ok = search(L, 9);

    EXPECT_FALSE(ok);
    EXPECT_EQ(ToVector(L), (vector<int>{1, 2, 3, 4, 5}));
}