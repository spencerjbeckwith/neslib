; ============================
; neslib state machine module
; ============================

.ifndef STATE_MODULE
STATE_MODULE = 1

; Your linker config must specify the following segments:
; - NESLIB_ZP
; - NESLIB_RAM
; - NESLIB_CODE

; Configuration: set via -D
.ifndef SM_SLOTS
SM_SLOTS = 1
.endif

; =============
; REQUIREMENTS
; =============
; - 5 bytes of zeropage RAM
; - 8 bytes of RAM for every state machine slot
; Up to 42 individual states per machine table, taking 6 bytes each

; ======
; USAGE
; ======
; See usage notes in README.md to download, assemble, and link modules
; Call init_states on game start up

; State machines run in separate slots, and each machine must be initialized,
; run, and stopped individually. The init, logic, and cleanup routine addresses
; for each state, stored in ROM, are provided via a pointer when the machine starts.

; To start a machine, use the START_MACHINE macro or call start_machine.
; Example usage:
;   START_MACHINE #$00, #STATE_IDLE, player_states
; Use constants for machine slots or state indexes

; Nothing runs until you use RUN_MACHINE:
;   RUN_MACHINE #$00
; Init and cleanup also does not run until the machine is run.
; Every active machine should be run every logic loop.

; Change a state for a slot with CHANGE_STATE:
;   CHANGE_STATE #$00, #STATE_RUNNING
; State changes are deferred to the next frame.

; Stop a machine to free its slot and be re-used:
;   STOP_MACHINE #$00

; Every subroutine in a state machine's table must end with rts.
; Each valid expected state should be six bytes: two each for init, logic, and cleanup addresses.
; For example:
;   .enum
;       PLAYER_IDLE
;       PLAYER_RUNNING
;       ; etc...
;   .endenum
;   
;   player_states:
;       .addr player_idle_init, player_idle_logic, no_op
;       .addr running_init, running_logic, running_cleanup
;
;   no_op:
;       rts

; This works as long as the states' orders align with the enum.
; As in the example, any no-op subroutine must still exit with an rts.
; Then:
;   START_MACHINE #PLAYER_SLOT, #PLAYER_IDLE, player_states
;   RUN_MACHINE #PLAYER_SLOT

; Symbols
.globalzp sm_table
.global next_state, current_state
.global init_states, start_machine, run_machine, stop_machine

; Assertions
.assert SM_SLOTS > 0 && SM_SLOTS <= 128, error, "SM_SLOTS must be between 1 and 128"

; Macros
.macro START_MACHINE slot, initial_state, routines_label
    lda #<(routines_label)
    sta sm_table
    lda #>(routines_label)
    sta sm_table + 1
    ldx slot
    lda initial_state
    jsr start_machine
.endmacro

.macro RUN_MACHINE slot
    lda slot
    jsr run_machine
.endmacro

.macro CHANGE_STATE slot, state
    .if .not (.blank({slot}) .or .blank({state}))
        ldx slot
        lda state
    .endif
    sta next_state, x
.endmacro

.macro STOP_MACHINE slot
    lda slot
    jsr stop_machine
.endmacro

.endif