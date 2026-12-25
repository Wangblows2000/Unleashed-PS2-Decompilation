/* Native, exact replacements of the hot CRI DTR / SJ / server functions (CRI middleware, not decompiled: bin2asm of
 * SLUS_218.46; ld --wrap, Makefile GAME_WRAPS). Same contract as src/platform/dc_csdfast.c: the same memory writes in
 * the same places relative to every call, the callees get the arguments the translation passes, the same v0. Globals
 * are read after each call where the MIPS reads them (volatile; EE threads switch inside the SJ lock / unlock and the
 * callbacks). Locals whose address a callee gets live on the SH-4 stack (32-bit addresses; re-entrant across EE
 * threads). Computed calls resolve as the translation does (inline cache + dc_ic_miss[_w], mips_resolve_w).
 * Host test tests/asm_c/test_cridtr.sh against bin2asm + mips2c of the originals.
 *
 * func_006BF8B8 (_, out): DTR event scan of the 16 ADX handles at 0x79AD40 (0x64 each, byte 0 == 1 = in use): per
 *   handle the changed fields become 16-byte events {u16 type, _, word handle+0x20, value} at out+0x10 (+0x5B -> +0x5A
 *   type 8; u16 +0x50 == 0x100 -> +0x51 type 2; +0x54 -> +0x55 type 0xA; +0x56 -> +0x57 type 0xC; +0x52 -> +0x53 type
 *   3; word +0x30 -> +0x34 type 4; +0x38 -> +0x3C type 5 (value 0, +0xC = *(0x797940 - 4 * +0x38)); per channel k <
 *   (s8) +0x52 word +0x40+4k -> +0x48+4k type 9 (value k; the byte is re-read after each store, which can rewrite it);
 *   +0x5C -> +0x60 type 0xD; u16 +0x50 == 1 -> +0x51 type 2), the source copied to the shadow; stops when the count
 *   equals 0x80 at the checks (0x7F too before the channel loop, none inside it); count -> out+0. Only caller: the DTR
 *   server 0x6B8F98 by computed call (v0 unused there); v0 as the translation all the same.
 * func_006C4380 (_, out): SJ chunk drain: SJ lock (owner 1); over the 32 streams at 0x7A17C0 (20 bytes, byte 0 == 1 =
 *   open) GetChunk (vtable slot 0x18 of the SJ at +4: (sj, id +0xC, 0x7FFFFFFF, &ck)) until it returns a 0-byte chunk,
 *   each chunk an entry {0, byte +0xC, u16 +2, word +0x10, ck (8 bytes)} at out+0x10, at most 0x80; SJ unlock (owner
 *   1, returned); count -> out+0 after the unlock.
 * func_006C3450 (sj, id, nbyte, ck): SJ GetChunk (SJ lock, the body of 0x6C34B0, SJ unlock tail-called: returned).
 *   0x6C34B0: sj 0 / sj+4 byte 0 -> error report 0x6C2DC8; id >= 4 (unsigned) -> callback +0x28 (+0x2C, -3) if set,
 *   ck = {0, 0}; else the first node of list id (+0x18 + 4 id; 0 -> ck = {0, 0}): its chunk (node+8, 8 bytes) when
 *   nbyte >= its size (signed): ck = chunk, node unlinked to the free list +0x14; else if byte +5 == 1 split by
 *   0x6C3BA8 (chunk, nbyte, &first, &rest): ck = first, node chunk = rest; else ck = {0, 0}.
 * func_006C5078 (srv, ...): server callbacks: the 6 {fn, arg, _} of table 0x8BC640 + 72 srv, each set fn called
 *   fn(arg, a1-t3, f12-f19) with the flag 0x7A2348 + 4 srv = 1 around it, results OR-ed (returned); then the counter
 *   0x7A2328 + 4 srv += 1.
 * func_006B8F98 (h): DTX exchange of handle h (0x44 bytes, table 0x790650), run twice per server tick for both handles:
 *   counter 0x790648 += 1; busy (byte 1 == 1) and seq +8 < (signed) the reply's trailer word +0x3C (trailer at +0x14):
 *   receive callback +0x20 (+0x24, buffer +0xC, length +0x10), busy = 0, seq = the trailer word; then, not busy and
 *   enabled (byte 2 == 1) and 0x79063C == 1: send callback +0x28 (+0x2C, buffer, length), seq + 1 -> +8 and the trailer,
 *   DMA descriptor {buffer & 0x0FFFFFFF, +0x18, +0x1C, 0} at +0x30, sceSifSetDma until it gives an id (-> +0x40),
 *   busy = 1. The original also writes back / invalidates the buffer's cache lines (0x658B58 / 0x658C98): the IOP side is
 *   native code reading and writing the same cached addresses (dc_rna.c, synchronous inside the set-DMA call; the
 *   0x20000000 views share the cache set), so there is nothing to purge. 0x65B188 / 0x65B0C0 (library descriptor
 *   {0x82B640, *0x8A5C60, 0x10, 0x44} added while *0x77BF78 is set) inline, the syscall's body called directly. v0 is
 *   unused by the only caller 0x6B9378 (0 here).
 * 6C4380 with the native SJ lock / unlock installed and held calls GetChunk 0x6C3450 inline without its own lock pair:
 *   nested in the held lock that pair only adds 1 to both nests and takes it away again.
 * b105 DR PROF (windows 10-12, self ms/frame): 6C4380 0.23, 6C34B0 0.17, 6BF8B8 0.14, 6C3450 0.09, 6C5078 0.07. */
