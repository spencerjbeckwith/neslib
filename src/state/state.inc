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
; todo

; ======
; USAGE
; ======
; See usage notes in README.md to download, assemble, and link modules
; todo

; Symbols
; todo

; Assertions
.assert SM_SLOTS > 0, error, "SM_SLOTS must be greater than 0"

; Macros
; todo

.endif