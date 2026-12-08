/* Reference PS2 VU1 interpreter: TEST ONLY (host differential test of tools/vu1c.py output), never linked into the game.
 * Independent of tools/vu1dec.py / vu1flow.py / vu1c.py: own decoder, own pipeline model, own float rules.
 *
 * Semantics (Sony VU User's Manual; PCSX2 microVU/interpreter where the manual is silent):
 *  - Pair = upper (FMAC) + lower; both read the register state before the pair; lower results commit first, upper
 *    after (upper wins a same-register write; none exist in the game code).
 *  - Pipeline (stalls=1): FMAC VF results ready 4 cycles after issue; lower VF writes 1; VI writes 1 (ILW/ILWR 4);
 *    an instruction pair stalls until every VF lane / VI it reads is ready (interlock), DIV/SQRT/RSQRT/WAITQ wait
 *    for a pending Q, EFU/WAITP for a pending P.  stalls=0: no interlock (the VU1.md translation model).
 *  - MAC flag (Z 0-3, S 4-7, U 8-11, O 12-15; x = highest bit of each nibble; PCSX2 VU_MAC_UPDATE layout): written
 *    by ADD/SUB/MUL/MADD/MSUB/OPMULA/OPMSUB (all forms), visible to FMAND/FMEQ/FMOR issued >= 4 cycles later.
 *    Clip flag: CLIP shifts 6 judgement bits in when it completes (4 cycles); FC* read the completed value.
 *    Q: DIV/SQRT 7, RSQRT 13 cycles; P: EFU latencies.  Reads of Q/P before completion see the old value.
 *  - Floats: inputs with exponent 0 are +-0, exponent 255 are clamped to +-MAXF; arithmetic IEEE single with
 *    truncation (round toward zero; overflow then yields +-MAXF), results with exponent 0 flushed to +-0.
 *    MAX/MINI compare sign-magnitude bit patterns (VU behaviour, also for denormals / 0 vs -0).
 *    FTOI truncates and saturates; ITOF truncates.  DIV by 0 -> +-MAXF.
 *  - Branch VI delay (PCSX2 "Branch VI-Delay"): a conditional branch / JR reading a VI written by the previous
 *    pair's integer op (not a flag read) sees the value before that write.  Counted in hz_videlay.
 *  - XGKICK: callback with the qword address at the kicking pair (snapshot semantics).
 * The caller must run the host FPU in round-toward-zero with FTZ/DAZ (vuref_fpu_mode()). */
#ifndef VU1REF_H
#define VU1REF_H
#include <stdint.h>

typedef struct vuref vuref_t;
struct vuref {
    uint32_t vf[32][4], vi[16], acc[4], q, p, i, mac, clip;
    uint32_t top, itop, tpc;
    uint32_t mem[1024][4];
    uint8_t  minit[1024][4];            /* 0 = word never written: first read calls lazy() */
    uint32_t micro[2048][2];            /* [lower, upper] */
    uint8_t  mload[2048];
    /* pipeline */
    int64_t cyc;
    int64_t vfr[32][4], vir[16];
    struct { int64_t t; uint32_t v; } macq[16], clipq[16];
    int nmacq, nclipq;
    int64_t qt, pt; uint32_t qv, pv; int qbusy, pbusy;
    int stalls, trace;                  /* trace: print "R <pc> vi..." per pair to stderr */
    /* hooks: lazy(kind 0 = float lane read (LQ*), 1 = integer read (ILW*), 2 = GIF read) */
    uint32_t (*lazy)(vuref_t *, unsigned qaddr, unsigned lane, int kind);
    unsigned (*kick)(vuref_t *, unsigned qaddr);   /* returns packet size in qwords */
    void *user;
    /* coverage / hazards */
    uint8_t  exec[2048];
    unsigned hz_videlay, hz_kickwrite, hz_samewrite, hz_brdelay, hz_unloaded_slot, hz_illegal;
    int64_t  stall_cycles;
    uint32_t videf;                     /* VI written since the case started (bit per register; caller clears) */
    unsigned jr_entry; uint32_t jr_entry_tgt;   /* JR/JALR through a VI never written: target from entry state */
    uint32_t last_pc;
};

enum { VUREF_END = -1, VUREF_CAP = -3, VUREF_ILLEGAL = -4 };
extern unsigned vuref_nanop;            /* arithmetic operands with exponent 255 seen (global counter) */
void vuref_fpu_mode(void);              /* host MXCSR: RZ + FTZ + DAZ */
void vuref_reset_pipe(vuref_t *v);
uint32_t vuref_rd(vuref_t *v, unsigned qaddr, unsigned lane, int kind);
/* Run from pc until E-bit (+ delay slot): VUREF_END; pc of an unloaded micro address reached: that pc (>= 0);
 * maxcyc exceeded: VUREF_CAP. */
int vuref_run(vuref_t *v, uint32_t pc, int64_t maxcyc);
const char *vuref_dis(uint32_t lo, uint32_t up, char *buf, int n);
#endif
