#include <string.h>

typedef void (*state_fn)(void);
typedef struct {
    state_fn init, logic, cleanup;
} state_def;

static char trace[64];
static state_fn on_init;
static state_fn on_logic;
static state_fn on_cleanup;

static void record(const char *event) {
    if (strlen(trace) + strlen(event) < sizeof(trace)) {
        strcat(trace, event);
    }
}

#define STATE_HANDLERS(name)           \
    static void name##_init(void) {    \
        record(#name "i ");            \
        if (on_init) {                 \
            on_init();                 \
        }                              \
    }                                  \
    static void name##_logic(void) {   \
        record(#name "l ");            \
        if (on_logic) {                \
            on_logic();                \
        }                              \
    }                                  \
    static void name##_cleanup(void) { \
        record(#name "c ");            \
        if (on_cleanup) {              \
            on_cleanup();              \
        }                              \
    }

#define STATE_ROW(name) {name##_init, name##_logic, name##_cleanup}

#define CHECK_TRACE(expected)                     \
    do {                                          \
        if (strcmp(trace, expected) != 0) {       \
            printf("    trace: \"%s\"\n", trace); \
        }                                         \
        CHECK(strcmp(trace, expected) == 0);      \
    } while (0)

enum {
    STATE_A,
    STATE_B,
    STATE_C,
    STATE_D,
};

enum {
    STATE_X,
    STATE_Y,
    STATE_Z,
};

STATE_HANDLERS(A)
STATE_HANDLERS(B)
STATE_HANDLERS(C)
STATE_HANDLERS(D)
STATE_HANDLERS(X)
STATE_HANDLERS(Y)
STATE_HANDLERS(Z)