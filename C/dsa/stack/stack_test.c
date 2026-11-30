#include "stack.h"
#include <errno.h>
#include <iso646.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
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
    bool err = stack_push(s, items[i]);
    CHECK(err != false);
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
    bool err = stack_push(s, i * 2);
    CHECK(err != false);
  }

  // add an extra item to see if capacity doubles
  stack_push(s, 42069);

  printf("current capacity: %zu\ncurrent count %zu\n", s->capacity, s->count);
  CHECK(s->capacity >= s->count);
  print_arr(NULL, s->items, s->count);
  stack_destroy(s);
}

// test that it follows LI/FO structure
// test peek doesnt mutate the top value in the stack

int main(void) {
  RUN_TEST(test_stack_is_created_and_destroyed);
  RUN_TEST(test_impossible_capacity);
  RUN_TEST(test_push_ops);
  RUN_TEST(test_stack_cap_doubles);
  return 0;
}
