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

sm_table: .res 2

.segment STATE_SEGMENT_RAM

current_state: .res SM_SLOTS
next_state:    .res SM_SLOTS
sm_logic:    .res SM_SLOTS * 2
sm_cleanup:    .res SM_SLOTS * 2 ; -1 for rts
sm_routines:   .res SM_SLOTS * 2

.segment STATE_SEGMENT_CODE

init_states:
    ; No arguments
    ; todo
    rts

start_machine:
    ; Pass the slot index in A, initial state in X, pointer to the routines table in zeropage sm_table
    ; todo
    ; only set the routines and next state. next run_machine call actually runs init and logic
    ; leave current state alone, it should be updated in run_machine
    rts

change_state:
    ; Pass the slot index in A, new state in X
    ; todo
    rts

run_machine:
    ; Pass the slot index in A
    ; todo
    ; if next and current are ff, do nothing
    ; if next isn't $ff: do cleanup, then init, then logic, cache our logic and cleanup pointers
    ; make sure to push the pointers in reverse!
    ; if next is ff: do logic, using cached sm_logic
    rts

stop_machine:
    ; Pass the slot index in A
    ; todo
    ; use sm_cleanup with no table lookup, only if current isnt ff
    rts

.ifdef STATE_TEST
    .export _sm_table      := sm_table
    .export _current_state := current_state
    .export _next_state    := next_state
    .export _sm_logic      := sm_logic
    .export _sm_cleanup    := sm_cleanup
    .export _sm_routines   := sm_routines
    .export _init_states   := init_states
    .export _start_machine := start_machine
    .export _change_state  := change_state
    .export _run_machine   := run_machine
    .export _stop_machine  := stop_machine
.endif