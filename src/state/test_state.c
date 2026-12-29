#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "../test.h"
#include "test_state.h"

#ifndef SM_SLOTS
#define SM_SLOTS 4
#endif

int i;

static const state_def states[] = {
    STATE_ROW(A),
    STATE_ROW(B),
    STATE_ROW(C),
    STATE_ROW(D),
};

static const state_def states2[] = {
    STATE_ROW(X),
    STATE_ROW(Y),
    STATE_ROW(Z),
};

// Assembly symbols
extern const state_def *sm_table;
#pragma zpsym("sm_table")

extern uint8_t current_state[SM_SLOTS];
extern uint8_t next_state[SM_SLOTS];
extern const state_def *sm_routines[SM_SLOTS];

void init_states(void);
void start_machine(uint16_t slot_and_state);
void run_machine(uint8_t slot);
void stop_machine(uint8_t slot);

static uint16_t combine(uint8_t slot, uint8_t state) {
    // For these routines, state goes as A (low byte) and slot as X (high byte)
    return ((uint16_t)slot << 8) | state;
}

// Shim replaces unnecessary assembly routine (save cycles on an rts)
static void change_state(uint16_t a) {
    next_state[a >> 8] = (uint8_t)(a);
}

static void reset(void) {
    sm_table = states;
    trace[0] = 0;
    on_init = NULL;
    on_logic = NULL;
    on_cleanup = NULL;
    init_states();
}

// Tests
static void test_init_states(void) {
    init_states();
    for (i = 0; i < SM_SLOTS; i++) {
        CHECK(current_state[i] == 0xff);
        CHECK(next_state[i] == 0xff);
    }
}

static void test_start_machine(void) {
    for (i = 0; i < SM_SLOTS; i++) {
        start_machine(combine(i, SM_SLOTS - 1 - i));
    }
    for (i = 0; i < SM_SLOTS; i++) {
        CHECK(next_state[i] == SM_SLOTS - 1 - i);
        CHECK(sm_routines[i] == states);
    }
    CHECK_TRACE("");
}

static void test_run_machine(void) {
    start_machine(combine(0, STATE_A));
    run_machine(0);
    run_machine(0);
    run_machine(0);
    stop_machine(0);
    CHECK_TRACE("Ai Al Al Al Ac ");
}

static void test_run_machine_slots(void) {
    start_machine(combine(0, STATE_A));
    sm_table = states2;
    start_machine(combine(1, STATE_X));
    run_machine(0);
    run_machine(1);
    change_state(combine(0, STATE_B));
    run_machine(0);
    run_machine(1);
    change_state(combine(1, STATE_Y));
    run_machine(0);
    run_machine(1);
    stop_machine(0);
    run_machine(1);
    stop_machine(1);
    CHECK_TRACE("Ai Al Xi Xl Ac Bi Bl Xl Bl Xc Yi Yl Bc Yl Yc ");
}

static void test_change_state(void) {
    start_machine(combine(1, STATE_A));
    run_machine(1);
    CHECK_TRACE("Ai Al ");
    change_state(combine(1, STATE_B));
    run_machine(1);
    CHECK_TRACE("Ai Al Ac Bi Bl ");
    change_state(combine(1, STATE_C));
    run_machine(1);
    CHECK_TRACE("Ai Al Ac Bi Bl Bc Ci Cl ");
    change_state(combine(1, STATE_D));
    run_machine(1);
    CHECK_TRACE("Ai Al Ac Bi Bl Bc Ci Cl Cc Di Dl ");
    change_state(combine(1, STATE_A));
    run_machine(1);
    stop_machine(1);
    CHECK_TRACE("Ai Al Ac Bi Bl Bc Ci Cl Cc Di Dl Dc Ai Al Ac ");
}

static void change_deferred(void) {
    on_logic = NULL;
    change_state(combine(2, STATE_D));
}

static void test_change_state_deferred(void) {
    on_logic = change_deferred;
    start_machine(combine(2, STATE_A));
    run_machine(2);
    run_machine(2);
    run_machine(2);
    CHECK_TRACE("Ai Al Ac Di Dl Dl ");
}

static void test_change_state_current(void) {
    start_machine(combine(0, STATE_D));
    run_machine(0);
    change_state(combine(0, STATE_D));
    run_machine(0);
    CHECK_TRACE("Di Dl Dc Di Dl ");
}

static void test_stop_machine(void) {
    start_machine(combine(0, STATE_A));
    run_machine(0);
    run_machine(0);
    stop_machine(0);
    run_machine(0);
    run_machine(0);
    CHECK(current_state[0] == 0xff);
    CHECK(next_state[0] == 0xff);
    CHECK_TRACE("Ai Al Al Ac ");
}

static void test_stop_first_run(void) {
    start_machine(combine(0, STATE_A));
    stop_machine(0);
    run_machine(0);
    CHECK_TRACE("");
}

static void test_running_machine(void) {
    start_machine(combine(0, STATE_A));
    run_machine(0);
    start_machine(combine(0, STATE_A));
    run_machine(0);
    start_machine(combine(0, STATE_B));
    run_machine(0);
    CHECK_TRACE("Ai Al Ac Ai Al Ac Bi Bl ");
}

static void test_replaced_table(void) {
    start_machine(combine(0, STATE_A));
    run_machine(0);
    sm_table = states2;
    start_machine(combine(0, STATE_X));
    run_machine(0);
    CHECK_TRACE("Ai Al Ac Xi Xl ");
}

static void test_stop_replaced_table(void) {
    start_machine(combine(0, STATE_A));
    run_machine(0);
    sm_table = states2;
    start_machine(combine(0, STATE_X));
    stop_machine(0);
    run_machine(0);
    CHECK_TRACE("Ai Al Ac ");
}

// Run
int main(void) {
    printf("Testing with %d state machine slots...\n", SM_SLOTS);
    test_setup = reset;
    test("init_states unsets all machines", test_init_states);
    test("start_machine initializes correct slot and state", test_start_machine);
    test("run_machine runs routines in correct order", test_run_machine);
    test("run_machine slots operate independently", test_run_machine_slots);
    test("change_state changes state", test_change_state);
    test("change_state during logic is deferred", test_change_state_deferred);
    test("change_state re-initializes the current state", test_change_state_current);
    test("stop_machine cleans up", test_stop_machine);
    test("stopping before the first run", test_stop_first_run);
    test("starting a running machine re-initializes the current state", test_running_machine);
    test("starting a running machine with a new table replaces it", test_replaced_table);
    test("stopping a started machine with a replaced table doesn't run the new state", test_stop_replaced_table);
    return test_summary();
}