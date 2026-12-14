/* Native, exact integer fast path for the EE newlib sprintf 0x681230 / snprintf 0x681140 (ld --wrap, Makefile
 * GAME_WRAPS; host test tests/asm_c/test_sprintf.sh against bin2asm + mips2c of the originals and their callees).
 *
 * Original: a string FILE on the stack (_p = _bf._base = buf, _flags 0x208 = __SWR | __SSTR, _w = _bf._size =
 * 0x7FFFFFFF, or size - 1 for snprintf and 0 for size 0, _data = _impure_ptr 0x0077F760), varargs = a2..t3 (snprintf
 * a3..t3) spilled as 8-byte EE slots then the caller's stack; vfprintf 0x6839F0 (__sinit of the reent when its
 * __sdidinit +0x38 is 0) -> _vfprintf_r 0x683A68 (4.4BSD vfprintf: one FLUSH per conversion through __sprint 0x6838F8 ->
 * __sfvwrite 0x67D5E8, which copies min(len, _w) of every piece with memmove and counts all of it); then a NUL at _p.
 * Returns the full length (snprintf: also past the truncation).
 *
 * Here, for formats whose conversions are all c d i o s u x X % (BSD semantics: flags ' ' # - + 0 in any order, width
 * and precision as digits or *, one h; a zero with precision 0 prints nothing, but %#.0o prints "0"; %#x of 0 has no prefix;
 * the 0 flag pads %c / %s / %% with zeroes; %s of NULL is "(null)"), with every argument in the registers (sprintf 6,
 * snprintf 5) and format literal bytes below 0x80: a dry pass checks all of that and the output length, then the
 * output is written piece by piece in the original's order (memmove of each piece, truncated at _w). Overlap: a %s
 * source that the output before its conversion already covers, or a format string inside the written range, goes to
 * the original, so the pieces read the same bytes as in the original. Everything else (f e g p n l q L ...,
 * positional arguments, more arguments than registers, widths / precisions over SP_MAX, stdio not yet initialised):
 * the translated original, unchanged. The integer path of the original touches no reent or global state. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define SP_W32(a)  (*(volatile uint32_t *)(uintptr_t)(a))
#define SP_IMPURE  0x0077F760u   /* _impure_ptr (sprintf: lui 0x78; lw -0x8A0) */
#define SP_MAX     4096          /* largest width / precision / %s length handled natively */
#define SP_NSRC    8             /* %s conversions handled natively per call */
#define SP_ARGS uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2, uint32_t t3, \
    float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19
#define SP_PASS a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19

struct dc_sprintf_stats { uint32_t native, orig; } dc_sprintf_st;

enum { F_ALT = 1, F_LADJ = 2, F_ZERO = 4, F_SHORT = 8, F_HEXP = 16 };
typedef struct {
    uint8_t *p;                 /* _p */
    uint32_t w;                 /* _w: room left */
    int wet;                    /* 0: dry pass (no writes) */
    uint32_t ret;               /* characters produced (all of them, as the original's count) */
    uint32_t nsrc;              /* dry pass: %s source ranges and the output offset at their conversion */
    uint32_t src_lo[SP_NSRC], src_hi[SP_NSRC], src_off[SP_NSRC];
} sp_t;

static inline void sp_put(sp_t *s, const void *src, uint32_t n) {   /* one PRINT piece, as __sfvwrite copies it */
    if (s->wet) {
        uint32_t k = n < s->w ? n : s->w;
        if (k) memmove(s->p, src, k);
        s->p += k; s->w -= k;
    }
}
static const char sp_blanks[16] = "                ", sp_zeroes[16] = "0000000000000000";
static inline void sp_pad(sp_t *s, int32_t n, const char *with) {
    while (n > 16) { sp_put(s, with, 16); n -= 16; }
    if (n > 0) sp_put(s, with, (uint32_t)n);
}

