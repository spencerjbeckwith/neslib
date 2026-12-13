#!/bin/sh
set -e
mkdir -p ../../build
cc65 -t sim6502 -O -o ../../build/test_input.s test_input.c
ca65 -t sim6502 -o ../../build/test_input.o ../../build/test_input.s

# A: 1P, no DPCM
ca65 -t sim6502 -o ../../build/input_a.o input.s -D INPUT_TEST
ld65 -t sim6502 -o ../../build/test_input_a.prg ../../build/test_input.o ../../build/input_a.o sim6502.lib
sim65 ../../build/test_input_a.prg "1P, no DPCM"

# B: 2P, no DPCM
ca65 -t sim6502 -o ../../build/input_b.o input.s -D INPUT_TEST -D INPUT_PLAYERS=2
ld65 -t sim6502 -o ../../build/test_input_b.prg ../../build/test_input.o ../../build/input_b.o sim6502.lib
sim65 ../../build/test_input_b.prg "2P, no DPCM"

# C: 1P, DPCM
ca65 -t sim6502 -o ../../build/input_c.o input.s -D INPUT_TEST -D INPUT_DPCM=1
ld65 -t sim6502 -o ../../build/test_input_c.prg ../../build/test_input.o ../../build/input_c.o sim6502.lib
sim65 ../../build/test_input_c.prg "1P, DPCM"

# D: 2P, DPCM
ca65 -t sim6502 -o ../../build/input_d.o input.s -D INPUT_TEST -D INPUT_PLAYERS=2 -D INPUT_DPCM=1
ld65 -t sim6502 -o ../../build/test_input_d.prg ../../build/test_input.o ../../build/input_d.o sim6502.lib
sim65 ../../build/test_input_d.prg "2P, DPCM"
