#include "stack.h"
#include <errno.h>
#include <iso646.h>
#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_THREADS 10
#define CHECK(cond)                                                            \
  do {                                                                         \
    if (!(cond)) {                                                             \
      fprintf(stderr, "FAIL %s: @line %d: \"%s\"\n", __FILE__, __LINE__,       \
              #cond);                                                          \
    }                                                                          \
  } while (0);

#define RUN_TEST(fn)                                                           \
  do {                                                                         \
    fprintf(stderr, "RUN %s\n", #fn);                                          \
    fn();                                                                      \
    fprintf(stderr, "PASS %s\n", #fn);                                         \
  } while (0);

struct Stack;

void print_arr(const char *msg, int *arr, size_t arr_len) {
  if (msg != NULL) {
    printf("%s", msg);
  }

  printf("[");
  for (size_t i = 0; i < arr_len; ++i) {
    printf("%d", arr[i]);
    if (i < arr_len - 1) {
      printf(", ");
    }
  }
  printf("]\n");
}

// test to see if the stack is created w/ default values and is destroyed
// without any memory leaks
static void test_stack_is_created_and_destroyed(void) {
  size_t capacities[] = {0, 1, 4, 8, 1000, 100000};
  size_t cap_len = sizeof(capacities) / sizeof(capacities[0]);

  for (size_t i = 0; i < cap_len; ++i) {
    Stack *stack_test = stack_create(capacities[i]);
    if (capacities[i] == 0) {
      CHECK(stack_test->capacity > 0);
    }

    CHECK(stack_test != NULL);
    CHECK(stack_size(stack_test) == 0);
    CHECK(stack_is_empty(stack_test));
    stack_destroy(stack_test);
  }
}

static void test_impossible_capacity(void) {
  errno = 0;
  Stack *s = stack_create(SIZE_MAX);
  CHECK(s == NULL);

  fprintf(stderr, "errno = %d (%s)\n", errno, strerror(errno));
}

// TODO:
// test push operations and pop operations
static void test_push_ops(void) {
  size_t initial_cap = 10;
  int items[] = {13, 4, 12, 4, 20, 69};
  size_t items_len = sizeof(items) / sizeof(items[0]);

  Stack *s = stack_create(initial_cap);
  CHECK(s != NULL);
  for (size_t i = 0; i < items_len; ++i) {
    bool ok = stack_push(s, items[i]);
    CHECK(ok != false);
  }

  // check all items exist from top down
  for (size_t i = s->count; i-- > 0;) {
    CHECK(s->items[i] == items[i]);
  }

  print_arr("stack_push() -> ", s->items, s->count);
  stack_destroy(s);
}
// test reached max capacity is doubled, attempting to push past capacity.
static void test_stack_cap_doubles(void) {
  size_t initial_cap = 5;
  size_t doubled_cap = initial_cap * 2;

  Stack *s = stack_create(initial_cap);
  CHECK(s != NULL);
  for (size_t i = 0; i < doubled_cap; ++i) {
    bool ok = stack_push(s, (int)i * 2);
    CHECK(ok != false);
  }

  // add an extra item to see if capacity doubles
  stack_push(s, 42069);

  printf("current capacity: %zu\ncurrent count %zu\n", s->capacity, s->count);
  CHECK(s->capacity >= s->count);
  print_arr(NULL, s->items, s->count);
  stack_destroy(s);
}

// test peek doesnt mutate the top value in the stack
static void test_peek_doesnt_mutate(void) {
  int items[] = {10, 9, 5, 4, 3};
  size_t items_len = sizeof(items) / sizeof(items[0]);

  Stack *s = stack_create(items_len);
  CHECK(s != NULL);
  for (size_t i = 0; i < items_len; ++i) {
    bool ok = stack_push(s, items[i]);
    CHECK(ok);
  }

  int peeked;
  bool ok = stack_peek(s, &peeked);
  CHECK(ok);

  // check that the peeked value wasnt mutated from the items array
  CHECK(peeked == s->items[s->count - 1]);
  stack_destroy(s);
}

static void test_stack_lifo_ops(void) {
  int items[] = {69, 420, 67, 3, 2, 1};
  size_t items_len = sizeof(items) / sizeof(items[0]);
  Stack *s = stack_create(items_len);
  CHECK(s != NULL);

  // pop on empty should return false for error.
  int popped;
  bool ok = stack_pop(s, &popped);
  CHECK(!ok);

  // push items to stack
  for (size_t i = 0; i < items_len; ++i) {
    bool push = stack_push(s, items[i]);
    CHECK(push);
  }

  // pop out 3 items then check if they were actually popped
  for (size_t i = 0; i < 3; ++i) {
    bool pop_3 = stack_pop(s, &popped);
    CHECK(pop_3);
    CHECK(items[(items_len - i) - 1] == popped);
  }

  // check if items were popped correctly and peek returns the most recent top
  // item
  int peeked;
  bool peek = stack_peek(s, &peeked);
  CHECK(peek);
  CHECK(s->items[s->count - 1] == peeked);

  // flush out the rest of the items and make stack empty.
  for (size_t i = s->count; i-- > 0;) {
    bool pop_all = stack_pop(s, &popped);
    CHECK(pop_all);
    CHECK(items[s->count] == popped);
  }

  CHECK(stack_is_empty(s) && stack_size(s) == 0);
  stack_destroy(s);
}

// TODO: final test is to do concurrency test
static void *test_stack_concurrency(void *arg) {
  RUN_TEST(test_stack_is_created_and_destroyed);
  RUN_TEST(test_impossible_capacity);
  RUN_TEST(test_push_ops);
  RUN_TEST(test_stack_cap_doubles);
  RUN_TEST(test_peek_doesnt_mutate);
  RUN_TEST(test_stack_lifo_ops);
  return NULL;
}

static int init_stack_threads(void) {
  pthread_t threads[MAX_THREADS];
  int thread_args[MAX_THREADS];
  int rc;

  for (size_t i = 0; i < MAX_THREADS; ++i) {
    thread_args[i] = i;
    rc = pthread_create(&threads[i], NULL, test_stack_concurrency,
                        (void *)&thread_args[i]);
    if (rc) {
      errno = 0;
      fprintf(stderr, "[ERROR] unable to create thread, %d : %s\n", errno,
              strerror(errno));
      return errno;
    }
  }

  for (size_t i = 0; i < MAX_THREADS; ++i) {
    pthread_join(threads[i], NULL);
  }
  return rc;
}

int main(void) {
  errno = 0;
  int err = init_stack_threads();
  if (err) {
    fprintf(stderr, "[ERROR] %d : %s\n", errno, strerror(errno));
    return err;
  }
  return 0;
}
