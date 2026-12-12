; ====================
; neslib input module
; ====================

.ifndef INPUT_MODULE
INPUT_MODULE = 1

; Manually edit these lines to the segment names your linker will use:

.define INPUT_SEGMENT_ZP    "ZEROPAGE"
.define INPUT_SEGMENT_CODE  "CODE"

; Configuration
INPUT_PLAYERS   = 1 ; or 2
INPUT_DPCM      = 0 ; Set to 1 if your game uses DPCM, and input must account for it

; ====================

; Symbols
.global read_input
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

; Macros
.macro INPUT_IS_HELD
; ...
.endmacro

.macro INPUT_IS_PRESSED
; ...
.endmacro

.macro INPUT_IS_RELEASED
; ...
.endmacro

.endif