// i dont know how to make stuff generic in C lol
#include "min_stack.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#define MAX_SIZE 30000

bool is_valid(char *s) {
  size_t s_len = strlen(s);
  char *char_stack = malloc(sizeof(s_len));
  if (!char_stack) {
    return false;
  }

  int top = -1;
  bool ok = true;
  for (size_t i = 0; i < s_len; ++i) {
    char c = s[i];
    if (c == '(' || c == '{' || c == '[') {
      char_stack[++top] = c;
    }

    if (top < 0) {
      return false;
    }

    if ((c == ')' && char_stack[top] == '(') ||
        (c == '}' && char_stack[top] == '{') ||
        (c == ']' && char_stack[top] == '[')) {
      top--;
    }
  }

  free(char_stack);
  return top < 0;
}

struct MinStack {
  int *min_stack;
  int *stack;
  size_t stack_len;
  size_t stack_min_len;
};

MinStack *minStackCreate() {
  MinStack *new_min_stack = malloc(sizeof(*new_min_stack));
  if (!new_min_stack) {
    return NULL;
  }

  new_min_stack->stack = malloc(MAX_SIZE * sizeof(*new_min_stack->stack));
  new_min_stack->min_stack =
      malloc(MAX_SIZE * sizeof(*new_min_stack->min_stack));
  if (!new_min_stack->stack || !new_min_stack->min_stack) {
    free(new_min_stack);
    return NULL;
  }

  new_min_stack->stack_len = 0;
  new_min_stack->stack_min_len = 0;
  return new_min_stack;
}

void minStackPush(MinStack *obj, int val) {
  obj->stack_len++;
  obj->stack[obj->stack_len - 1] = val;

  if (obj->stack_min_len == 0 ||
      val <= obj->min_stack[obj->stack_min_len - 1]) {
    obj->stack_min_len++;
    obj->min_stack[obj->stack_min_len - 1] = val;
  }
}

void minStackPop(MinStack *obj) {
  int popped_stack = obj->stack[obj->stack_len - 1];
  int popped_min_stack = obj->min_stack[obj->stack_min_len - 1];
  obj->stack_len--;

  if (popped_stack == popped_min_stack) {
    obj->stack_min_len--;
  }
}

int minStackTop(MinStack *obj) { return obj->stack[obj->stack_len - 1]; }

int minStackGetMin(MinStack *obj) {
  return obj->min_stack[obj->stack_min_len - 1];
}

void minStackFree(MinStack *obj) {
  if (!obj) {
    return;
  }

  free(obj->stack);
  free(obj->min_stack);
  free(obj);
}

int evalRPN(char **tokens, int tokensSize) {
  int stack[tokensSize];
  int top = -1;

  for (size_t i = 0; i < tokensSize; ++i) {
    if (strcmp(tokens[i], "+") == 0) {
      stack[top - 1] = stack[top - 1] + stack[top];
      top--;
    } else if (strcmp(tokens[i], "-") == 0) {
      stack[top - 1] = stack[top - 1] - stack[top];
      top--;

    } else if (strcmp(tokens[i], "*") == 0) {
      stack[top - 1] = stack[top - 1] * stack[top];
      top--;

    } else if (strcmp(tokens[i], "/") == 0) {
      stack[top - 1] = stack[top - 1] / stack[top];
      top--;
    } else {
      top++;
      stack[top] = atoi(tokens[i]);
    }
  }

  return stack[0];
}

int *dailyTemperatures(int *temperatures, int temperaturesSize,
                       int *returnSize) {
  *returnSize = temperaturesSize;

  int *result = calloc(temperaturesSize, sizeof(*returnSize));
  if (!result) {
    free(result);
    *returnSize = 0;
    return NULL;
  }

  for (size_t i = 0; i < temperaturesSize; ++i) {
    result[i] = 0;
  }

  int stack[temperaturesSize];
  int top = -1;

  for (size_t i = 0; i < temperaturesSize; ++i) {
    while (top >= 0 && temperatures[i] > temperatures[stack[top]]) {
      size_t j = stack[top];
      top--;
      result[j] = i - j;
    }

    top++;
    stack[top] = i;
  }

  return result;
}
