#include "queue.h"
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

struct MyCircularQueue {
  int *buffer;
  int front;
  int rear;
  int capacity;
  int len;
};

MyCircularQueue *myCircularQueueCreate(int k) {
  if (k <= 0) {
    return NULL;
  }

  MyCircularQueue *q = malloc(sizeof(*q));
  if (!q) {
    return NULL;
  }

  q->buffer = malloc(k * sizeof(*q->buffer));
  if (!q->buffer) {
    free(q);
    return NULL;
  }

  q->front = 0;
  q->rear = 0;
  q->capacity = k;
  q->len = 0;
  return q;
}

bool myCircularQeueuEnQueue(MyCircularQueue *obj, int value) {
  if (obj->len == obj->capacity) {
    return false;
  }

  obj->buffer[obj->rear] = value;
  obj->rear = (obj->rear + 1) % obj->capacity;
  obj->len++;
  return true;
}

bool myCircularQeueuDeQueue(MyCircularQueue *obj) {
  if (obj->len == 0) {
    return false;
  }

  obj->front = (obj->front + 1) % obj->capacity;
  obj->len--;
  return true;
}

int myCircularQeueuFront(MyCircularQueue *obj) {
  if (obj->len == 0) {
    return -1;
  }

  return obj->buffer[obj->front];
}

int myCircularQeueuRear(MyCircularQueue *obj) {
  if (obj->len == 0) {
    return -1;
  }

  return obj->buffer[(obj->rear - 1 + obj->capacity) % obj->capacity];
}

bool myCircularQeueuIsEmpty(MyCircularQueue *obj) { return obj->len == 0; }

bool myCircularQeueuIsFull(MyCircularQueue *obj) {
  return obj->len == obj->capacity;
}

void myCircularQueueFree(MyCircularQueue *obj) {
  if (!obj) {
    return;
  }

  free(obj->buffer);
  free(obj);
}

struct MyQueue {
  int *in;
  int in_pos;
  int *out;
  int out_pos;
};

MyQueue *myQueueCreate() {
  MyQueue *obj = malloc(sizeof(*obj));
  if (!obj) {
    return NULL;
  }

  obj->in = calloc(100, sizeof(*obj->in));
  obj->out = calloc(100, sizeof(*obj->out));
  if (!obj->in || !obj->out) {
    free(obj);
    return NULL;
  }

  obj->in_pos = -1;
  obj->out_pos = -1;
  return obj;
}

void transfer(MyQueue *obj) {
  if (obj->out_pos > -1) {
    return;
  }

  while (obj->in_pos >= 0) {
    obj->out_pos++;
    obj->out[obj->out_pos] = obj->in[obj->in_pos];
    obj->in_pos--;
  }
}

void myQueuePush(MyQueue *obj, int x) {
  obj->in_pos++;
  obj->in[obj->in_pos] = x;
}

int myQueuePop(MyQueue *obj) {
  transfer(obj);
  int val = obj->out[obj->out_pos];
  obj->out_pos--;

  return val;
}

int myQueuePeek(MyQueue *obj) {
  transfer(obj);
  return obj->out[obj->out_pos];
}

bool myQueueEmpty(MyQueue *obj) { return obj->in_pos < 0 && obj->out_pos < 0; }

void myQueueFree(MyQueue *obj) {
  if (!obj) {
    return;
  }

  free(obj->out);
  free(obj->in);
  free(obj);
}
