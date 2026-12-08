/* Stack-argument runtime test (docs/ABI_AUDIT.md section 15; tests/audit/stackarg/run.py builds it twice: fixture
 * compiled with the build's mwret.so and with the stack-arg pass, run in flycast-headless).
 * sa_probe calls a fixture function the way a caller that declares only register arguments does: r4-r7 set, NO
 * outgoing area, 16 canary bytes at the callee's entry sp (what the real caller keeps there: its locals / saved PR,
 * MAutoSave pc=0x10). It reports how many of those words the callee changed. Full-argument calls check results. */
#include <kos.h>
#include <stdio.h>
#include <string.h>

typedef long long s64;
struct P8 { int a, b; };
struct R12 { int x, y, z; };
struct C { int v; };
int fx_addr5(int, int, int, int, int);
s64 fx_pair(int, int, int, s64);
float fx_f9(float, float, float, float, float, float, float, float, float);
int fx_agg(int, int, int, int, struct P8);
void fx_ret_ptr(struct R12 *, int, int, int, int) __asm__("_fx_ret");   /* aggregate return: pointer in r4 (mwret) */
int C_m(struct C *, int, int, int, int) __asm__("__ZN1C1mEiiii");
int fx_coal(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
int fx_read(int, int, int, int, int, int);
int fx_va(int, ...);

static volatile int sunk;
void sa_sink(void *p) { sunk += *(volatile int *)p; }
int sa_use(int x) { return x * 3 + 1 - (x >> 2); }

/* r4 = fn, r5 = 4 register words, r6 = canary, r7 = &r0 result; returns changed words of the 16 at the callee's sp */
int sa_probe(void *fn, const int *regs, unsigned canary, int *res);
__asm__(".text\n.align 2\n.global _sa_probe\n_sa_probe:\n"
        "  sts.l pr,@-r15\n  mov.l r8,@-r15\n  mov.l r9,@-r15\n  mov.l r10,@-r15\n  add #-16,r15\n"
        "  mov r4,r8\n  mov r6,r9\n  mov r7,r10\n"
        "  mov.l r9,@r15\n  mov.l r9,@(4,r15)\n  mov.l r9,@(8,r15)\n  mov.l r9,@(12,r15)\n"
        "  mov.l @r5,r4\n  mov.l @(8,r5),r6\n  mov.l @(12,r5),r7\n  mov.l @(4,r5),r5\n"
        "  jsr @r8\n  nop\n"
        "  mov.l r0,@r10\n  mov #4,r0\n"
        "  mov.l @r15,r1\n  cmp/eq r1,r9\n  movt r2\n  sub r2,r0\n"
        "  mov.l @(4,r15),r1\n  cmp/eq r1,r9\n  movt r2\n  sub r2,r0\n"
        "  mov.l @(8,r15),r1\n  cmp/eq r1,r9\n  movt r2\n  sub r2,r0\n"
        "  mov.l @(12,r15),r1\n  cmp/eq r1,r9\n  movt r2\n  sub r2,r0\n"
        "  add #16,r15\n  mov.l @r15+,r10\n  mov.l @r15+,r9\n  mov.l @r15+,r8\n  lds.l @r15+,pr\n  rts\n  nop\n");

static int fails;
static void chk(const char *what, long long got, long long want) {
    printf("SATEST %s %-28s got %lld want %lld\n", got == want ? "ok  " : "FAIL", what, got, want);
    if (got != want) fails++;
}
static void probe(const char *name, void *fn, int r4, int r5, int r6, int r7) {
    int regs[4] = {r4, r5, r6, r7}, res = 0;
    int bad = sa_probe(fn, regs, 0x5A5A5A00u, &res);
    printf("SAPROBE %-10s changed %d result %d\n", name, bad, res);   /* changed > 0 = caller frame corrupted */
}

int main(int argc, char **argv) {
    static struct R12 rbuf;
    struct C c = {7};
    struct P8 p = {10, 20};
    /* full-argument calls: results (identical with and without the stack-arg pass) */
    chk("fx_addr5", fx_addr5(1, 2, 3, 4, 5), 8);
    chk("fx_pair", fx_pair(1, 2, 3, 100LL << 32), (100LL << 32) + 4);
    chk("fx_f9 *4", (long long)(fx_f9(1, 2, 3, 4, 5, 6, 7, 8, 9) * 4), 72);
    chk("fx_agg", fx_agg(1, 2, 3, 4, p), 31);
    struct R12 r;
    fx_ret_ptr(&r, 1, 2, 3, 4);
    chk("fx_ret", r.x * 10000 + r.y * 100 + r.z, 50203);
    chk("C::m", C_m(&c, 1, 2, 3, 4), 17);
    int coal = fx_coal(1, 2, 3, 4, 5, 3, 7, 9);
    printf("SAVALUE fx_coal %d\n", coal);
    chk("fx_read", fx_read(1, 2, 3, 4, 5, 6), 26);
    chk("fx_va", fx_va(6, 1, 2, 3, 4, 5, 6), 21);
    /* register-only callers (no outgoing area): canary words at the callee's entry sp */
    probe("fx_addr5", (void *)fx_addr5, 1, 2, 3, 4);
    probe("fx_pair", (void *)fx_pair, 1, 2, 3, 4);
    probe("fx_f9", (void *)fx_f9, 0, 0, 0, 0);
    probe("fx_agg", (void *)fx_agg, 1, 2, 3, 4);
    probe("fx_ret", (void *)fx_ret_ptr, (int)&rbuf, 2, 3, 4);
    probe("C::m", (void *)C_m, (int)&c, 2, 3, 4);
    probe("fx_coal", (void *)fx_coal, 1, 2, 3, 4);
    probe("fx_read", (void *)fx_read, 1, 2, 3, 4);
    printf("SATEST DONE %d failures\n", fails);
    return 0;
}
