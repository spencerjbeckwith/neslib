.include "event.inc"

.ifdef EVENT_TEST
    .define EVENT_SEGMENT_ZP    "ZEROPAGE"
    .define EVENT_SEGMENT_RAM   "BSS"
    .define EVENT_SEGMENT_CODE  "CODE"
.else
    .define EVENT_SEGMENT_ZP    "NESLIB_ZP"
    .define EVENT_SEGMENT_RAM   "NESLIB_RAM"
    .define EVENT_SEGMENT_CODE  "NESLIB_CODE"
.endif

.segment EVENT_SEGMENT_ZP : zeropage

add_event_time: .res 1
add_event_data: .res 1

.segment EVENT_SEGMENT_RAM

event_timer:    .res EVENT_COUNT
event_high:     .res EVENT_COUNT
event_low:      .res EVENT_COUNT
event_data:     .res EVENT_COUNT

.segment EVENT_SEGMENT_CODE

init_events:
    lda #$00
    sta add_event_time
    sta add_event_data
    ldx #EVENT_COUNT - 1
    @loop:
    sta event_timer, x
    sta event_high, x
    sta event_low, x
    sta event_data, x
    dex
    bpl @loop
    rts

run_events:
    ldx #$00
    @next_event:
    lda event_timer, x
    beq @to_next_event ; Slot is zero, and empty, skip to next slot
    dec event_timer, x ; Decrement time remaining...
    bne @to_next_event ; Now, if not zero, skip over firing this event.

    ; Event is about to fire!
    ; Save X
    txa
    pha

    ; Push exit address to the stack so we can rts back into this subroutine
    lda #>(@event_over - 1)
    pha
    lda #<(@event_over - 1)
    pha

    ; Push event subroutine address to the stack
    lda event_low, x
    sec
    sbc #$01
    tay
    lda event_high, x
    sbc #$00
    pha
    tya
    pha

    ; Put data byte in A. Event slot is already in X
    lda event_data, x
    rts ; Go!

    @event_over:
    ; Restore X
    pla
    tax

    @to_next_event:
    ; Are we done with all our event slots yet?
    inx
    cpx #EVENT_COUNT
    bne @next_event
    rts

add_event:
    ; Expects:
    ; - A to contain event address low byte
    ; - X to contain event address high byte
    ; - add_event_time (zp) to contain event time
    ; - add_event_data (zp) to contain event data
    ; Save A and X until we're ready to record them
    pha
    txa
    pha
    ldx #$00 ; X will track the slot we are attempting to insert at

    ; Ensure time is not 0
    lda add_event_time
    beq @add_event_failure

    @attempt_event_slot:
    lda event_timer, x
    beq @event_slot_found
    inx
    cpx #EVENT_COUNT
    bne @attempt_event_slot

    @add_event_failure:
    ; All events are full, or our time was set to 0. Don't add
    pla
    pla
    lda #$ff
    ldx #$00
    rts ; Quit this routine with 255 in A

    @event_slot_found:
    ; Got our empty slot, record all four bytes the event needs
    pla ; Originally X, address high byte
    sta event_high, x
    pla ; Originally A, address low byte
    sta event_low, x
    lda add_event_time
    sta event_timer, x
    lda add_event_data
    sta event_data, x
    ; Event is ready!
    txa ; Put X in A, so we return the slot we used
    ldx #$00
    rts

.ifdef EVENT_TEST
    .export _add_event_time := add_event_time
    .export _add_event_data := add_event_data
    .export _event_timer    := event_timer
    .export _event_high     := event_high
    .export _event_low      := event_low
    .export _event_data     := event_data
    .export _init_events    := init_events
    .export _run_events     := run_events
    .export _add_event      := add_event
.endif