/* the format run; -1 = not handled natively. args: the argument registers in order (8-byte EE slots: the low word). */
static int sp_run(sp_t *s, const uint8_t *fmt, const uint32_t *args, uint32_t nargs, const uint8_t **fend) {
    uint32_t ai = 0;
    char buf[40];
    for (;;) {
        const uint8_t *lit = fmt;
        uint8_t ch;
        while ((ch = *fmt) != 0 && ch != '%') { if (ch & 0x80) return -1; fmt++; }
        if (fmt != lit) { sp_put(s, lit, (uint32_t)(fmt - lit)); s->ret += (uint32_t)(fmt - lit); }
        fmt++;   /* past the '%', or past the NUL */
        if (!ch) break;
        int flags = 0;
        int32_t width = 0, prec = -1, dprec = 0, size, n;
        char sign = 0, ox1 = 0;
        const char *cp;
        uint32_t uq, base = 10;
        const char *xdigs = "0123456789abcdef";
    rflag:
        ch = *fmt++;
    reswitch:
        switch (ch) {
        case ' ': if (!sign) sign = ' '; goto rflag;
        case '#': flags |= F_ALT; goto rflag;
        case '*':
            if (ai >= nargs) return -1;
            width = (int32_t)args[ai++];
            if (width > SP_MAX || width < -SP_MAX) return -1;
            if (width >= 0) goto rflag;
            width = -width;
            /* FALLTHROUGH */
        case '-': flags |= F_LADJ; goto rflag;
        case '+': sign = '+'; goto rflag;
        case '.':
            if ((ch = *fmt++) == '*') {
                if (ai >= nargs) return -1;
                n = (int32_t)args[ai++];
                if (n > SP_MAX) return -1;
                prec = n < 0 ? -1 : n;
                goto rflag;
            }
            n = 0;
            while (ch >= '0' && ch <= '9') { n = 10 * n + (ch - '0'); if (n > SP_MAX) return -1; ch = *fmt++; }
            prec = n;
            goto reswitch;
        case '0': flags |= F_ZERO; goto rflag;
        case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': case '9':
            n = 0;
            do { n = 10 * n + (ch - '0'); if (n > SP_MAX) return -1; ch = *fmt++; } while (ch >= '0' && ch <= '9');
            width = n;
            goto reswitch;
        case 'h': if (flags & F_SHORT) return -1; flags |= F_SHORT; goto rflag;
        case 'c':
            if (ai >= nargs) return -1;
            buf[0] = (char)args[ai++]; cp = buf; size = 1; sign = 0;
            break;
        case 'd': case 'i': {
            if (ai >= nargs) return -1;
            int32_t v = (int32_t)args[ai++];
            if (flags & F_SHORT) v = (int16_t)v;
            uq = (uint32_t)v;
            if (v < 0) { uq = 0u - uq; sign = '-'; }
            goto number;
        }
        case 'o': base = 8; goto unsig;
        case 'u': goto unsig;
        case 'X': xdigs = "0123456789ABCDEF"; /* FALLTHROUGH */
        case 'x': base = 16;
        unsig:
            if (ai >= nargs) return -1;
            uq = args[ai++];
            if (flags & F_SHORT) uq &= 0xFFFFu;
            if (base == 16 && (flags & F_ALT) && uq) { flags |= F_HEXP; ox1 = (char)ch; }
            sign = 0;
        number: {
            char *d = buf + sizeof buf;
            if ((dprec = prec) >= 0) flags &= ~F_ZERO;
            if (uq || prec) {   /* ANSI: a zero with an explicit precision 0 prints no characters (also %#.0o) */
                if (base == 8) {
                    do { *--d = (char)('0' + (uq & 7)); uq >>= 3; } while (uq);
                    if ((flags & F_ALT) && *d != '0') *--d = '0';
                } else if (base == 10) {
                    do { *--d = (char)('0' + uq % 10); uq /= 10; } while (uq);
                } else {
                    do { *--d = xdigs[uq & 15]; uq >>= 4; } while (uq);
                }
            } else if (base == 8 && (flags & F_ALT)) *--d = '0';   /* %#.0o of 0: "0" (C99) */
            cp = d; size = (int32_t)(buf + sizeof buf - d);
            break;
        }
        case 's': {
            if (ai >= nargs) return -1;
            uint32_t a = args[ai++];
            cp = a ? (const char *)(uintptr_t)a : "(null)";
            if (prec >= 0) {
                const char *z = memchr(cp, 0, (size_t)prec);
                size = z ? (int32_t)(z - cp) : prec;
            } else {
                size_t l = strlen(cp);
                if (l > SP_MAX) return -1;
                size = (int32_t)l;
            }
            if (!s->wet && a) {   /* overlap check after the dry pass */
                if (s->nsrc == SP_NSRC) return -1;
                s->src_lo[s->nsrc] = a; s->src_hi[s->nsrc] = a + (uint32_t)size + 1u; s->src_off[s->nsrc++] = s->ret;
            }
            sign = 0;
            break;
        }
        case '%': buf[0] = '%'; cp = buf; size = 1; sign = 0; break;   /* the original's default case: padded too */
        case 0: goto done;   /* "%" at the end: fmt is past the NUL */
        default: return -1;
        }
        {
            int32_t realsz = dprec > size ? dprec : size;
            if (sign) realsz++;
            else if (flags & F_HEXP) realsz += 2;
            if (!(flags & (F_LADJ | F_ZERO))) sp_pad(s, width - realsz, sp_blanks);
            if (sign) sp_put(s, &sign, 1);
            else if (flags & F_HEXP) { const char ox[2] = { '0', ox1 }; sp_put(s, ox, 2); }
            if ((flags & (F_LADJ | F_ZERO)) == F_ZERO) sp_pad(s, width - realsz, sp_zeroes);
            sp_pad(s, dprec - size, sp_zeroes);
            sp_put(s, cp, (uint32_t)size);
            if (flags & F_LADJ) sp_pad(s, width - realsz, sp_blanks);
            s->ret += (uint32_t)(width > realsz ? width : realsz);
            if (s->ret > (1u << 20)) return -1;
        }
    }
done:
    *fend = fmt;   /* one past the NUL */
    return 0;
}

