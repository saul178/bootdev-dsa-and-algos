#ifndef MIN_STACK_H
#define MIN_STACK_H

typedef struct MinStack MinStack;

MinStack *minStackCreate(void);
void minStackFree(MinStack *obj);
void minStackPush(MinStack *obj, int val);
void minStackPop(MinStack *obj); // void, matches LeetCode
int minStackTop(MinStack *obj);
int minStackGetMin(MinStack *obj);

#endif