#include <stdint.h>
#include <string.h>

#define CD_W(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define CD_S8(a) (*(volatile int8_t *)(uintptr_t)(a))
#define CD_U8(a) (*(volatile uint8_t *)(uintptr_t)(a))
#define CD_U16(a) (*(volatile uint16_t *)(uintptr_t)(a))
#define CD_A(p) ((uint32_t)(uintptr_t)(p))
#define CD_ARGS uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2, uint32_t t3, \
    float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19
#define CD_F f12, f13, f14, f15, f16, f17, f18, f19
typedef uint32_t (*cd_fn16)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                            float, float, float, float, float, float, float, float);
typedef uint32_t (*cd_fn4)(uint32_t, uint32_t, uint32_t, uint32_t);

/* the translation's computed-call helpers (gamelink wide_ind.c; mips2c B56-I inline cache) */
typedef struct { volatile uint32_t key; void *volatile fn; } cd_ic_t;
void *dc_ic_miss(cd_ic_t *ic, uint32_t addr);
void *dc_ic_miss_w(cd_ic_t *ic, uint32_t addr, uint32_t hi_a1, uint32_t hi_a2, uint32_t hi_a3);
void *mips_resolve_w(uint32_t addr, uint32_t hi_a1, uint32_t hi_a2, uint32_t hi_a3);
extern volatile uint32_t dc_mips_argsp;
static inline __attribute__((always_inline)) void *cd_ic(cd_ic_t *ic, uint32_t a) {
    if (__builtin_expect((int32_t)(a << 1 | a) < 0, 1)) return (void *)(uintptr_t)a;   /* the linked function itself (dc_mips_rt.c) */
    const uint32_t k1 = ic->key; void *f = ic->fn; const uint32_t k2 = ic->key;
    return __builtin_expect(k1 == a && k2 == a && a != 0, 1) ? f : dc_ic_miss(ic, a);
}
static inline __attribute__((always_inline)) void *cd_ic_w(cd_ic_t *ic, uint32_t a, uint32_t h1, uint32_t h2,
                                                          uint32_t h3) {
    const uint32_t k1 = ic->key; void *f = ic->fn; const uint32_t k2 = ic->key;
    return __builtin_expect(k1 == a && k2 == a && a != 0, 1) ? f : dc_ic_miss_w(ic, a, h1, h2, h3);
}
#define CD_HI(x) ((uint32_t)((int32_t)(x) >> 31))   /* upper half of a sign-extended 32-bit register */

