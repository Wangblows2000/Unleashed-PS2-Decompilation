/* Runtime for host execution of a translated call closure (tests/asm_c/closure_host.py, run_strtod_host.sh).
 * The binary is linked non-PIE at 0x40000000 so host code addresses fit the translated u32 registers; the PS2 space
 * 0x10000-0x02000000 is plain RW memory with the data window 0x600000.. loaded from PSDATA (build/psdata.bin); MIPS
 * frames come from a bump stack at 0x30000000. SDK aliases the closure calls are implemented natively here. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32; typedef uint8_t u8;

extern "C" {
volatile u32 dc_mips_argsp; volatile u32 dc_trace[32]; volatile u32 dc_trace_i; u32 dc_ee_sa;
f32 dc_vu0_vf[32][4]; f32 dc_vu0_acc[4]; f32 dc_vu0_q, dc_vu0_i; u32 dc_vu0_vi[32]; f32 dc_vu0_sink[4];
struct CEnt { u32 a; void *f; };
extern const CEnt ch_tab[];
}
static const uintptr_t FR_LO = 0x30000000u, FR_HI = 0x30100000u;
static uintptr_t hsp = FR_HI;
unsigned long ch_calls;   /* frames pushed: a progress counter for the hang detector */

extern "C" unsigned char *ch_fpush(unsigned n) {
    if (hsp - n < FR_LO) { fprintf(stderr, "closure_rt: MIPS frame stack overflow\n"); abort(); }
    hsp -= n; ch_calls++; return (unsigned char *)hsp;
}
extern "C" void ch_fpop(unsigned n) { hsp += n; }
static void die(const char *what, u32 x) {
    fprintf(stderr, "closure_rt: %s 0x%08x (last entries:", what, x);
    for (int k = 1; k <= 8; k++) fprintf(stderr, " %08x", dc_trace[(dc_trace_i - k) & 31]);
    fprintf(stderr, ")\n"); abort();
}
extern "C" void *mips_resolve(u32 addr) {
    for (const CEnt *e = ch_tab; e->f; e++) if (e->a == addr) return e->f;
    if (addr >= 0x40000000u && addr < 0x50000000u) return (void *)(uintptr_t)addr;   /* host code address (&func) */
    die("mips_resolve: target outside the closure", addr); return 0;
}
extern "C" void *mips_resolve_w(u32 addr, u32, u32, u32) { return mips_resolve(addr); }
extern "C" void mips_bad_jump(const char *fn, u32 t) { fprintf(stderr, "%s: ", fn); die("bad jump", t); }
extern "C" void mips_trap_insn(const char *insn, const char *fn) { fprintf(stderr, "%s in %s: ", insn, fn); die("trap", 0); }
extern "C" void dc_mips_cache_line(u32) {}
extern "C" u32 ps2_cop0_status(void) { return 0; }
extern "C" void ps2_cop0_set_status(u32) {}
extern "C" u32 ps2_cop0_count(void) { return 0; }
extern "C" void ps2_di(void) {}
extern "C" void ps2_ei(void) {}
extern "C" int ps2_cpcond0(void) { return 0; }
extern "C" void dc_vu0_callms(u32) { die("vu0 callms", 0); }
extern "C" void dc_vu0_callmsr(void) { die("vu0 callmsr", 0); }
extern "C" u32 ps2_syscall(int32_t num, u32, u32, u32, u32, u32) { die("syscall", (u32)num); return 0; }
#define HW(n) extern "C" void n(void) { die(#n, 0); }
HW(dc_hw_w8) HW(dc_hw_w16) HW(dc_hw_w32) HW(dc_hw_w64) HW(dc_hw_w128) HW(dc_hw_r8) HW(dc_hw_r16) HW(dc_hw_r32) HW(dc_hw_r64)
HW(dc_hw_r128) HW(dc_ptmf_scall) HW(dc_ptmf_scall_f) HW(dc_ptmf_scall4) HW(dc_ptmf_scall4_f)

/* SDK aliases (src/game/sdk_map.txt; the port links these natively) */
#define P(x) ((void *)(uintptr_t)(x))
extern "C" u32 func_0067ECC8(u32 d, u32 c, u32 n) { memset(P(d), (int)(c & 0xFF), n); return d; }   /* memset */
extern "C" u32 func_0067E998(u32 s, u32 c, u32 n) { void *r = memchr(P(s), (int)(c & 0xFF), n); return (u32)(uintptr_t)r; }
extern "C" u32 func_00681AF0(u32 s) { return (u32)strlen((const char *)P(s)); }                     /* strlen */
extern "C" u32 func_00658960(u32 incr) {   /* dc_ps2_sbrk: brk word 0x77BF64, heap up to the mapped 0x02000000 */
    volatile u32 *brk = (volatile u32 *)P(0x77BF64); u32 old = *brk;
    if (old + incr > 0x02000000u) return 0xFFFFFFFFu;
    *brk = old + incr; return old;
}

void ch_map(const char *psdata) {
    void *m = mmap(P(0x10000), 0x02000000 - 0x10000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    void *f = mmap(P(FR_LO), FR_HI - FR_LO, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    if (m != P(0x10000) || f != P(FR_LO)) { perror("closure_rt: mmap"); exit(2); }
    FILE *fp = fopen(psdata, "rb");
    if (!fp) { perror(psdata); exit(2); }
    size_t n = fread(P(0x600000), 1, 0x3A6980, fp); fclose(fp);
    if (n != 0x3A6980) { fprintf(stderr, "closure_rt: %s: %zu bytes\n", psdata, n); exit(2); }
}
