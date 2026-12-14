; ====================
; neslib event module
; ====================

.ifndef EVENT_MODULE
EVENT_MODULE = 1

; Manually edit these lines to the segment names your linker will use:

.define EVENT_SEGMENT_ZP    "ZEROPAGE"
.define EVENT_SEGMENT_RAM   "BSS"
.define EVENT_SEGMENT_CODE  "CODE"

; Configuration: set via -D or edit here
.ifndef EVENT_COUNT
EVENT_COUNT = 8
.endif

; =============
; REQUIREMENTS
; =============
; - 2 bytes of zeropage RAM
; - 4 bytes of RAM for every event slot

; ======
; USAGE
; ======
; Copy this file into your source, then .include it
; Also copy, assemble, and link (or also .include) event.s
; Call init_events on game start up
;   This is only necessary if your game doesn't reset RAM on reset
;   This can also be called to reset event state

; Call run_events once every frame
;   This mangles all registers. It may kick off event subroutines
;   When the event code completes, the PC will return to the next instruction.

; Call add_event to queue a new event
;   A and X should be set to the low/high byte of the subroutine to launch
;   ZP address (add_event_time and add_event_data) should have frames to fire, and a data byte, set
;   This mangles A and X. On return, A will contain the event slot if successful, or 255 if the add failed
;   The time for a new event must be at least 1
; Alternatively, call the ADD_EVENT macro:
; Example:
;   ADD_EVENT my_subroutine, #$10
;   ADD_EVENT my_subroutine_with_data, #$20, #$0f
; The data byte may optionally be left out, which will default the data to 0.

; Events added DURING other events may sometimes fire in the same frame, depending
; on what slot the event is added to. Only events that are added after run_events
; completes are guaranteed to fire on the next frame.

; Symbols
.globalzp add_event_time, add_event_data
.global init_events, run_events, add_event
.global event_timer, event_high, event_low, event_data

; Assertions
.assert EVENT_COUNT >= 1 .and EVENT_COUNT <= 128, error, "EVENT_COUNT must be 1 to 128"

; Macros
.macro ADD_EVENT label, time, data
    .if .xmatch({time}, {#0})
        .error "ADD_EVENT: time must not be 0"
    .endif
    .if .blank({label})
        .error "ADD_EVENT: requires a label"
    .elseif .blank({time})
        .error "ADD_EVENT: requires a time"
    .else
        lda time
        sta add_event_time
        .if .not .blank({data})
        lda data
        sta add_event_data
        .else
        lda #$00
        sta add_event_data
        .endif
        lda #<(label)
        ldx #>(label)
        jsr add_event
    .endif
.endmacro

.endif