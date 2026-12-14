#include <stdio.h>
#include <assert.h>

extern unsigned char event_timer[EVENT_COUNT];
extern unsigned char event_high[EVENT_COUNT];
extern unsigned char event_low[EVENT_COUNT];
extern unsigned char event_data[EVENT_COUNT];

void init_events(void);
void run_events(void);

int i;

void test_init_events(void) {
    for (i = 0; i < EVENT_COUNT; i++) {
        event_timer[i] = 1;
        event_high[i] = 1;
        event_low[i] = 1;
        event_data[i] = 1;
    }
    init_events();
    for (i = 0; i < EVENT_COUNT; i++) {
        assert(event_timer[i] == 0);
        assert(event_high[i] == 0);
        assert(event_low[i] == 0);
        assert(event_data[i] == 0);
    }
}

void test_run_events(void) {
    // ...
}

int main(void) {
    printf("Testing with %d event slots...\n", EVENT_COUNT);
    test_init_events();
    test_run_events();
    printf("All checks passed!\n");
    return 0;
}