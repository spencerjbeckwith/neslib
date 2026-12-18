.segment "HEADER"
.byte "NES", $1a
.byte $08, $00      ; 4/5: PRG-ROM size, no CHR-ROM
.byte %00100001     ; 6: Mapper 2 (UNROM), vertical mirroring
.byte %00001000     ; 7: iNES 2.0 format
.byte $00, $00, $00 ; No submapper, PRG-ROM > 4MB, or PRG-RAM
.byte $07           ; 8k CHR-RAM, no battery
.byte $00, $00      ; NTSC, no special PPU

.include "input.inc" ; Possible with the Makefile's -I flag
.include "event.inc"
.include "prand.inc"

.segment "CODE"
Reset:
    ; Typical startup code here...
    jsr init_input ; No import necessary (.inc files uses .global)
    jsr init_events
    lda #$40
    sta seed
    sta seed+1
Logic:
    ; In reality, wait for vblank before doing frame logic
    jsr read_input
    jsr run_events
    jsr prand
    jmp Logic
NMI:
    rti

.segment "VECTORS"
.word NMI
.word Reset
.byte $00, $00 ; No IRQ
