#include <stdint.h>
#include <stdio.h>

#include "../test.h"

#ifndef EVENT_COUNT
#define EVENT_COUNT 8
#endif

extern unsigned char add_event_time, add_event_data;
extern unsigned char event_timer[EVENT_COUNT];
extern unsigned char event_high[EVENT_COUNT];
extern unsigned char event_low[EVENT_COUNT];
extern unsigned char event_data[EVENT_COUNT];

#pragma zpsym("add_event_time")
#pragma zpsym("add_event_data")

typedef void (*event_fn)(unsigned char data);

void init_events(void);
void run_events(void);
unsigned char add_event(event_fn fn);

int i;
unsigned char slot;

int fired_count;
unsigned char latest_data;

void reset(void) {
    fired_count = 0;
    latest_data = 0;
    add_event_time = 1;
    add_event_data = 0;
    init_events();
}

void event(unsigned char data) {
    fired_count++;
    latest_data = data;
}

void event2(unsigned char data) {
    event(data);
}

void event_recursive(unsigned char data) {
    event(data);
    add_event_time = data;
    add_event_data = data;
    add_event(event);
}

static void init_events_clears_ram(void) {
    add_event_time = 1;
    add_event_data = 2;
    for (i = 0; i < EVENT_COUNT; i++) {
        event_timer[i] = 1;
        event_high[i] = 1;
        event_low[i] = 1;
        event_data[i] = 1;
    }
    init_events();
    CHECK(add_event_time == 0);
    CHECK(add_event_data == 0);
    for (i = 0; i < EVENT_COUNT; i++) {
        CHECK(event_timer[i] == 0);
        CHECK(event_high[i] == 0);
        CHECK(event_low[i] == 0);
        CHECK(event_data[i] == 0);
    }
}

static void add_event_fills_slots(void) {
    for (i = 0; i < EVENT_COUNT; i++) {
        add_event_time = i + 1;
        add_event_data = i + 2;
        slot = add_event(event);
        CHECK(slot == i);
    }
    for (i = 0; i < EVENT_COUNT; i++) {
        CHECK(event_timer[i] == i + 1);
        CHECK(event_data[i] == i + 2);
        CHECK(event_low[i] == ((uintptr_t)event & 0xff));
        CHECK(event_high[i] == ((uintptr_t)event >> 8));
    }
}

static void add_events_slots_full(void) {
    add_event_time = 1;
    add_event_data = 1;
    for (i = 0; i < EVENT_COUNT; i++) {
        slot = add_event(event);
        CHECK(slot == i);
    }
    slot = add_event(event);
    CHECK(slot == 255);
}

static void add_events_invalid_time(void) {
    add_event_time = 0;
    add_event_data = 1;
    slot = add_event(event);
    CHECK(slot == 255);
}

static void run_events_fires(void) {
    add_event_data = 0;
    for (i = 0; i < EVENT_COUNT; i++) {
        add_event_time = i + 1;
        slot = add_event(event);
        CHECK(slot != 255);
    }
    fired_count = 0;
    for (i = 0; i < EVENT_COUNT; i++) {
        run_events();
        CHECK(fired_count == i + 1);
    }
}

static void run_events_data(void) {
    add_event_data = 0xa5;
    add_event_time = 2;
    latest_data = 0;
    fired_count = 0;
    slot = add_event(event);
    CHECK(slot != 255);
    add_event_data = 0xb5;
    add_event_time = 3;
    slot = add_event(event);
    CHECK(slot != 255);
    add_event_data = 0xc5;
    add_event_time = 4;
    slot = add_event(event);
    CHECK(slot != 255);
    run_events();
    CHECK(fired_count == 0);
    run_events();
    CHECK(fired_count == 1);
    CHECK(latest_data == 0xa5);
    run_events();
    CHECK(fired_count == 2);
    CHECK(latest_data == 0xb5);
    run_events();
    CHECK(fired_count == 3);
    CHECK(latest_data == 0xc5);
}

static void run_events_fire_once(void) {
    add_event_time = 1;
    fired_count = 0;
    slot = add_event(event);
    CHECK(slot != 255);
    run_events();
    CHECK(fired_count == 1);
    run_events();
    run_events();
    CHECK(fired_count == 1);
}

static void run_events_timer_zero(void) {
    add_event_time = 3;
    fired_count = 0;
    slot = add_event(event);
    CHECK(slot != 255);
    run_events();
    CHECK(event_timer[slot] == 2);
    run_events();
    CHECK(event_timer[slot] == 1);
    run_events();
    CHECK(event_timer[slot] == 0);
    run_events();
    CHECK(event_timer[slot] == 0);
}

static void run_events_different_pointers(void) {
    add_event_time = 2;
    slot = add_event(event);
    CHECK(slot == 0);
    CHECK(event_low[slot] == ((uintptr_t)event & 0xff));
    CHECK(event_high[slot] == ((uintptr_t)event >> 8));
    slot = add_event(event2);
    CHECK(slot == 1);
    CHECK(event_low[slot] == ((uintptr_t)event2 & 0xff));
    CHECK(event_high[slot] == ((uintptr_t)event2 >> 8));
    run_events();
    run_events();
    CHECK(fired_count == 2);
}

static void run_events_reuse(void) {
    add_event_time = 1;
    slot = add_event(event);
    CHECK(slot == 0);
    run_events();
    CHECK(fired_count == 1);
    slot = add_event(event);
    CHECK(slot == 0);
    run_events();
    CHECK(fired_count == 2);
}

static void run_events_recursive(void) {
    add_event_time = 1;
    add_event_data = 2;
    add_event(event_recursive);
    run_events();
    CHECK(fired_count == 1);
    run_events();
    run_events();
    CHECK(fired_count == 2);
}

static void run_events_recursive_prior_slot(void) {
    add_event_time = 1;
    add_event(event); // Occupy slot 0
    add_event_time = 2;
    add_event_data = 1;
    add_event(event_recursive); // Takes slot 1, then slot 0
    run_events();
    CHECK(fired_count == 1);
    run_events();
    CHECK(fired_count == 2);
    run_events();
    CHECK(fired_count == 3);
}

static void run_events_max_timer(void) {
    add_event_time = 0xff;
    add_event(event);
    while (add_event_time > 0) {
        CHECK(fired_count == 0);
        run_events();
        add_event_time--;
    }
    run_events();
    CHECK(fired_count == 1);
}

int main(void) {
    printf("Testing with %d event slots...\n", EVENT_COUNT);
    test_setup = reset;

    test("init_events clears RAM", init_events_clears_ram);

    test("add_events fills slots", add_event_fills_slots);
    test("add_events returns 255 when all slots full", add_events_slots_full);
    test("add_events returns 255 when time is invalid", add_events_invalid_time);

    test("run_events fires events", run_events_fires);
    test("run_events passes correct data bytes", run_events_data);
    test("run_events fires events only once each", run_events_fire_once);
    test("run_events resets timer to zero", run_events_timer_zero);
    test("run_events fires different event pointers", run_events_different_pointers);
    test("run_events reuses event slots", run_events_reuse);
    test("run_events fires recursive events", run_events_recursive);
    test("run_events fires recursive event set in a prior slot", run_events_recursive_prior_slot);
    test("run_events fires with maximum timer", run_events_max_timer);

    return test_summary();
}