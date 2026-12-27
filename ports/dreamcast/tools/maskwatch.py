#!/usr/bin/env python3
"""maskwatch.py OUT.S OUT.wraps closure.txt FUNC ...: --wrap stubs for the stats discs (src/platform/dc_maskwatch.c), for the names the game link
defines (D in tools/gamelink.py's closure.txt; '-': all); OUT.wraps: their linker options, a response file. A stub is 8 bytes; r0, r1, r3 and T
are free at a function's entry, every argument register, r2 and pr are left alone."""
import sys
out, wraps, closure, *fn = sys.argv[1:]
if closure != '-':
    d = {l.split()[1] for l in open(closure) if l.startswith('D ')}
    away = [f for f in fn if f not in d]; fn = [f for f in fn if f in d]
    if away: print('maskwatch: %d functions not in the game link: %s' % (len(away), ' '.join(away)))
if not fn: sys.exit('maskwatch: no function to watch')
if len(fn) > 480: sys.exit('maskwatch: %d functions, a bsr reaches 4 KB of stubs' % len(fn))
o = ['\t.text', '\t.align 2']
for f in fn:
    o += ['\t.globl ___wrap_%s' % f, '\t.type ___wrap_%s,@function' % f, '___wrap_%s:' % f, '\tsts pr,r1', '\tbsr mw_all', '\tnop', '0:\tnop', '\t.size ___wrap_%s,8' % f]
o.append('''	.type mw_all,@function
mw_all:	! r1: the caller's pr; pr: stub + 6
	sts	pr,r0
	lds	r1,pr
	mov.l	mw_base,r3
	sub	r3,r0
	shlr2	r0
	shlr	r0
	mov.l	mw_ran,r3
	mov	#1,r1
	mov.b	r1,@(r0,r3)
	shll2	r0
	mov.l	mw_fn,r3
	mov.l	@(r0,r3),r1
	stc	sr,r0
	tst	#0xF0,r0
	bf	mw_hit
	shll2	r0
	shll	r0
	shll	r0
	bt	mw_hit
	mov.l	mw_cur,r3
	mov.l	@r3,r0
	mov.l	mw_intc,r3
	mov.l	@r3,r3
	cmp/eq	r0,r3
	bt	mw_hit
	jmp	@r1
	nop
mw_hit:	mov.l	r1,@-r15
	mov.l	r2,@-r15
	mov.l	r4,@-r15
	mov.l	r5,@-r15
	mov.l	r6,@-r15
	mov.l	r7,@-r15
	sts.l	pr,@-r15
	sts.l	fpscr,@-r15
	fmov.s	fr4,@-r15
	fmov.s	fr5,@-r15
	fmov.s	fr6,@-r15
	fmov.s	fr7,@-r15
	fmov.s	fr8,@-r15
	fmov.s	fr9,@-r15
	fmov.s	fr10,@-r15
	fmov.s	fr11,@-r15
	mov	r1,r4
	sts	pr,r5
	mov.l	mw_c,r0
	jsr	@r0
	stc	sr,r6
	fmov.s	@r15+,fr11
	fmov.s	@r15+,fr10
	fmov.s	@r15+,fr9
	fmov.s	@r15+,fr8
	fmov.s	@r15+,fr7
	fmov.s	@r15+,fr6
	fmov.s	@r15+,fr5
	fmov.s	@r15+,fr4
	lds.l	@r15+,fpscr
	lds.l	@r15+,pr
	mov.l	@r15+,r7
	mov.l	@r15+,r6
	mov.l	@r15+,r5
	mov.l	@r15+,r4
	mov.l	@r15+,r2
	mov.l	@r15+,r1
	jmp	@r1
	nop
	.align 2
mw_base:	.long ___wrap_%s + 6
mw_ran:	.long _dc_maskwatch_ran
mw_fn:	.long _dc_maskwatch_fn
mw_cur:	.long _thd_current
mw_intc:	.long _dc_ps2k_intc_thr
mw_c:	.long _dc_maskwatch_hit
	.size mw_all,.-mw_all
	.section .rodata
	.align 2
	.globl _dc_maskwatch_fn
_dc_maskwatch_fn:''' % fn[0])
o += ['\t.long ___real_%s' % f for f in fn]
o += ['\t.globl _dc_maskwatch_n', '_dc_maskwatch_n:\t.word %d' % len(fn), '\t.bss', '\t.globl _dc_maskwatch_ran', '_dc_maskwatch_ran:\t.space %d' % len(fn), '']
open(out, 'w').write('\n'.join(o))
open(wraps, 'w').write(''.join('-Wl,--wrap=%s\n' % f for f in fn))
