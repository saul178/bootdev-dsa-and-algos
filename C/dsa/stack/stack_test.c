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

// test to see if the stack is created w/ default values and is destroyed
// without any memory leaks
static void test_stack_is_created_and_destroyed(void) {
  size_t capacities[] = {0, 1, 4, 8, 1000, 100000};
  size_t cap_len = sizeof(capacities) / sizeof(capacities[0]);

  for (size_t i = 0; i < cap_len; ++i) {
    Stack *s = stack_create(capacities[i]);
    CHECK(s != NULL);
    CHECK(stack_size(s) == 0);
    CHECK(stack_is_empty(s));
    stack_destroy(s);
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
// test that it follows LI/FO structure
// test peek doesnt mutate the top value in the stack
// test reached max capacity is doubled, when reached attempting to push.

int main(void) {
  RUN_TEST(test_stack_is_created_and_destroyed);
  RUN_TEST(test_impossible_capacity)
  return 0;
}
