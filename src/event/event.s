.include "event.inc"

.segment EVENT_SEGMENT_RAM

event_timer:    .res EVENT_COUNT
event_high:     .res EVENT_COUNT
event_low:      .res EVENT_COUNT
event_data:     .res EVENT_COUNT

.segment EVENT_SEGMENT_CODE

init_events:
    lda #$00
    ldx #EVENT_COUNT
@loop:
    sta event_timer, x
    sta event_high, x
    sta event_low, x
    sta event_data, x
    dex
    bpl @loop
    rts

run_events:
    ; TODO
    rts

add_event:
    ; TODO
    rts

.ifdef EVENT_TEST
.export _event_timer    := event_timer
.export _event_high     := event_high
.export _event_low      := event_low
.export _event_data     := event_data
.export _init_events    := init_events
.export _run_events     := run_events
.export _add_event      := add_event
.endif