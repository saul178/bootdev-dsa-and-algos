#ifndef CIRCULAR_QUEUE_H
#define CIRCULAR_QUEUE_H
#include <stdbool.h>

typedef struct MyCircularQueue MyCircularQueue;

MyCircularQueue *myCircularQueueCreate(int k);

bool myCircularQeueuEnQueue(MyCircularQueue *obj, int value);

bool myCircularQeueuDeQueue(MyCircularQueue *obj);

int myCircularQeueuFront(MyCircularQueue *obj);

int myCircularQeueuRear(MyCircularQueue *obj);

bool myCircularQeueuIsEmpty(MyCircularQueue *obj);

bool myCircularQeueuIsFull(MyCircularQueue *obj);

void myCircularQueueFree(MyCircularQueue *obj);

#endif

#ifndef DOUBLE_STACK_QUEUE
#define DOUBLE_STACK_QUEUE
typedef struct MyQueue MyQueue;
MyQueue *myQueueCreate();

void myQueuePush(MyQueue *obj, int x);

int myQueuePop(MyQueue *obj);

int myQueuePeek(MyQueue *obj);

bool myQueueEmpty(MyQueue *obj);

void myQueueFree(MyQueue *obj);

#endif