uint32_t func_006C48F8(CD_ARGS);   /* SJ lock, owner 1 (src/platform/cri_adxlock_dc.c dc_cri_sj_lock_o1) */
uint32_t func_006C4910(CD_ARGS);   /* SJ unlock, owner 1 (dc_cri_sj_unlock_o1) */
uint32_t func_006C2DC8(CD_ARGS);   /* CRI error report (translated) */
uint32_t func_006C3BA8(uint32_t, uint32_t, uint32_t, uint32_t);   /* chunk split (translated) */
uint32_t func_006C3450(CD_ARGS);   /* SJ GetChunk: the linked address game vtables hold */
int32_t dc_cri_adxps2_lock(void);     /* cri_adxlock_dc.c: the SJ lock / unlock callbacks (0x8BC8C0 / 0x8BC8C8) */
int32_t dc_cri_adxps2_unlock(void);
uint32_t dc_ps2k_sif_setdma(const uint32_t *d, uint32_t n);   /* dc_ps2k_sys.c */
extern volatile int dc_ps2k_pending;                          /* dc_ps2k.h */
void dc_ps2k_thread_poll(void);

/* ---- 0x6BF8B8 ---- */
#define BF_H 0x0079AD40u
#define BF_BYTE_EV(src, dst, type) {                                                                                \
        const int32_t x_ = CD_S8(h + (src)), y_ = CD_S8(h + (dst)); v0 = (type);                                    \
        if (x_ != y_) {                                                                                             \
            const uint32_t w_ = CD_W(h + 0x20); CD_U16(e) = (type); ne++; CD_W(e + 4) = w_;                          \
            CD_W(e + 8) = (uint32_t)(int32_t)CD_S8(h + (src)); e += 16; v0 = CD_U8(h + (src)); CD_U8(h + (dst)) = (uint8_t)v0; } }
#define BF_CHECK if (ne == 0x80) goto out
uint32_t __wrap_func_006BF8B8(CD_ARGS) {
    const uint32_t s1 = a1, t7 = s1 + 0x10;
    uint32_t e = t7, ne = 0, h = BF_H, v0;
    for (int32_t t8 = 0;;) {
        v0 = (uint32_t)(int32_t)CD_S8(h);
        if ((int32_t)v0 == 1) {
            BF_CHECK;
            BF_BYTE_EV(0x5B, 0x5A, 8)
            v0 = 0x100;
            BF_CHECK;
            if (CD_U16(h + 0x50) == 0x100) {
                const uint32_t w = CD_W(h + 0x20); ne++; CD_U16(e) = 2; CD_W(e + 4) = w;
                CD_W(e + 8) = (uint32_t)(int32_t)CD_S8(h + 0x50); e += 16; v0 = CD_U8(h + 0x50); CD_U8(h + 0x51) = (uint8_t)v0;
            }
            BF_CHECK;
            BF_BYTE_EV(0x54, 0x55, 0xA)
            BF_CHECK;
            BF_BYTE_EV(0x56, 0x57, 0xC)
            BF_CHECK;
            BF_BYTE_EV(0x52, 0x53, 3)
            BF_CHECK;
            {   const uint32_t x = CD_W(h + 0x30), y = CD_W(h + 0x34); v0 = 4;
                if (x != y) {
                    CD_W(e + 8) = x; const uint32_t w = CD_W(h + 0x20); ne++; const uint32_t x2 = CD_W(h + 0x30);
                    CD_U16(e) = 4; CD_W(h + 0x34) = x2; CD_W(e + 4) = w; e += 16;
                }
            }
            BF_CHECK;
            {   const uint32_t x = CD_W(h + 0x38), y = CD_W(h + 0x3C); v0 = x << 2;
                if (x != y) {
                    const uint32_t w = CD_W(h + 0x20), p = 0x00797940u - v0, q = CD_W(p); ne++;
                    CD_W(e + 8) = 0; CD_W(e + 0xC) = q; CD_U16(e) = 5; v0 = CD_W(h + 0x38); CD_W(e + 4) = w; e += 16;
                    CD_W(h + 0x3C) = v0;
                }
            }
            v0 = 0x7F;
            BF_CHECK;
            if (ne == 0x7F) goto out;
            {   const int32_t n = CD_S8(h + 0x52);
                uint32_t nb = CD_U8(h + 0x52);
                v0 = (uint32_t)n;
                if (n > 0) {
                    uint32_t r = (ne << 4) + t7, off = 0x40;
                    int32_t k = 0;
                    do {
                        const uint32_t pa = h + off, pb = h + 8 + off;
                        const uint32_t x = CD_W(pa), y = CD_W(pb);
                        off += 4;
                        if (x != y) {
                            CD_W(r + 8) = (uint32_t)k; e += 16; const uint32_t w = CD_W(h + 0x20); ne++;
                            const uint32_t x2 = CD_W(pa); CD_U16(r) = 9; CD_W(r + 0xC) = x2; CD_W(r + 4) = w; r += 16;
                            CD_W(pb) = CD_W(pa); nb = CD_U8(h + 0x52);
                        }
                        k++;
                    } while (k < (int32_t)(int8_t)nb);
                    v0 = 0;
                }
            }
            {   const uint32_t x = CD_W(h + 0x5C), y = CD_W(h + 0x60); v0 = 0xD;
                if (x != y) {
                    CD_W(e + 8) = x; const uint32_t w = CD_W(h + 0x20); ne++; const uint32_t x2 = CD_W(h + 0x5C);
                    CD_U16(e) = 0xD; CD_W(h + 0x60) = x2; CD_W(e + 4) = w; e += 16;
                }
            }
            BF_CHECK;
            v0 = CD_U16(h + 0x50);
            if (v0 == 1) {
                const uint32_t w = CD_W(h + 0x20); ne++; CD_U16(e) = 2; CD_W(e + 4) = w;
                CD_W(e + 8) = (uint32_t)(int32_t)CD_S8(h + 0x50); e += 16; v0 = CD_U8(h + 0x50); CD_U8(h + 0x51) = (uint8_t)v0;
            }
            BF_CHECK;
        }
        t8++;
        v0 = t8 < 16;
        if (!v0) break;
        h += 0x64;
    }
out:
    CD_W(s1) = ne;
    return v0;
}

