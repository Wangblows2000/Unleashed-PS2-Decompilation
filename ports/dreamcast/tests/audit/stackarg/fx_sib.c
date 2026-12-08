/* sibcall fixtures (platform code: -O2, sibling calls on): the forwarder re-stores its incoming stack words */
typedef unsigned U;
extern U sib_tgt(U, U, U, U, U, U, U, U);
extern int sib_side(U, U);
U fx_sib_pass(U a0, U a1, U a2, U a3, U t0, U t1, U t2, U t3) {   /* same words back: P */
    if (sib_side(a0, a1)) return 0;
    return sib_tgt(a0, a1, a2, a3, t0, t1, t2, t3);
}
U fx_sib_mod(U a0, U a1, U a2, U a3, U t0, U t1, U t2, U t3) {    /* a new word: W */
    if (sib_side(a0, a1)) return 0;
    return sib_tgt(a0, a1, a2, a3, t0 + 1, t1, t2, t3);
}
