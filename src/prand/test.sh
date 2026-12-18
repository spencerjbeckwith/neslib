#!/bin/sh
set -e
mkdir -p ../../build/prand
cd ../../build/prand

cc65 -t sim6502 -o test_prand.s ../../src/prand/test_prand.c
ca65 -t sim6502 -o test_prand.o test_prand.s
ca65 -t sim6502 -o prand.o ../../src/prand/prand.s -D PRAND_TEST
ld65 -t sim6502 -o test_prand.prg test_prand.o prand.o sim6502.lib
sim65 test_prand.prg
