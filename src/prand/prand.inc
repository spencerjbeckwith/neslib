; ============================
; neslib pseudo-random module
; ============================

.ifndef PRAND_MODULE
PRAND_MODULE = 1

; Your linker config must specify the following segments:
; - NESLIB_ZP
; - NESLIB_CODE

; =============
; REQUIREMENTS
; =============
; - 2 bytes of zeropage RAM

; ======
; USAGE
; ======
; See usage notes in README.md to download, assemble, and link modules
; Set a non-zero 16-bit seed in the `seed` variable,
; Then `jsr prand` to get a pseudo-random value in A.
; Or, alternatively, use one of the macros below.
; These macros all have X percent chance of setting the carry flag.
; This means use bcs on success, or bcc on failure.
; Example:
;   RANDOM_25
;   bcs might_happen

; Symbols
.globalzp seed
.global prand

; Macros
.macro RANDOM_10
    jsr prand
    cmp #$e6
.endmacro

.macro RANDOM_25
    jsr prand
    cmp #$c0
.endmacro

.macro RANDOM_33
    jsr prand
    cmp #$ab
.endmacro

.macro RANDOM_50
    jsr prand
    cmp #$80
.endmacro

.macro RANDOM_66
    jsr prand
    cmp #$55
.endmacro

.macro RANDOM_75
    jsr prand
    cmp #$40
.endmacro

.macro RANDOM_90
    jsr prand
    cmp #$19
.endmacro

.endif