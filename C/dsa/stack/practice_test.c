#include <stdio.h>
#include <stdbool.h>
#include <stddef.h>

#include "min_stack.h"

/* ---------- tiny test harness ---------- */

static int failures = 0;

#define EXPECT_EQ(got, want)                                                \
    do {                                                                    \
        int _g = (got), _w = (want);                                        \
        if (_g != _w) {                                                     \
            fprintf(stderr, "  FAIL: expected %d, got %d\n", _w, _g);       \
            failures++;                                                     \
        }                                                                   \
    } while (0)

/* ---------- step / case model ---------- */

typedef enum { OP_PUSH, OP_POP, OP_TOP, OP_GET_MIN } Op;

typedef struct {
    Op   op;
    int  arg;
    bool check;
    int  expected;
} Step;

#define PUSH(v)   { OP_PUSH,    (v), false, 0   }
#define POP()     { OP_POP,       0, false, 0   }
#define TOP_IS(e) { OP_TOP,       0, true,  (e) }
#define MIN_IS(e) { OP_GET_MIN,   0, true,  (e) }

typedef struct {
    const char *name;
    const Step *steps;
    size_t      len;
} Case;

#define NELEM(a) (sizeof(a) / sizeof((a)[0]))
#define CASE(nm, arr) { (nm), (arr), NELEM(arr) }

/* ---------- runner ---------- */

static void run_case(const Case *c) {
    int before = failures;
    MinStack *ms = minStackCreate();

    for (size_t i = 0; i < c->len; i++) {
        const Step *s = &c->steps[i];
        switch (s->op) {
            case OP_PUSH:    minStackPush(ms, s->arg); break;
            case OP_POP:     minStackPop(ms);          break;
            case OP_TOP:     if (s->check) EXPECT_EQ(minStackTop(ms),    s->expected); break;
            case OP_GET_MIN: if (s->check) EXPECT_EQ(minStackGetMin(ms), s->expected); break;
        }
    }

    minStackFree(ms);
    printf("[%s] %s\n", failures == before ? "PASS" : "FAIL", c->name);
}

/* ---------- run cases ---------- */

static const Step classic[] = {
    PUSH(-2), PUSH(0), PUSH(-3), MIN_IS(-3),
    POP(), TOP_IS(0), MIN_IS(-2),
};
static const Step single[] = {
    PUSH(5), TOP_IS(5), MIN_IS(5),
};
static const Step push_smaller[] = {
    PUSH(1), PUSH(0), MIN_IS(0), POP(), MIN_IS(1),
};
static const Step push_larger[] = {
    PUSH(0), PUSH(1), TOP_IS(1), MIN_IS(0),
};

/* ---------- submit cases ---------- */

/* Catches the strict-`<` bug: pushing duplicate mins must not collapse */
static const Step dup_mins[] = {
    PUSH(2), PUSH(2), MIN_IS(2), POP(), MIN_IS(2),
};
static const Step three_dup_mins[] = {
    PUSH(0), PUSH(0), PUSH(0), MIN_IS(0),
    POP(), MIN_IS(0), POP(), MIN_IS(0),
};
static const Step empty_reuse[] = {
    PUSH(1), POP(), PUSH(2), TOP_IS(2), MIN_IS(2),
};
static const Step interleaved[] = {
    PUSH(5), PUSH(3), PUSH(7), POP(),
    TOP_IS(3), MIN_IS(3), POP(), MIN_IS(5),
};
static const Step negatives[] = {
    PUSH(-2), PUSH(-1), MIN_IS(-2), PUSH(-3), MIN_IS(-3), POP(), MIN_IS(-2),
};
static const Step two_dup_mins[] = {
    PUSH(4), PUSH(2), PUSH(4), PUSH(2), MIN_IS(2),
    POP(), MIN_IS(2), POP(), POP(), MIN_IS(4),
};
static const Step increasing[] = {
    PUSH(1), PUSH(2), PUSH(3), MIN_IS(1),
    POP(), MIN_IS(1), POP(), MIN_IS(1),
};

/* ---------- entry point ---------- */

int main(void) {
    const Case run_cases[] = {
        CASE("classic example",                    classic),
        CASE("single element",                     single),
        CASE("push smaller updates min",           push_smaller),
        CASE("push larger leaves min alone",       push_larger),
    };
    const Case submit_cases[] = {
        CASE("duplicate minimums",                 dup_mins),
        CASE("three duplicate mins, pop two",      three_dup_mins),
        CASE("empty out then reuse",               empty_reuse),
        CASE("interleaved push/pop with top checks", interleaved),
        CASE("negative values",                    negatives),
        CASE("two duplicate mins, pop one at a time", two_dup_mins),
        CASE("monotonically increasing",           increasing),
    };

    for (size_t i = 0; i < NELEM(run_cases);    i++) run_case(&run_cases[i]);
    for (size_t i = 0; i < NELEM(submit_cases); i++) run_case(&submit_cases[i]);

    if (failures) {
        fprintf(stderr, "\n%d assertion(s) failed\n", failures);
        return 1;
    }
    printf("\nAll %zu cases passed\n", NELEM(run_cases) + NELEM(submit_cases));
    return 0;
}

