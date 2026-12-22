! cachesim self test: miss counts computable by hand (tests/cachesim/run.sh). No KOS, no MMU, code at 0x8c010000 (P1).
! CCR 0x90D set here: IC on, OC on, P0 write-back, P1 copy-back (CB), caches invalidated.
    .text
    .globl _start
_start:
    mova   go, r0
    mov.l  p2, r1
    or     r1, r0
    jmp    @r0
     nop
    .align 5
go: mov.l  ccr_a, r1
    mov.l  ccr_v, r2
    mov.l  r2, @r1
    nop; nop; nop; nop; nop; nop; nop; nop
    mov.l  sp_v, r15
    mov.l  main_v, r0
    jmp    @r0
     nop
    .align 2
ccr_a:  .long 0xff00001c
ccr_v:  .long 0x0000090d
p2:     .long 0x20000000
sp_v:   .long 0x8c700000
main_v: .long _main

    .align 5
    .globl _main
_main:
! A: _fa and _fb are one line each, 8 KiB apart: each call evicts the other: 1 I-miss per call
    mov.l  fa_v, r8
    mov.l  fb_v, r9
    mov.w  k1000, r10
1:  jsr    @r8
     nop
    jsr    @r9
     nop
    dt     r10
    bf     1b
! B: 32 KiB read, stride 32, 10 passes: every read misses
    mov    #10, r3
2:  mov.l  buf, r1
    mov.w  k1024, r2
    .globl _pB
_pB:
    mov.l  @r1, r0
    dt     r2
    bf/s   _pB
     add   #32, r1
    dt     r3
    bf     2b
! C: 8 KiB read, 10 passes: only the first pass misses (256 of 2560)
    mov    #10, r3
3:  mov.l  buf, r1
    mov.w  k256, r2
    .globl _pC
_pC:
    mov.l  @r1, r0
    dt     r2
    bf/s   _pC
     add   #32, r1
    dt     r3
    bf     3b
! D: 32 KiB written, stride 32, 10 passes: 256 hits (C left the first 8 KiB in the cache), then every write misses;
! write-backs 10240 - 256 hits - 256 clean victims (the other half of the cache, from B)
    mov    #10, r3
4:  mov.l  buf, r1
    mov.w  k1024, r2
    .globl _pD
_pD:
    mov.l  r0, @r1
    dt     r2
    bf/s   _pD
     add   #32, r1
    dt     r3
    bf     4b
! E: 100 uncached VRAM reads
    mov.l  vram, r1
    mov    #100, r2
    .globl _pE
_pE:
    mov.l  @r1, r0
    dt     r2
    bf     _pE
    mov.l  upd, r1
    mov.l  r2, @r1
    bra    _main
     nop
    .align 2
fa_v:  .long _fa
fb_v:  .long _fb
buf:   .long 0x8c200000
vram:  .long 0xa5000000
upd:   .long 0xac100000
k1000: .word 1000
k1024: .word 1024
k256:  .word 256

    .org 0x1400
    .globl _fa
_fa: rts
     nop
    .org 0x3400
    .globl _fb
_fb: rts
     nop
    .align 5
