#define MaxSize 10
typedef struct {
    int data[MaxSize];
    int front, rear;
    int tag;
} SqQueue;

void InitQueue(SqQueue &Q) { Q.rear = Q.front = 0; }

bool EnQueue(SqQueue &Q, int x) {
    if ((Q.rear == Q.front) && Q.tag == 1) {
        return false;
    }
    Q.data[Q.rear] = x;
    Q.rear = (Q.rear + 1) % MaxSize;
    Q.tag = 1;
    return true;
}

bool DeQueue(SqQueue &Q, int &x) {
    if ((Q.rear == Q.front) && Q.tag == 0) {
        return false;
    }
    x = Q.data[Q.front];
    Q.front = (Q.front + 1) % MaxSize;
    Q.tag = 0;
    return true;
}
