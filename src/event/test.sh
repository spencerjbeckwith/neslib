#!/bin/sh
set -e
mkdir -p ../../build/event
cd ../../build/event

EVENT_COUNT=${EVENT_COUNT:-8}
cc65 -t sim6502 -o test_event.s ../../src/event/test_event.c -D EVENT_COUNT=$EVENT_COUNT
ca65 -t sim6502 -o test_event.o test_event.s
ca65 -t sim6502 -o event.o ../../src/event/event.s -D EVENT_TEST -D EVENT_COUNT=$EVENT_COUNT
ld65 -t sim6502 -o test_event.prg test_event.o event.o sim6502.lib
sim65 test_event.prg
