.include "input.inc"

.ifdef INPUT_TEST
    .define INPUT_SEGMENT_ZP    "ZEROPAGE"
    .define INPUT_SEGMENT_CODE  "CODE"
.else
    .define INPUT_SEGMENT_ZP    "NESLIB_ZP"
    .define INPUT_SEGMENT_CODE  "NESLIB_CODE"
.endif

.segment INPUT_SEGMENT_ZP : zeropage

inputs_held:        .res INPUT_PLAYERS
inputs_pressed:     .res INPUT_PLAYERS
inputs_released:    .res INPUT_PLAYERS
inputs_previous:    .res INPUT_PLAYERS

JOY1 = $4016

.segment INPUT_SEGMENT_CODE

; Macro that switches addressing mode using X for 1P vs. 2P games
.if INPUT_PLAYERS > 1
    .define IDX ,x
.else
    .define IDX
.endif

init_input:
    lda #$00
    ldx #INPUT_PLAYERS * 4 - 1
@loop:
    sta inputs_held, x
    dex
    bpl @loop
    rts

read_input:
    .if INPUT_PLAYERS > 1
    ldx #INPUT_PLAYERS - 1 ; P2 first, then P1
    .endif
@strobe:
    ; Strobe controllers so we can start reading
    lda #$01
    sta JOY1
    lsr a
    sta JOY1
@player:
    ; If DPCM is enabled, save current input to check against after polling
    .if INPUT_DPCM = 1
    ldy inputs_held IDX
    .endif
    lda #$01
    sta inputs_held IDX
@roll:
    ; Roll all eight bits into inputs_held
    lda JOY1 IDX
    lsr a
    rol inputs_held IDX
    bcc @roll

    ; If DPCM is enabled, keep polling again until the result matches
    .if INPUT_DPCM = 1
    tya
    cmp inputs_held IDX
    bne @strobe
    .else
    lda inputs_held IDX
    .endif

    ; Calculate released buttons
    eor #$ff
    and inputs_previous IDX
    sta inputs_released IDX

    ; Calculate pressed buttons
    lda inputs_previous IDX
    eor #$ff
    and inputs_held IDX
    sta inputs_pressed IDX

    ; Store current as previous for the next frame
    lda inputs_held IDX
    sta inputs_previous IDX

    ; Read the other controller
    .if INPUT_PLAYERS > 1
    dex
    bpl @player
    .endif

    rts

.undefine IDX

.ifdef INPUT_TEST
    .exportzp _inputs_held := inputs_held
    .exportzp _inputs_pressed := inputs_pressed
    .exportzp _inputs_released := inputs_released
    .exportzp _inputs_previous := inputs_previous
    .export _init_input := init_input
    .export _read_input := read_input
.endif