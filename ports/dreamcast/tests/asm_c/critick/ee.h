/* Small EE (R5900 integer subset) interpreter for host tests: runs functions of the original SLUS code on PS2 memory mapped at
 * its own addresses. Integer / 64-bit / branch-likely / ldl-sdr / lq-sq / swc1-lwc1; anything else stops with a message.
 * hook[]: functions run natively instead (kernel, syscalls stubs, shims). */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef uint32_t u32; typedef uint64_t u64; typedef int32_t s32; typedef int64_t s64;
typedef struct { u64 r[32], h[32]; u64 hi, lo, hi1, lo1; u32 f[32]; } ee_t;
static ee_t E;
typedef void (*ee_hook)(void);
#define EE_T0 0xD0000u
#define EE_T1 0x700000u
static uint8_t *ee_text;                         /* original text, not mapped into the data addresses */
static ee_hook ee_hk[(EE_T1 - EE_T0) / 4];
static void ee_sethook(u32 a, ee_hook f) { ee_hk[(a - EE_T0) / 4] = f; }
static u32 (*ee_resolve)(u32);                   /* a computed target outside the text -> PS2 address */
static void (*ee_onstore)(u32 a, u32 n);
static long ee_steps, ee_limit = 50000000;
static u32 ee_callpc, ee_bypass;
static void (*ee_sys)(int n);          /* syscall instruction: number from v1 */
static int ee_yield; static u32 ee_pc;   /* set by a syscall that blocks: ee_go returns with the next pc in ee_pc */
static void (*ee_step)(void);           /* called every 64 instructions (interrupts) */
#define P(a) ((void *)(uintptr_t)((u32)(a) & 0x1FFFFFFFu))
#define SX(v) ((u64)(s64)(s32)(v))
static const char *ee_ctx;
static void ee_die(const char *w, u32 pc, u32 op) { fprintf(stderr, "ee: %s at %x (op %08x) called from %x\n", w, pc, op, ee_callpc); if (ee_ctx) fprintf(stderr, "   in%s\n", ee_ctx); exit(3); }
static inline u32 ee_f(u32 pc) { u32 w; memcpy(&w, ee_text + (pc - EE_T0), 4); return w; }
#define ST(a, n) do { if (ee_onstore) ee_onstore((u32)(a), n); } while (0)
static int ee_cc; static u32 ee_fa;
static void ee_fpu(u32 pc, u32 op) {
    u32 fmt = op >> 21 & 31, ft = op >> 16 & 31, fs = op >> 11 & 31, fd = op >> 6 & 31, fn = op & 63; float a, b, r;
    if (fmt == 0) { E.r[ft] = SX(E.f[fs]); return; } if (fmt == 4) { E.f[fs] = (u32)E.r[ft]; return; }
    if (fmt == 2) { E.r[ft] = fs == 31 ? ee_cc << 23 : 0x2e30; return; } if (fmt == 6) return;
    memcpy(&a, &E.f[fs], 4); memcpy(&b, &E.f[ft], 4);
    if (fmt == 0x14 && fn == 0x20) { r = (float)(s32)E.f[fs]; memcpy(&E.f[fd], &r, 4); return; }
    if (fmt != 0x10) ee_die("cop1", pc, op);
    switch (fn) {
    case 0: r = a + b; break; case 1: r = a - b; break; case 2: r = a * b; break; case 3: r = a / b; break; case 4: r = __builtin_sqrtf(b); break; case 5: r = __builtin_fabsf(a); break; case 6: r = a; break; case 7: r = -a; break;
    case 0x18: r = a + b; memcpy(&ee_fa, &r, 4); return; case 0x19: r = a - b; memcpy(&ee_fa, &r, 4); return; case 0x1A: r = a * b; memcpy(&ee_fa, &r, 4); return;
    case 0x1C: { float c; memcpy(&c, &ee_fa, 4); r = c + a * b; break; } case 0x1D: { float c; memcpy(&c, &ee_fa, 4); r = c - a * b; break; }
    case 0x24: E.f[fd] = (u32)(s32)a; return; case 0x28: r = a > b ? a : b; break; case 0x29: r = a < b ? a : b; break;
    case 0x30: ee_cc = 0; return; case 0x32: ee_cc = a == b; return; case 0x34: ee_cc = a < b; return; case 0x36: ee_cc = a <= b; return;
    default: ee_die("fpu", pc, op); return; }
    memcpy(&E.f[fd], &r, 4);
}
static void ee_one(u32 pc, u32 op) {
    u64 *r = E.r; u32 rs = op >> 21 & 31, rt = op >> 16 & 31, rd = op >> 11 & 31, sa = op >> 6 & 31; s32 im = (int16_t)op; u32 ui = op & 0xffff;
    u32 a = (u32)r[rs] + (u32)im; u64 v = 0; int d = rt;
    switch (op >> 26) {
    case 0: d = rd;
        switch (op & 63) {
        case 0x00: v = SX((u32)r[rt] << sa); break;            case 0x02: v = SX((u32)r[rt] >> sa); break;
        case 0x03: v = SX((s32)r[rt] >> sa); break;            case 0x04: v = SX((u32)r[rt] << (r[rs] & 31)); break;
        case 0x06: v = SX((u32)r[rt] >> (r[rs] & 31)); break;  case 0x07: v = SX((s32)r[rt] >> (r[rs] & 31)); break;
        case 0x0A: if (r[rt]) return; v = r[rs]; break;        case 0x0B: if (!r[rt]) return; v = r[rs]; break;
        case 0x0D: ee_die("break", pc, op); return;            case 0x0F: return;   /* sync */
        case 0x10: v = E.hi; break;                            case 0x12: v = E.lo; break;
        case 0x18: { s64 m = (s64)(s32)r[rs] * (s32)r[rt]; E.lo = SX(m); E.hi = SX(m >> 32); v = E.lo; break; }
        case 0x19: { u64 m = (u64)(u32)r[rs] * (u32)r[rt]; E.lo = SX(m); E.hi = SX(m >> 32); v = E.lo; break; }
        case 0x1A: if ((s32)r[rt]) { if ((s32)r[rs] == INT32_MIN && (s32)r[rt] == -1) { E.lo = SX(INT32_MIN); E.hi = 0; } else { E.lo = SX((s32)r[rs] / (s32)r[rt]); E.hi = SX((s32)r[rs] % (s32)r[rt]); } } return;
        case 0x1B: if ((u32)r[rt]) { E.lo = SX((u32)r[rs] / (u32)r[rt]); E.hi = SX((u32)r[rs] % (u32)r[rt]); } return;
        case 0x20: case 0x21: v = SX((u32)r[rs] + (u32)r[rt]); break; case 0x22: case 0x23: v = SX((u32)r[rs] - (u32)r[rt]); break;
        case 0x24: v = r[rs] & r[rt]; break; case 0x25: v = r[rs] | r[rt]; break; case 0x26: v = r[rs] ^ r[rt]; break; case 0x27: v = ~(r[rs] | r[rt]); break;
        case 0x2A: v = (s64)r[rs] < (s64)r[rt]; break; case 0x2B: v = r[rs] < r[rt]; break;
        case 0x2C: case 0x2D: v = r[rs] + r[rt]; break; case 0x2E: case 0x2F: v = r[rs] - r[rt]; break;
        case 0x14: v = r[rt] << (r[rs] & 63); break; case 0x16: v = r[rt] >> (r[rs] & 63); break; case 0x17: v = (u64)((s64)r[rt] >> (r[rs] & 63)); break;
        case 0x38: v = r[rt] << sa; break; case 0x3A: v = r[rt] >> sa; break; case 0x3B: v = (u64)((s64)r[rt] >> sa); break;
        case 0x3C: v = r[rt] << (sa + 32); break; case 0x3E: v = r[rt] >> (sa + 32); break; case 0x3F: v = (u64)((s64)r[rt] >> (sa + 32)); break;
        case 0x34: return;   /* teq (divide guard) */
        case 0x11: E.hi = r[rs]; return; case 0x13: E.lo = r[rs]; return;
        default: ee_die("special", pc, op); }
        break;
    case 0x08: case 0x09: v = SX((u32)r[rs] + (u32)im); break;  case 0x18: case 0x19: v = r[rs] + (u64)(s64)im; break;
    case 0x0A: v = (s64)r[rs] < (s64)im; break; case 0x0B: v = r[rs] < (u64)(s64)im; break;
    case 0x0C: v = r[rs] & ui; break; case 0x0D: v = r[rs] | ui; break; case 0x0E: v = r[rs] ^ ui; break; case 0x0F: v = SX(ui << 16); break;
    case 0x20: v = (u64)(s64)*(int8_t *)P(a); break; case 0x24: v = *(uint8_t *)P(a); break;
    case 0x21: v = (u64)(s64)*(int16_t *)P(a); break; case 0x25: v = *(uint16_t *)P(a); break;
    case 0x23: v = SX(*(u32 *)P(a)); break; case 0x27: v = *(u32 *)P(a); break;
    case 0x37: v = *(u64 *)P(a); break;
    case 0x1E: { a &= ~15u; u64 lo = *(u64 *)P(a); E.h[rt] = *(u64 *)P(a + 8); v = lo; break; }
    case 0x1F: a &= ~15u; ST(a, 16); *(u64 *)P(a) = r[rt]; *(u64 *)P(a + 8) = E.h[rt]; return;
    case 0x28: ST(a, 1); *(uint8_t *)P(a) = (uint8_t)r[rt]; return; case 0x29: ST(a, 2); *(uint16_t *)P(a) = (uint16_t)r[rt]; return;
    case 0x2B: ST(a, 4); *(u32 *)P(a) = (u32)r[rt]; return; case 0x3F: ST(a, 8); *(u64 *)P(a) = r[rt]; return;
    case 0x31: E.f[rt] = *(u32 *)P(a); return; case 0x39: ST(a, 4); *(u32 *)P(a) = E.f[rt]; return;
    case 0x1A: { u32 k = a & 7; u64 m = *(u64 *)P(a & ~7u); u32 s = (7 - k) * 8; v = m << s | (s ? r[rt] & ((1ull << s) - 1) : 0); break; }        /* ldl */
    case 0x1B: { u32 k = a & 7; u64 m = *(u64 *)P(a & ~7u); u32 s = k * 8; v = m >> s | (s ? r[rt] & ~(~0ull >> s) : 0); break; }                 /* ldr */
    case 0x2C: { u32 k = a & 7; ST(a & ~7u, k + 1); for (u32 i = 0; i <= k; i++) *(uint8_t *)P((a & ~7u) + i) = (uint8_t)(r[rt] >> ((7 - k + i) * 8)); return; } /* sdl */
    case 0x2D: { u32 k = a & 7; ST(a, 8 - k); for (u32 i = k; i < 8; i++) *(uint8_t *)P((a & ~7u) + i) = (uint8_t)(r[rt] >> ((i - k) * 8)); return; }           /* sdr */
    case 0x22: { u32 k = a & 3; u32 m = *(u32 *)P(a & ~3u); u32 s = (3 - k) * 8; v = SX(m << s | (s ? (u32)r[rt] & ((1u << s) - 1) : 0)); break; }
    case 0x26: { u32 k = a & 3; u32 m = *(u32 *)P(a & ~3u); u32 s = k * 8; v = SX(m >> s | (s ? (u32)r[rt] & ~(~0u >> s) : 0)); break; }
    case 0x2A: { u32 k = a & 3; ST(a & ~3u, k + 1); for (u32 i = 0; i <= k; i++) *(uint8_t *)P((a & ~3u) + i) = (uint8_t)(r[rt] >> ((3 - k + i) * 8)); return; }
    case 0x2E: { u32 k = a & 3; ST(a, 4 - k); for (u32 i = k; i < 4; i++) *(uint8_t *)P((a & ~3u) + i) = (uint8_t)(r[rt] >> ((i - k) * 8)); return; }
    case 0x2F: case 0x33: return;   /* cache, pref */
    case 0x10: if ((op >> 21 & 31) == 0 && (op >> 11 & 31) == 12) { v = 0x10001; d = rt; break; } ee_die("cop0", pc, op); return;
    case 0x11: ee_fpu(pc, op); return;
    case 0x1C: d = rd;
        switch (op & 63) {
        case 0x18: { s64 m = (s64)(s32)r[rs] * (s32)r[rt]; E.lo1 = SX((u32)m); E.hi1 = SX((u32)(m >> 32)); v = E.lo1; break; }
        case 0x00: { s64 m = (s64)(((u64)(u32)E.hi << 32) | (u32)E.lo) + (s64)(s32)r[rs] * (s32)r[rt]; E.lo = SX((u32)m); E.hi = SX((u32)(m >> 32)); v = E.lo; break; }
        case 0x1A: if ((s32)r[rt]) { E.lo1 = SX((s32)r[rs] / (s32)r[rt]); E.hi1 = SX((s32)r[rs] % (s32)r[rt]); } return;
        case 0x10: v = E.hi1; break; case 0x12: v = E.lo1; break;
        default: ee_die("mmi", pc, op); }
        break;
    default: ee_die("opcode", pc, op); }
    if (d) r[d] = v;
}
static void ee_go(u32 pc) {   /* runs until the function returns to EE_RET */
#define EE_RET 0x00000008u
    for (;;) {
        if (pc == EE_RET) return;
        if (pc < EE_T0 || pc >= EE_T1) { u32 q = ee_resolve ? ee_resolve(pc) : 0; if (!q) ee_die("target", pc, 0); pc = q; }
        if (ee_hk[(pc - EE_T0) / 4] && !(ee_bypass == pc && (ee_bypass = 0, 1))) { u32 ra = (u32)E.r[31]; ee_callpc = pc; ee_hk[(pc - EE_T0) / 4](); pc = ra; continue; }
        if (++ee_steps > ee_limit) ee_die("step limit", pc, 0);
        if (ee_step) ee_step();
        u32 op = ee_f(pc);
        if (op == 0x0000000C) { ee_pc = pc + 4; ee_sys((int)(s32)E.r[3]); pc += 4; if (ee_yield) { ee_yield = 0; ee_pc = pc; return; } continue; }
        u32 rs = op >> 21 & 31, rt = op >> 16 & 31, t = pc + 4 + ((u32)(int16_t)op << 2); int br = -1, lk = 0, lik = 0; u32 tg = t;
        s64 A = (s64)E.r[rs], B = (s64)E.r[rt];
        switch (op >> 26) {
        case 0: if ((op & 63) == 8) { br = 1; tg = (u32)A; } else if ((op & 63) == 9) { br = 1; tg = (u32)A; lk = 1; } break;
        case 1: switch (rt) { case 0: br = A < 0; break; case 1: br = A >= 0; break; case 2: br = A < 0; lik = 1; break; case 3: br = A >= 0; lik = 1; break; default: ee_die("regimm", pc, op); } break;
        case 0x11: if (rs == 8) { br = (rt & 1) == ee_cc; lik = rt >> 1 & 1; } break;
        case 2: br = 1; tg = (pc & 0xF0000000u) | (op & 0x3FFFFFFu) << 2; break;
        case 3: br = 1; lk = 1; tg = (pc & 0xF0000000u) | (op & 0x3FFFFFFu) << 2; ee_callpc = pc; break;
        case 4: br = A == B; break; case 5: br = A != B; break; case 6: br = A <= 0; break; case 7: br = A > 0; break;
        case 0x14: br = A == B; lik = 1; break; case 0x15: br = A != B; lik = 1; break; case 0x16: br = A <= 0; lik = 1; break; case 0x17: br = A > 0; lik = 1; break;
        }
        if (br < 0) { ee_one(pc, op); pc += 4; continue; }
        if (lk) E.r[31] = pc + 8;
        if (br || !lik) ee_one(pc + 4, ee_f(pc + 4));
        pc = br ? tg : pc + 8;
    }
}
static u32 ee_call(u32 fn, u32 a0, u32 a1, u32 a2, u32 a3) {
    ee_t s = E; u32 sp = (u32)E.r[29];
    E.r[4] = SX(a0); E.r[5] = SX(a1); E.r[6] = SX(a2); E.r[7] = SX(a3); E.r[29] = SX((sp - 0x40) & ~15u); E.r[31] = EE_RET;
    ee_go(fn);
    u32 v = (u32)E.r[2]; E = s; return v;
}