/* ---- 0x6C3450 / 0x6C34B0 ---- */
static inline __attribute__((always_inline)) void cd_getchunk(uint32_t sj, uint32_t id, uint32_t nbyte, uint32_t ck,
        uint32_t t0, uint32_t t1, uint32_t t2, uint32_t t3, float f12, float f13, float f14, float f15, float f16,
        float f17, float f18, float f19, uint32_t *fr) {
    if (!sj) { func_006C2DC8(0x008361D0u, 0x00836100u, nbyte, ck, t0, t1, t2, t3, CD_F); return; }
    if (!CD_S8(sj + 4)) { func_006C2DC8(0x008361E0u, 0x00836130u, nbyte, ck, t0, t1, t2, t3, CD_F); return; }
    if (id >= 4) {
        const uint32_t fn = CD_W(sj + 0x28);
        if (fn) {
            dc_mips_argsp = CD_A(fr);
            ((cd_fn16)mips_resolve_w(fn, 0xFFFFFFFFu, CD_HI(nbyte), 0))(CD_W(sj + 0x2C), 0xFFFFFFFDu, nbyte, ck, t0, t1,
                                                                        t2, t3, CD_F);
        }
        CD_W(ck + 4) = 0; CD_W(ck) = 0;
        return;
    }
    const uint32_t head = sj + (id << 2) + 0x18, node = CD_W(head);
    if (!node) { CD_W(ck + 4) = 0; CD_W(ck) = 0; return; }
    memcpy(fr, (const void *)(uintptr_t)(node + 8), 8);   /* ldl / ldr: any alignment */
    if ((int32_t)nbyte < (int32_t)fr[1]) {
        if (CD_S8(sj + 5) != 1) { CD_W(ck + 4) = 0; CD_W(ck) = 0; return; }
        func_006C3BA8(CD_A(fr), nbyte, CD_A(fr), CD_A(fr + 4));
        memcpy((void *)(uintptr_t)ck, fr, 8);
        memcpy((void *)(uintptr_t)(node + 8), fr + 4, 8);
        return;
    }
    const uint32_t next = CD_W(node);
    memcpy((void *)(uintptr_t)ck, fr, 8);
    CD_W(head) = next;
    CD_W(node) = CD_W(sj + 0x14);
    CD_W(sj + 0x14) = node;
}
uint32_t __wrap_func_006C3450(CD_ARGS) {
    uint32_t fr[8] __attribute__((aligned(8)));
    const uint32_t argsp = dc_mips_argsp;
    dc_mips_argsp = CD_A(fr);
    func_006C48F8(a0, a1, a2, a3, t0, t1, t2, t3, CD_F);
    cd_getchunk(a0, a1, a2, a3, t0, t1, t2, t3, CD_F, fr);
    dc_mips_argsp = argsp;
    return func_006C4910(a0, a1, a2, a3, t0, t1, t2, t3, CD_F);
}

