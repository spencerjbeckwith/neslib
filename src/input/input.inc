; ====================
; neslib input module
; ====================

.ifndef INPUT_MODULE
INPUT_MODULE = 1

; Manually edit these lines to the segment names your linker will use:

.define INPUT_SEGMENT_ZP    "ZEROPAGE"
.define INPUT_SEGMENT_CODE  "CODE"

; Configuration: set via -D or edit here
.ifndef INPUT_PLAYERS
INPUT_PLAYERS   = 1 ; or 2
.endif
.ifndef INPUT_DPCM
INPUT_DPCM      = 0 ; or 1 if your game uses DPCM
.endif

; =============
; REQUIREMENTS
; =============
; - 4 bytes of zeropage RAM for 1-player config
; - 8 bytes of zeropage RAM for 2-player config

; ======
; USAGE
; ======
; Copy this file into your source, then .include it
; Also copy, assemble, and link (or also .include) input.s
; Call init_input on game start up
;   This sets A to 0, mangles X, and clears out the zero page variables
;   This is only necessary if your game doesn't reset RAM on reset
;   This can also be called to reset input state

; Call read_input once every frame
;   This mangles A
;   This only mangles X if INPUT_PLAYERS is 2
;   This only mangles Y if INPUT_DPCM is 1

; Use INPUT_IS_* macros to check input
;   Afterwards, Z = 0 if the button is held/pressed/released, 1 if not
;   Therefore, use bne to branch away if true, and beq to branch away if false
;   These macros all mangle A
; Example usage:
;   INPUT_IS_PRESSED BUTTON_START
;   beq @next
;   ; Start was pressed this frame
;   @next:
;   ; Continue
; A second argument can be provided to indicate player 2, if enabled:
;   INPUT_IS_RELEASED BUTTON_LEFT, 2

; You may also use the bit instruction to check the A or B buttons
; Example:
;   bit inputs_held
;   bmi @a_held
;   bpl @a_not_held
; Or:
;   bit inputs_held
;   bvs @b_held
;   bvc @b_not_held
; Add + 1 to the variable when checking for P2

; Symbols
.global init_input, read_input
.globalzp inputs_held, inputs_pressed, inputs_released

; Constants
BUTTON_RIGHT    = %00000001
BUTTON_LEFT     = %00000010
BUTTON_DOWN     = %00000100
BUTTON_UP       = %00001000
BUTTON_START    = %00010000
BUTTON_SELECT   = %00100000
BUTTON_B        = %01000000
BUTTON_A        = %10000000

; Assertions
.assert INPUT_PLAYERS = 1 .or INPUT_PLAYERS = 2, error, "INPUT_PLAYERS must be 1 or 2"
.assert INPUT_DPCM = 0 .or INPUT_DPCM = 1, error, "INPUT_DPCM must be 0 or 1"

; Macros
.macro _INPUT_CHECK array, name, button, player
    .if .blank({button})
        .error .concat(name, ": requires a button")
    .elseif .blank({player})
        lda array
        and #button
    .elseif player = 2 .and INPUT_PLAYERS = 1
        .error .concat(name, ": P2 is not enabled")
    .elseif player <> 1 .and player <> 2
        .error .concat(name, ": player must be 1 or 2")
    .else
        lda array + (player) - 1
        and #button
    .endif
.endmacro

.macro INPUT_IS_HELD button, player
    _INPUT_CHECK inputs_held, "INPUT_IS_HELD", button, player
.endmacro

.macro INPUT_IS_PRESSED button, player
    _INPUT_CHECK inputs_pressed, "INPUT_IS_PRESSED", button, player
.endmacro

.macro INPUT_IS_RELEASED button, player
    _INPUT_CHECK inputs_released, "INPUT_IS_RELEASED", button, player
.endmacro

.endif