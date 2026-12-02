#include "stack.h"
#include <errno.h>
#include <iso646.h>
#include <pthread.h>
#include <stdatomic.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define NTHREADS 8
#define PER_THREAD 10000
#define TOTAL (NTHREADS * PER_THREAD)

static atomic_int fails;

#define CHECK(cond)                                                            \
  do {                                                                         \
    if (!(cond)) {                                                             \
      fprintf(stderr, "FAIL %s: @line %d: \"%s\"\n", __FILE__, __LINE__,       \
              #cond);                                                          \
      atomic_fetch_add(&fails, 1);                                             \
    }                                                                          \
  } while (0)

#define RUN_TEST(fn)                                                           \
  do {                                                                         \
    int before = atomic_load(&fails);                                          \
    fprintf(stderr, "RUN %s\n", #fn);                                          \
    fn();                                                                      \
    if (atomic_load(&fails) == before)                                         \
      fprintf(stderr, "PASS %s\n", #fn);                                       \
    else                                                                       \
      fprintf(stderr, "FAIL %s\n", #fn);                                       \
  } while (0)
;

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
  CHECK(peeked == items[items_len - 1] && peeked == s->items[s->count - 1]);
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
typedef struct {
  Stack *s;
  int id;
} Arg;

static pthread_barrier_t start_line;

static void *pusher(void *p) {
  Arg *a = p;
  pthread_barrier_wait(&start_line);
  for (int i = 0; i < PER_THREAD; ++i) {
    CHECK(stack_push(a->s, a->id * PER_THREAD + i));
  }
  return NULL;
}

static void test_stack_concurrency(void) {
  Stack *s = stack_create(1);
  CHECK(s != NULL);

  pthread_barrier_init(&start_line, NULL, NTHREADS);
  pthread_t thread[NTHREADS];
  Arg args[NTHREADS];
  for (int i = 0; i < NTHREADS; ++i) {
    args[i] = (Arg){s, i};
    CHECK(pthread_create(&thread[i], NULL, pusher, &args[i]) == 0);
  }

  for (int i = 0; i < NTHREADS; ++i) {
    pthread_join(thread[i], NULL);
  }

  CHECK(stack_size(s) == (size_t)TOTAL);
  pthread_barrier_destroy(&start_line);
  stack_destroy(s);
}

static atomic_int seen[TOTAL];

static void *push_pop_worker(void *p) {
  Arg *a = p;
  pthread_barrier_wait(&start_line);
  for (int i = 0; i < PER_THREAD; ++i) {
    CHECK(stack_push(a->s, a->id * PER_THREAD + i));

    int popped = -1;
    bool ok = stack_pop(a->s, &popped);
    CHECK(ok);

    if (popped >= 0 && popped < TOTAL) {
      atomic_fetch_add(&seen[popped], 1);
    } else {
      CHECK(!"popped a value that was never pushed");
    }
  }
  return NULL;
}

static void test_stack_lifo_concurrency(void) {
  Stack *s = stack_create(1);
  CHECK(s != NULL);

  pthread_barrier_init(&start_line, NULL, NTHREADS);
  pthread_t thread[NTHREADS];
  Arg args[NTHREADS];

  for (int i = 0; i < NTHREADS; ++i) {
    args[i] = (Arg){s, i};
    CHECK(pthread_create(&thread[i], NULL, push_pop_worker, &args[i]) == 0);
  }

  for (int i = 0; i < NTHREADS; ++i) {
    pthread_join(thread[i], NULL);
  }

  CHECK(stack_is_empty(s));
  CHECK(stack_size(s) == 0);
  for (int v = 0; v < TOTAL; ++v) {
    CHECK(atomic_load(&seen[v]) == 1);
  }

  pthread_barrier_destroy(&start_line);
  stack_destroy(s);
}

int main(void) {
  RUN_TEST(test_stack_is_created_and_destroyed);
  RUN_TEST(test_impossible_capacity);
  RUN_TEST(test_push_ops);
  RUN_TEST(test_stack_cap_doubles);
  RUN_TEST(test_peek_doesnt_mutate);
  RUN_TEST(test_stack_lifo_ops);
  RUN_TEST(test_stack_concurrency);
  RUN_TEST(test_stack_lifo_concurrency);
  return atomic_load(&fails) == 0 ? 0 : 1;
}