/* ---- 0x6C4380 ---- */
static cd_ic_t cd_ic_4380;
uint32_t __wrap_func_006C4380(CD_ARGS) {
    uint32_t fr[4] __attribute__((aligned(8)));   /* the chunk {ptr, size} GetChunk fills (the original's sp+0) */
    const uint32_t s6 = a1, s5 = s6 + 0x10;
    uint32_t s2 = 0, s3 = 0, ra0 = a0, ra1 = a1, ra2 = a2, ra3 = a3;
    dc_mips_argsp = CD_A(fr);
    func_006C48F8(a0, a1, a2, a3, t0, t1, t2, t3, CD_F);
    /* the lock is the native one and held (both nests > 0): GetChunk's own pair would only nest in it */
    const int held = CD_W(0x008BC8C0u) == CD_A(&dc_cri_adxps2_lock) && CD_W(0x008BC8C8u) == CD_A(&dc_cri_adxps2_unlock)
        && (int32_t)CD_W(0x007A2320u) > 0 && (int32_t)CD_W(0x00784D20u) > 0;
    for (uint32_t s1 = 0x007A17C0u;; s1 += 20) {
        if (CD_S8(s1) == 1) {
            uint32_t s0 = s5 + (s2 << 4);
            for (;;) {
                if (s2 == 0x80) { ra2 = 0x7FFF0000u; goto out; }
                ra0 = CD_W(s1 + 4); ra1 = CD_W(s1 + 0xC); ra2 = 0x7FFFFFFFu; ra3 = CD_A(fr);
                const uint32_t fn = CD_W(CD_W(ra0) + 0x18);
                if (held && fn == CD_A(&func_006C3450) && ra1 < 4 && ra0 && CD_S8(ra0 + 4)) {
                    const uint32_t head = ra0 + (ra1 << 2) + 0x18, node = CD_W(head);
                    if (!node) { ((volatile uint32_t *)fr)[0] = 0; ((volatile uint32_t *)fr)[1] = 0; break; }
                    if (!(node & 3)) {   /* no chunk is above 0x7FFFFFFF bytes: never split */
                        const uint32_t ptr = CD_W(node + 8), len = CD_W(node + 12), next = CD_W(node);
                        CD_W(head) = next;
                        CD_W(node) = CD_W(ra0 + 0x14);
                        CD_W(ra0 + 0x14) = node;
                        ((volatile uint32_t *)fr)[0] = ptr; ((volatile uint32_t *)fr)[1] = len;   /* a closed SJ later leaves it */
                        if (!len) break;
                        CD_U8(s0) = 0; CD_U8(s0 + 1) = CD_U8(s1 + 0xC); CD_U16(s0 + 2) = CD_U16(s1 + 2);
                        CD_W(s0 + 4) = CD_W(s1 + 0x10); CD_W(s0 + 8) = ptr; CD_W(s0 + 12) = len;
                        s2++; s0 += 16;
                        continue;
                    }
                }
                dc_mips_argsp = CD_A(fr);
                ((cd_fn4)cd_ic(&cd_ic_4380, fn))(ra0, ra1, ra2, ra3);
                if (!((volatile uint32_t *)fr)[1]) break;
                CD_U8(s0) = 0;
                s2++;
                const uint32_t c = CD_U8(s1 + 0xC), w = CD_W(s1 + 0x10);
                CD_U8(s0 + 1) = (uint8_t)c; CD_W(s0 + 4) = w;
                const uint32_t hh = CD_U16(s1 + 2);
                memcpy((void *)(uintptr_t)(s0 + 8), (const void *)fr, 8);
                CD_U16(s0 + 2) = (uint16_t)hh;
                s0 += 16;
            }
        }
        if (++s3 >= 32) break;
    }
out:;
    dc_mips_argsp = CD_A(fr);
    const uint32_t v0 = func_006C4910(ra0, ra1, ra2, ra3, t0, t1, t2, t3, CD_F);
    CD_W(s6) = s2;
    return v0;
}

