#include "stack.h"
#include <assert.h>
#include <errno.h>
#include <limits.h>
#include <pthread.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Stack {
  int *items;
  size_t count;
  size_t capacity;
  pthread_mutex_t lock;
};

Stack *stack_create(size_t initial_capacity) {
  Stack *new_stack = malloc(sizeof(*new_stack));
  if (new_stack == NULL) {
    return NULL;
  }

  if (initial_capacity == 0) {
    initial_capacity = 1;
  }

  // the given capacity is impossible to do
  if (initial_capacity > SIZE_MAX / sizeof(*new_stack->items)) {
    errno = ENOMEM;
    free(new_stack);
    return NULL;
  }

  new_stack->items = malloc(initial_capacity * sizeof(*new_stack->items));
  if (new_stack->items == NULL) {
    free(new_stack);
    return NULL;
  }

  int err = pthread_mutex_init(&new_stack->lock, NULL);
  if (err != 0) {
    free(new_stack->items);
    free(new_stack);

    errno = err;
    return NULL;
  };

  new_stack->count = 0;
  new_stack->capacity = initial_capacity;
  return new_stack;
}

void stack_destroy(Stack *s) {
  if (s == NULL) {
    return;
  }

  int err = pthread_mutex_destroy(&s->lock);
  assert(err == 0);
  // (void)err;

  free(s->items);
  free(s);
}

bool stack_is_empty(Stack *s) {
  pthread_mutex_lock(&s->lock);
  bool result = s->count == 0;
  pthread_mutex_unlock(&s->lock);
  return result;
}

size_t stack_size(Stack *s) {
  pthread_mutex_lock(&s->lock);
  size_t size = s->count;
  pthread_mutex_unlock(&s->lock);
  return size;
}

bool stack_push(Stack *s, int item) {
  // reached max capacity so we need to double it.
  pthread_mutex_lock(&s->lock);
  if (s->count >= s->capacity) {
    size_t new_capacity = s->capacity * 2;
    int *new_s = realloc(s->items, new_capacity * sizeof(*s->items));

    if (new_s == NULL) {
      pthread_mutex_unlock(&s->lock);
      return false;
    }

    s->items = new_s;
    s->capacity = new_capacity;
  }

  // NOTE: could be an error here in terms of indexing
  // check that the item pushed in is at the top of the stack
  s->items[s->count] = item;
  s->count++;
  pthread_mutex_unlock(&s->lock);

  return true;
}

bool stack_pop(Stack *s, int *out) {
  pthread_mutex_lock(&s->lock);

  if (s->count == 0) {
    pthread_mutex_unlock(&s->lock);
    return false;
  }

  *out = s->items[s->count - 1];
  s->items[s->count - 1] = 0;
  s->count--;
  pthread_mutex_unlock(&s->lock);

  return true;
}

bool stack_peek(Stack *s, int *out) {
  pthread_mutex_lock(&s->lock);

  if (s->count == 0) {
    pthread_mutex_unlock(&s->lock);
    return false;
  }

  *out = s->items[s->count - 1];
  pthread_mutex_unlock(&s->lock);
  return true;
}
