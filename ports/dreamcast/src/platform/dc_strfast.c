/* strcmp for the whole link: this definition comes before libc in the link, so newlib's strcmp.o is never pulled in and
 * every caller reaches it (game C/C++, translated units through the EE strcmp alias sdk_map 0x00681890, platform, KOS,
 * newlib itself). newlib's SH strcmp compares 4 bytes per step only when both strings are 4-byte aligned and runs a byte
 * loop otherwise (b51 title: 2,866 of 49,868 samples in strcmp, a third of them in that byte loop).
 * Here s1 is brought to a word boundary byte by byte; then s2 is either aligned too (newlib's word loop) or read as
 * aligned words shifted into s1's phase: y = lo >> 8k | hi << (32 - 8k), k = s2 & 3. CMP/STR against 0 is the
 * zero-byte test. Any difference or NUL ends in a byte loop over at most 4 bytes.
 * Exact: newlib's result, (unsigned char)s1[i] - (unsigned char)s2[i] at the first i where they differ or s1 ends (0
 * when equal). Reads: only aligned words holding a byte of the string up to its NUL (s2's next word is loaded after
 * its current word showed no NUL in s2's bytes; s1's after its word had none), so no read touches a page the string
 * does not. The algorithm, step for step in C, is checked on the host with guard pages (tests/mem/strfast_host.c);
 * this code against a byte-loop reference on the SH-4 (tests/mem/strfast_eq.c). Leaf: r0-r7, r8/r9 saved.
 * dc_strfast_strcmp: the same entry, for the link check (the test: strcmp == dc_strfast_strcmp). */
__asm__(
"    .text\n"
"    .align 5\n"
"    .global _strcmp\n"
"    .type _strcmp, @function\n"
"    .global _dc_strfast_strcmp\n"
"_strcmp:\n"
"_dc_strfast_strcmp:\n"
"    mov     r4,r0\n"
"    tst     #3,r0\n"
"    bt      .Lsc_al1\n"
".Lsc_head:\n"                   /* s1 to a word boundary */
"    mov.b   @r4+,r0\n"
"    mov.b   @r5+,r1\n"
"    cmp/eq  r0,r1\n"
"    bf      .Lsc_ret\n"
"    tst     r0,r0\n"
"    bt      .Lsc_ret\n"
"    mov     r4,r0\n"
"    tst     #3,r0\n"
"    bf      .Lsc_head\n"
".Lsc_al1:\n"                    /* s1 aligned; r0 = s2 */
"    mov     r5,r0\n"
"    tst     #3,r0\n"
"    bf      .Lsc_shift\n"
"    mov     #0,r3\n"             /* both aligned */
"    mov.l   @r4+,r1\n"
".Lsc_wloop:\n"
"    mov.l   @r5+,r2\n"
"    cmp/str r3,r1\n"
"    bt      .Lsc_wend\n"
"    cmp/eq  r1,r2\n"
"    bt.s    .Lsc_wloop\n"
"    mov.l   @r4+,r1\n"           /* s1's word had no NUL: its next word is the string's */
"    add     #-4,r4\n"
".Lsc_wend:\n"
"    add     #-4,r4\n"
"    add     #-4,r5\n"
".Lsc_bytes:\n"                  /* the difference or NUL is within 4 bytes */
"    mov.b   @r4+,r0\n"
"    mov.b   @r5+,r1\n"
"    cmp/eq  r0,r1\n"
"    bf      .Lsc_ret\n"
"    tst     r0,r0\n"
"    bf      .Lsc_bytes\n"
".Lsc_ret:\n"
"    extu.b  r0,r0\n"
"    extu.b  r1,r1\n"
"    rts\n"
"    sub     r1,r0\n"
".Lsc_shift:\n"                  /* r0 = s2, k = s2 & 3 != 0 */
"    mov.l   r8,@-r15\n"
"    mov     #-4,r7\n"
"    mov.l   r9,@-r15\n"
"    and     r5,r7\n"             /* r7 = s2's word */
"    and     #3,r0\n"
"    shll2   r0\n"
"    add     r0,r0\n"             /* 8k */
"    mov     #32,r8\n"
"    sub     r0,r8\n"             /* r8 = 32 - 8k: hi << r8 */
"    neg     r0,r6\n"             /* r6 = -8k: lo >> 8k (shld) */
"    mov     #-1,r9\n"
"    neg     r8,r2\n"
"    shld    r2,r9\n"             /* r9 = the k bytes before s2 set: never 0 for the test */
"    mov     #0,r3\n"
"    mov.l   @r7,r1\n"            /* lo */
".Lsc_sloop:\n"
"    mov     r1,r5\n"
"    or      r9,r5\n"
"    cmp/str r3,r5\n"
"    bt      .Lsc_send\n"         /* s2 ends in lo */
"    mov.l   @(4,r7),r2\n"        /* hi */
"    shld    r6,r1\n"
"    mov     r2,r5\n"
"    shld    r8,r5\n"
"    mov.l   @r4,r0\n"            /* s1's word */
"    or      r5,r1\n"             /* s2's 4 bytes in s1's phase */
"    cmp/eq  r0,r1\n"
"    bf      .Lsc_send\n"
"    cmp/str r3,r0\n"
"    bt      .Lsc_send\n"
"    add     #4,r4\n"
"    add     #4,r7\n"
"    bra     .Lsc_sloop\n"
"    mov     r2,r1\n"
".Lsc_send:\n"
"    neg     r6,r5\n"
"    shlr2   r5\n"
"    shlr    r5\n"                /* k */
"    add     r7,r5\n"             /* s2 at s1's word */
"    mov.l   @r15+,r9\n"
"    bra     .Lsc_bytes\n"
"    mov.l   @r15+,r8\n"
"    .size _strcmp, .-_strcmp\n"
);
