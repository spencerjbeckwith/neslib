; ====================
; neslib event module
; ====================

.ifndef EVENT_MODULE
EVENT_MODULE = 1

; Manually edit these lines to the segment names your linker will use:

.define EVENT_SEGMENT_RAM   "BSS"
.define EVENT_SEGMENT_CODE  "CODE"

; Configuration: set via -D or edit here
.ifndef EVENT_COUNT
EVENT_COUNT = 8
.endif

; =============
; REQUIREMENTS
; =============
; - 4 bytes of RAM for every event slot

; ======
; USAGE
; ======
; Copy this file into your source, then .include it
; Also copy, assembly, and link (or also .include) event.s
; Call init_event on game start up
;   This is only necessary if your game doesn't reset RAM on reset
;   This can also be called to reset event state

; Call run_events once every frame
;   This mangles all registers. It may kick off event subroutines
;   When the event code completes, the PC will return to the next instruction.

; TODO: event structure

; TODO: how to queue events, with example

; Symbols
.global init_events, run_events, add_event
.global event_timer, event_high, event_low, event_data

; Macros
; TODO

.endif