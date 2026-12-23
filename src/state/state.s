.include "state.inc"

.ifdef STATE_TEST
    .define STATE_SEGMENT_ZP    "ZEROPAGE"
    .define STATE_SEGMENT_RAM   "BSS"
    .define STATE_SEGMENT_CODE  "CODE"
.else
    .define STATE_SEGMENT_ZP    "NESLIB_ZP"
    .define STATE_SEGMENT_RAM   "NESLIB_RAM"
    .define STATE_SEGMENT_CODE  "NESLIB_CODE"
.endif

.segment STATE_SEGMENT_ZP : zeropage

; todo

.segment STATE_SEGMENT_RAM

; todo

.segment STATE_SEGMENT_CODE

init_states:
    ; No arguments
    ; todo
    rts

start_machine:
    ; Pass the slot index in A, initial state in X
    ; todo
    rts

change_state:
    ; Pass the slot index in A, new state in X
    ; todo
    rts

run_machine:
    ; Pass the slot index in A
    ; todo
    rts

stop_machine:
    ; Pass the slot index in A
    ; todo
    rts

.ifdef STATE_TEST
    .export _init_states   := init_states
    .export _start_machine := start_machine
    .export _change_state  := change_state
    .export _run_machine   := run_machine
    .export _stop_machine  := stop_machine
.endif