/* ---- 0x6C5078 ---- */
static cd_ic_t cd_ic_5078;
uint32_t __wrap_func_006C5078(CD_ARGS) {
    uint32_t fr[8] __attribute__((aligned(8)));
    const uint32_t s4 = a0 << 2, s1 = 0x007A2348u + s4, h1 = CD_HI(a1), h2 = CD_HI(a2);
    uint32_t s0 = 0x008BC640u + a0 * 72u, s3 = 0, v0 = CD_W(s0);
    for (int32_t s2 = 5;;) {
        const uint32_t arg = CD_W(s0 + 4);
        s0 += 12;
        if (v0) {
            CD_W(s1) = 1;
            dc_mips_argsp = CD_A(fr);
            v0 = ((cd_fn16)cd_ic_w(&cd_ic_5078, v0, h1, h2, 0))(arg, a1, a2, a3, t0, t1, t2, t3, CD_F);
            CD_W(s1) = 0;
            s3 |= v0;
        }
        if (--s2 < 0) break;
        v0 = CD_W(s0);
    }
    const uint32_t c = 0x007A2328u + s4;
    CD_W(c) = CD_W(c) + 1;
    return s3;
}

/* ---- 0x6B8F98 ---- */
static cd_ic_t cd_ic_8f98r, cd_ic_8f98s;
uint32_t __wrap_func_006B8F98(CD_ARGS) {
    uint32_t fr[8] __attribute__((aligned(8)));
    const uint32_t h = a0;
    CD_W(0x00790648u) = CD_W(0x00790648u) + 1;
    if (CD_S8(h + 1) == 1) {
        if ((int32_t)CD_W(h + 8) >= (int32_t)CD_W(CD_W(h + 0x14) + 0x3C)) return 0;   /* no reply yet: still busy */
        const uint32_t fn = CD_W(h + 0x20), len = CD_W(h + 0x10);
        dc_mips_argsp = CD_A(fr);
        ((cd_fn16)cd_ic_w(&cd_ic_8f98r, fn, 0, CD_HI(len), 0))(CD_W(h + 0x24), CD_W(h + 0xC), len, a3, t0, t1, t2, t3, CD_F);
        const uint32_t seq = CD_W(CD_W(h + 0x14) + 0x3C);
        CD_U8(h + 1) = 0;
        CD_W(h + 8) = seq;
    }
    if ((CD_W(h) & 0x00FFFF00u) != 0x00010000u || CD_W(0x0079063Cu) != 1) return 0;
    dc_mips_argsp = CD_A(fr);
    ((cd_fn16)cd_ic(&cd_ic_8f98s, CD_W(h + 0x28)))(CD_W(h + 0x2C), CD_W(h + 0xC), CD_W(h + 0x10), a3, t0, t1, t2, t3, CD_F);
    const uint32_t seq = CD_W(h + 8) + 1, tail = CD_W(h + 0x14);
    CD_W(h + 8) = seq;
    CD_W(tail + 0x3C) = seq;
    CD_W(h + 0x30) = CD_W(h + 0xC) & 0x0FFFFFFFu;
    CD_W(h + 0x34) = CD_W(h + 0x18);
    CD_W(h + 0x38) = CD_W(h + 0x1C);
    CD_W(h + 0x3C) = 0;
    uint32_t id;
    do {
        uint32_t n = 1;
        for (uint32_t k = 0; k < 4; k++) fr[k] = CD_W(h + 0x30 + 4 * k);
        if (CD_W(0x0077BF78u)) { fr[4] = 0x0082B640u; fr[5] = CD_W(0x008A5C60u); fr[6] = 0x10; fr[7] = 0x44; n = 2; }
        id = dc_ps2k_sif_setdma(fr, n);
        if (dc_ps2k_pending) dc_ps2k_thread_poll();   /* as ps2_syscall after every service */
        CD_W(h + 0x40) = id;
    } while (!id);
    CD_U8(h + 1) = 1;
    return 0;
}
