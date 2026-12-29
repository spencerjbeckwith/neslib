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

sm_table:  .res 2
sm_launch: .res 2
sm_temp:   .res 1

.segment STATE_SEGMENT_RAM

current_state:   .res SM_SLOTS
next_state:      .res SM_SLOTS
sm_logic_low:    .res SM_SLOTS
sm_logic_high:   .res SM_SLOTS
sm_cleanup_low:  .res SM_SLOTS
sm_cleanup_high: .res SM_SLOTS
sm_routines:     .res SM_SLOTS * 2

.segment STATE_SEGMENT_CODE

init_states:
    ; No arguments, mangles A and X
    lda #$ff
    ldx #SM_SLOTS - 1
@more_slots:
    sta current_state, x
    sta next_state, x
    dex
    bpl @more_slots
    rts

start_machine:
    ; Pass the slot index in X, initial state in A, pointer to the routines table in zeropage sm_table
    ; Mangles A and X
    sta next_state, x

    ; Multiply X by 2 to index the 16-bit pointer
    txa
    asl
    tax

    ; Set pointer to our state's routines
    lda sm_table
    sta sm_routines, x
    lda sm_table + 1
    sta sm_routines + 1, x

    ; Don't set logic or cleanup here, those pointers change with the active state
    ; run_machine is what actually invokes init and cleanup
    rts

run_machine:
    ; Pass the slot index in A
    ; Mangles A, X, and Y
    tax

    ; Does our state need to transition?
    lda next_state, x
    bpl @new_state
@logic:
    lda current_state, x
    bpl :+
    rts
    :

    ; Machine in this slot is active, with no state change
    ; Jump using the cached logic pointer
    lda sm_logic_low, x
    sta sm_launch
    lda sm_logic_high, x
    sta sm_launch + 1 
    jmp (sm_launch)

@restore_slot:
    pla
    tax ; Restore slot so we can start logic
    jmp @logic

@new_state:
    ; State is changing! Here's what has to happen:
    ; 1. Cleanup old state, using cached pointer, if current state is set
    ; 2. Init new state
    ; 3. Jump to logic for the new state
    ; But these have to be done in reverse.

    ; Exit to the logic loop (above)
    txa
    pha ; Saving our slot
    lda #>(@restore_slot - 1)
    pha
    lda #<(@restore_slot - 1)
    pha

    ; X saves the slot, Y saves the new state * 6 (to look up addresses from sm_routines)
    lda next_state, x
    asl
    sta sm_launch
    asl
    adc sm_launch
    tay

    ; Use our launch as a scratchpad to look up from the real table in memory
    txa ; X *2 for 16 bit addresses
    asl
    tax
    lda sm_routines, x
    sta sm_launch
    lda sm_routines + 1, x
    sta sm_launch + 1
    txa
    lsr
    tax ; X back to slot

    ; Lookup and push the init address for the new state
    lda (sm_launch), y
    sec
    sbc #$01
    sta sm_temp
    iny
    lda (sm_launch), y
    sbc #$00
    pha ; High
    lda sm_temp
    pha ; Low

    ; See if we have a current state, and if not, skip cleanup
    lda current_state, x
    bmi @no_cleanup

    ; Load and push the cached cleanup address for the old state
    ; 1 has already been subtracted
    lda sm_cleanup_high, x
    pha
    lda sm_cleanup_low, x
    pha

@no_cleanup:
    ; Save logic pointer for the new state
    iny
    lda (sm_launch), y
    sta sm_logic_low, x
    iny
    lda (sm_launch), y
    sta sm_logic_high, x

    ; Save cleanup pointer (minus one!) for the new state
    iny
    lda (sm_launch), y
    sec
    sbc #$01
    sta sm_cleanup_low, x
    iny
    lda (sm_launch), y
    sbc #$00
    sta sm_cleanup_high, x

    ; Done!
    lda next_state, x
    sta current_state, x
    lda #$ff
    sta next_state, x
    rts

stop_machine:
    ; Pass the slot index in A
    ; Mangles A, X, and Y
    tax

    ; Do we have a current state?
    lda current_state, x
    bmi @done ; No, skip to unsetting state

    ; Otherwise, push our cleanup address
    lda sm_cleanup_high, x
    pha
    lda sm_cleanup_low, x
    pha

@done:
    ; Unset the states for this slot
    lda #$ff
    sta current_state, x
    sta next_state, x
    rts

.ifdef STATE_TEST
    .export _sm_table        := sm_table
    .export _current_state   := current_state
    .export _next_state      := next_state
    .export _sm_logic_low    := sm_logic_low
    .export _sm_logic_high   := sm_logic_high
    .export _sm_cleanup_low  := sm_cleanup_low
    .export _sm_cleanup_high := sm_cleanup_high
    .export _sm_routines     := sm_routines
    .export _init_states     := init_states
    .export _start_machine   := start_machine
    .export _run_machine     := run_machine
    .export _stop_machine    := stop_machine
.endif