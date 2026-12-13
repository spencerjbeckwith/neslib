#!/bin/sh
set -e
mkdir -p ../../build/input
cc65 -t sim6502 -O -o ../../build/input/test_input.s test_input.c
ca65 -t sim6502 -o ../../build/input/test_input.o ../../build/input/test_input.s

# A: 1P, no DPCM
ca65 -t sim6502 -o ../../build/input/input_a.o input.s -D INPUT_TEST
ld65 -t sim6502 -o ../../build/input/test_input_a.prg ../../build/input/test_input.o ../../build/input/input_a.o sim6502.lib
sim65 ../../build/input/test_input_a.prg "1P, no DPCM"

# B: 2P, no DPCM
ca65 -t sim6502 -o ../../build/input/input_b.o input.s -D INPUT_TEST -D INPUT_PLAYERS=2
ld65 -t sim6502 -o ../../build/input/test_input_b.prg ../../build/input/test_input.o ../../build/input/input_b.o sim6502.lib
sim65 ../../build/input/test_input_b.prg "2P, no DPCM"

# C: 1P, DPCM
ca65 -t sim6502 -o ../../build/input/input_c.o input.s -D INPUT_TEST -D INPUT_DPCM=1
ld65 -t sim6502 -o ../../build/input/test_input_c.prg ../../build/input/test_input.o ../../build/input/input_c.o sim6502.lib
sim65 ../../build/input/test_input_c.prg "1P, DPCM"

# D: 2P, DPCM
ca65 -t sim6502 -o ../../build/input/input_d.o input.s -D INPUT_TEST -D INPUT_PLAYERS=2 -D INPUT_DPCM=1
ld65 -t sim6502 -o ../../build/input/test_input_d.prg ../../build/input/test_input.o ../../build/input/input_d.o sim6502.lib
sim65 ../../build/input/test_input_d.prg "2P, DPCM"
