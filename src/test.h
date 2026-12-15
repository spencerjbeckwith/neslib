#include <stdio.h>

typedef void (*test_fn)(void);

static int tests_passed;
static int tests_failed;
static unsigned char current_failed;
static test_fn test_setup;

#define CHECK(expr)                                                            \
    do {                                                                       \
        if (!(expr)) {                                                         \
            printf("    line %d: %s\n", __LINE__, #expr);                      \
            current_failed = 1;                                                \
            return;                                                            \
        }                                                                      \
    } while (0)

static void test(const char *name, test_fn fn) {
    current_failed = 0;
    if (test_setup) {
        test_setup();
    }
    fn();
    if (current_failed) {
        printf("FAIL: %s\n", name);
        tests_failed++;
    } else {
        printf("pass: %s\n", name);
        tests_passed++;
    }
}

static int test_summary(void) {
    printf("%d passed, %d failed\n", tests_passed, tests_failed);
    return tests_failed != 0;
}