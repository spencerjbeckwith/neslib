#include <stdio.h>
#include <assert.h>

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
    // Confirm: does add_event return A, or is X used too?
    // TODO tests:
    // - Add events to fill slots, in order with the right bytes
    // - Fill all slots, confirm next event returns 255
    // - Add event with timer at 0, confirm returns 255
}

void test_run_events(void) {
    // TODO tests:
    // - event with N timer fires on exactly the Nth run_events call
    // - callback receives the right data byte
    // - timer is 0 after event fires
    // - different events with timers fire once each
}

int main(void) {
    printf("Testing with %d event slots...\n", EVENT_COUNT);
    test_init_events();
    test_add_event();
    init_events(); // Reset
    test_run_events();
    printf("All checks passed!\n");
    return 0;
}