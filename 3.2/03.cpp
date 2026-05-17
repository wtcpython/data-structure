#include <stack>

using namespace std;

#define MaxSize 10
typedef struct {
    stack<int> s1;
    stack<int> s2;
} SqQueue;

bool StackOverflow(stack<int> &S) { return S.size() == MaxSize; }

bool EnQueue(SqQueue &Q, int x) {
    if (StackOverflow(Q.s1) || StackOverflow(Q.s2)) {
        return false;
    }

    Q.s1.push(x);
    return true;
}

bool QueueEmpty(SqQueue &Q) { return (Q.s1.empty() && Q.s2.empty()); }

bool Dequeue(SqQueue &Q, int &x) {
    if (QueueEmpty(Q)) {
        return false;
    }

    if (Q.s2.empty()) {
        while (!Q.s1.empty()) {
            auto value = Q.s1.top();
            Q.s1.pop();
            Q.s2.push(value);
        }
    }

    x = Q.s2.top();
    Q.s2.pop();
    return true;
}