/* buf, room (_w), output limit for the NUL (sprintf: none) -> 0 handled, -1 to the original */
static int sp_do(uint32_t out, uint32_t room, int nul, uint32_t fmt, const uint32_t *args, uint32_t nargs, int32_t *ret) {
    const uint32_t imp = SP_W32(SP_IMPURE);
    if (!out || !fmt || !imp || !SP_W32(imp + 0x38)) return -1;   /* stdio not initialised: __sinit in the original */
    sp_t s;
    const uint8_t *fend;
    s.p = (uint8_t *)(uintptr_t)out; s.w = room; s.wet = 0; s.ret = 0; s.nsrc = 0;
    if (sp_run(&s, (const uint8_t *)(uintptr_t)fmt, args, nargs, &fend)) return -1;
    /* written range [out, out + wn): the output (truncated at room) plus the NUL */
    const uint32_t wn = (s.ret < room ? s.ret : room) + (nul ? 1u : 0u);
    if (wn) {
        const uint32_t fe = (uint32_t)(uintptr_t)fend;
        if (fmt < out + wn && fe > out) return -1;
        for (uint32_t i = 0; i < s.nsrc; i++) {   /* bytes the output covers before that conversion */
            uint32_t done = s.src_off[i] < room ? s.src_off[i] : room;
            if (done && s.src_lo[i] < out + done && s.src_hi[i] > out) return -1;
        }
    }
    const uint32_t total = s.ret;
    s.p = (uint8_t *)(uintptr_t)out; s.w = room; s.wet = 1; s.ret = 0;
    sp_run(&s, (const uint8_t *)(uintptr_t)fmt, args, nargs, &fend);
    if (nul) *s.p = 0;
    *ret = (int32_t)total;
    return 0;
}

uint32_t __real_func_00681230(SP_ARGS);
uint32_t __wrap_func_00681230(SP_ARGS) {   /* sprintf(buf, fmt, ...) */
    const uint32_t args[6] = { a2, a3, t0, t1, t2, t3 };
    int32_t r;
    if (!sp_do(a0, 0x7FFFFFFFu, 1, a1, args, 6, &r)) { dc_sprintf_st.native++; return (uint32_t)r; }
    dc_sprintf_st.orig++;
    return __real_func_00681230(SP_PASS);
}
uint32_t __real_func_00681140(SP_ARGS);
uint32_t __wrap_func_00681140(SP_ARGS) {   /* snprintf(buf, size, fmt, ...) */
    const uint32_t args[5] = { a3, t0, t1, t2, t3 };
    int32_t r;
    if (a1 <= 0x7FFFFFFFu && !sp_do(a0, a1 ? a1 - 1u : 0u, a1 != 0, a2, args, 5, &r)) { dc_sprintf_st.native++; return (uint32_t)r; }
    dc_sprintf_st.orig++;
    return __real_func_00681140(SP_PASS);
}
void dc_sprintf_report(void) {   /* PROF windows (src/prof/dc_prof.c) */
    printf("sprintf: %lu native, %lu original\n", (unsigned long)dc_sprintf_st.native, (unsigned long)dc_sprintf_st.orig);
}
