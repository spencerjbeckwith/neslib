#include <assert.h>
#include <stdint.h>
#include <stdio.h>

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
    fired_count++;
    latest_data = data;
}

void event_recursive(unsigned char data) {
    add_event_time = data;
    add_event_data = data;
    add_event(event);
}

void test_init_events(void) {
    // Test: ensure all RAM is cleared
    add_event_time = 1;
    add_event_data = 2;
    for (i = 0; i < EVENT_COUNT; i++) {
        event_timer[i] = 1;
        event_high[i] = 1;
        event_low[i] = 1;
        event_data[i] = 1;
    }
    init_events();
    assert(add_event_time == 0);
    assert(add_event_data == 0);
    for (i = 0; i < EVENT_COUNT; i++) {
        assert(event_timer[i] == 0);
        assert(event_high[i] == 0);
        assert(event_low[i] == 0);
        assert(event_data[i] == 0);
    }
}

void test_add_event(void) {
    // Test: add events to fill slots, in order with the right bytes
    for (i = 0; i < EVENT_COUNT; i++) {
        add_event_time = i + 1;
        add_event_data = i + 2;
        slot = add_event(event);
        assert(slot == i);
    }
    for (i = 0; i < EVENT_COUNT; i++) {
        assert(event_timer[i] == i + 1);
        assert(event_data[i] == i + 2);
        assert(event_low[i] == ((uintptr_t)event & 0xff));
        assert(event_high[i] == ((uintptr_t)event >> 8));
    }
    init_events();

    // Test: Fill all slots, confirm the next event returns 255
    add_event_time = 1;
    add_event_data = 1;
    for (i = 0; i < EVENT_COUNT; i++) {
        slot = add_event(event);
        assert(slot == i);
    }
    slot = add_event(event);
    assert(slot == 255);
    init_events();

    // Test: Add event with timer at 0, confirm returns 255
    add_event_time = 0;
    add_event_data = 1;
    slot = add_event(event);
    assert(slot == 255);
    init_events();
}

void test_run_events(void) {
    // Test: event with N timer fires on exactly the Nth run_events call
    add_event_data = 0;
    for (i = 0; i < EVENT_COUNT; i++) {
        add_event_time = i + 1;
        slot = add_event(event);
        assert(slot != 255);
    }
    fired_count = 0;
    for (i = 0; i < EVENT_COUNT; i++) {
        run_events();
        assert(fired_count == i + 1);
    }
    init_events();

    // Test: callback receives the correct data byte
    add_event_data = 0xa5;
    add_event_time = 2;
    latest_data = 0;
    fired_count = 0;
    slot = add_event(event);
    assert(slot != 255);
    add_event_data = 0xb5;
    add_event_time = 3;
    slot = add_event(event);
    assert(slot != 255);
    add_event_data = 0xc5;
    add_event_time = 4;
    slot = add_event(event);
    assert(slot != 255);
    run_events();
    assert(fired_count == 0);
    run_events();
    assert(fired_count == 1);
    assert(latest_data == 0xa5);
    run_events();
    assert(fired_count == 2);
    assert(latest_data == 0xb5);
    run_events();
    assert(fired_count == 3);
    assert(latest_data == 0xc5);
    init_events();

    // Test: events fire only once
    add_event_time = 1;
    fired_count = 0;
    slot = add_event(event);
    assert(slot != 255);
    run_events();
    assert(fired_count == 1);
    run_events();
    run_events();
    assert(fired_count == 1);
    init_events();

    // Test: Timer stays at zero after events fire
    add_event_time = 3;
    fired_count = 0;
    slot = add_event(event);
    assert(slot != 255);
    run_events();
    assert(event_timer[slot] == 2);
    run_events();
    assert(event_timer[slot] == 1);
    run_events();
    assert(event_timer[slot] == 0);
    run_events();
    assert(event_timer[slot] == 0);
    init_events();

    // Test: events fire once each
    for (i = EVENT_COUNT; i > 0; i--) {
        add_event_time = i;
        slot = add_event(event);
        assert(slot != 255);
    }
    fired_count = 0;
    for (i = 0; i < EVENT_COUNT; i++) {
        run_events();
        assert(fired_count == i + 1);
    }
    run_events();
    assert(fired_count == EVENT_COUNT);
    init_events();

    // Test: different event pointers
    // TODO

    // Test: re-use a slot
    // TODO

    // Test: add an event from inside an event
    // TODO

    // Test: longest timer
    // TODO
}

int main(void) {
    printf("Testing with %d event slots...\n", EVENT_COUNT);
    test_init_events();
    test_add_event();
    test_run_events();
    printf("All checks passed!\n");
    return 0;
}