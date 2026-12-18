#include <stdint.h>
#include <stdio.h>

#include "../test.h"

extern unsigned short seed;

#pragma zpsym("seed")

uint8_t prand(void);

uint32_t count;
uint16_t hits[256];
uint16_t i;

static void cycle_length(void) {
    seed = 0x1234;
    count = 0;
    do {
        prand();
        count++;
    } while (seed != 0x1234 && count <= 65536UL);
    CHECK(count == 65535UL);
}

static void distribution(void) {
    seed = 0x6543;
    for (i = 0; i < 256; i++) {
        hits[i] = 0;
    }
    for (count = 0; count < 65535UL; count++) {
        hits[prand()]++;
    }
    CHECK(hits[0] == 255);
    for (i = 1; i < 256; i++) {
        CHECK(hits[i] == 256);
    }
}

static void zero_seed(void) {
    seed = 0;
    prand();
    CHECK(seed == 0);
}

int main(void) {
    test("cycles through all seeds", cycle_length);
    test("results are distributed evenly", distribution);
    test("zero seed never changes", zero_seed);
    return test_summary();
}