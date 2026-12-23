#!/bin/sh
set -e
mkdir -p ../../build/state
cd ../../build/state

cc65 -t sim6502 -o test_state.s ../../src/state/test_state.c
ca65 -t sim6502 -o test_state.o test_state.s
ca65 -t sim6502 -o state.o ../../src/state/state.s -D STATE_TEST -D MACHINE_COUNT=4
ld65 -t sim6502 -o test_state.prg test_state.o state.o sim6502.lib
sim65 test_state.prg