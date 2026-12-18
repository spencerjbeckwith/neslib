.include "prand.inc"

.ifdef PRAND_TEST
    .define PRAND_SEGMENT_ZP    "ZEROPAGE"
    .define PRAND_SEGMENT_CODE  "CODE"
.else
    .define PRAND_SEGMENT_ZP    "NESLIB_ZP"
    .define PRAND_SEGMENT_CODE  "NESLIB_CODE"
.endif

.segment PRAND_SEGMENT_ZP : zeropage

seed: .res 2

.segment PRAND_SEGMENT_CODE

prand:
    ; See: https://www.nesdev.org/wiki/Random_number_generator
	lda seed+1
	tay ; store copy of high byte
	; compute seed+1 ($39>>1 = %11100)
	lsr ; shift to consume zeroes on left...
	lsr
	lsr
	sta seed+1 ; now recreate the remaining bits in reverse order... %111
	lsr
	eor seed+1
	lsr
	eor seed+1
	eor seed+0 ; recombine with original low byte
	sta seed+1
	; compute seed+0 ($39 = %111001)
	tya ; original high byte
	sta seed+0
	asl
	eor seed+0
	asl
	eor seed+0
	asl
	asl
	asl
	eor seed+0
	sta seed+0
	rts

.ifdef PRAND_TEST
    .exportzp _seed := seed
    .export _prand := prand
.endif