#include <stdint.h>
#include <stdio.h>

#include "../test.h"

void init_states(void);
void start_machine(uint8_t slot_and_state);
void change_state(uint16_t slot_and_state);
void run_machine(uint8_t slot);
void stop_machine(uint8_t slot);

uint16_t combine(uint8_t slot, uint8_t state) {
    // For these routines, slot goes as A (low byte) and state as X (high byte)
    return ((uint16_t)state << 8) | slot;
}

int main(void) {
    // TODO
    return test_summary();
}