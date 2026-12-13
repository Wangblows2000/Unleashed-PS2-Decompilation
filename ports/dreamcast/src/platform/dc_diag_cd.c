/* Boot diagnostics, built only with `make DIAG=1` (Makefile wraps these originals via ld --wrap): libcdvd DiskReady
 * (0x670B98) results, startup loader state dumps, and a heap-free validator. Not part of normal builds. */
#include <stdint.h>
#include <stdio.h>
extern uint32_t __real_func_00670B98(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                                     float, float, float, float, float, float, float, float);
uint32_t __wrap_func_00670B98(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2,
                              uint32_t t3, float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19) {
    static unsigned n; static uint32_t last = 0xDEAD;
    uint32_t r = __real_func_00670B98(a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
    if (r != last || ++n % 5000 == 0) { printf("DIAG DiskReady(%u) -> %u (n %u, caller %p)\n", (unsigned)a0, (unsigned)r, n, __builtin_return_address(0)); last = r; }
    if (n == 2000 || n == 30000) {   /* memory-card manager (inst2 = 0x8759C0) state words */
        printf("DIAG mc@n%u:", n);
        for (int k = 0; k < 0xC0; k += 4) printf("%s%08lx", k % 32 ? " " : "\n  ", (unsigned long)*(volatile uint32_t *)(0x008759C0u + k));
        printf("\n");
    }
    if (n == 2000) {   /* fs interface table (func_000E3D60 copy of PS2Skeleton_vfunc08's struct) */
        printf("DIAG fsif:"); for (int k = 0; k < 0x50; k += 4) printf(" %08lx", (unsigned long)*(volatile uint32_t *)(0x0087C370u + k));
        printf(" ready %u\n", *(volatile uint8_t *)0x0087C3DCu);
    }
    if (n == 2000) {   /* failing file request of the I/O manager (0x872C6C)->+0x20 */
        uint32_t m = *(volatile uint32_t *)0x00872C6Cu, q = m ? *(volatile uint32_t *)(m + 0x20) : 0;
        if (q) printf("DIAG fio req %08lx: state %ld err %ld flags %lx id %ld name '%.60s'\n", (unsigned long)q,
                      (long)*(volatile int32_t *)q, (long)*(volatile int32_t *)(q + 4), (unsigned long)*(volatile uint32_t *)(q + 8),
                      (long)*(volatile int32_t *)(q + 0x18), (const char *)(q + 0x1C));
    }
    if (n == 2000) {   /* one-shot state dump: frame object and its vtable */
        uint32_t o = *(volatile uint32_t *)0x00872CACu, i1 = *(volatile uint32_t *)0x00872C08u;
        printf("DIAG frameobj %08lx:", (unsigned long)o);
        for (int k = 0; k < 8 && o; k++) printf(" %08lx", (unsigned long)((volatile uint32_t *)o)[k]);
        if (o) { uint32_t vt = ((volatile uint32_t *)o)[0]; printf("\nDIAG vt %08lx:", (unsigned long)vt);
                 for (int k = 0; k < 8 && vt >= 0x600000 && vt < 0xF00000; k++) printf(" %08lx", (unsigned long)((volatile uint32_t *)vt)[k]); }
        if (i1) printf("\nDIAG inst1 f28 %ld f2C %ld", (long)((volatile int32_t *)i1)[0x28 / 4], (long)((volatile int32_t *)i1)[0x2C / 4]);
        printf("\n");
    }
    return r;
}
#define DIAGW(name) extern int __real_##name(void *); \
    int __wrap_##name(void *p) { static unsigned n; static int last = -99; int r = __real_##name(p) & 0xFF; \
        if (r != last || ++n % 5000 == 0) { printf("DIAG " #name "(%p) -> %d (n %u)\n", p, r, n); last = r; } return r; }
DIAGW(StartupDump_UpdateLoad)
DIAGW(func_0010D150)
extern int __real_func_00462890(void *);
int __wrap_func_00462890(void *p) {
    static unsigned n; int r = __real_func_00462890(p) & 0xFF;
    if (++n == 20000 || n == 200000) {
        volatile uint8_t *b = p; uint32_t m = *(volatile uint32_t *)0x00872C6Cu, q = m ? *(volatile uint32_t *)(m + 0x20) : 0;
        printf("DIAG loader %p n %u r %d st58 %u st59 %u; fio mgr %08lx req %08lx", p, n, r, b[0x58], b[0x59], (unsigned long)m, (unsigned long)q);
        if (q) printf(" state %ld err %ld flags %lx id %ld h %08lx", (long)*(volatile int32_t *)q, (long)*(volatile int32_t *)(q + 4),
                      (unsigned long)*(volatile uint32_t *)(q + 8), (long)*(volatile int32_t *)(q + 0x18), (unsigned long)*(volatile uint32_t *)(q + 0xA4));
        printf("\n  obj:"); for (int k = 0x40; k < 0xA0; k += 4) printf(" %08lx", (unsigned long)*(volatile uint32_t *)((uintptr_t)p + k));
        if (m) { printf("\n  mgr:"); for (int k = 0; k < 0x40; k += 4) printf(" %08lx", (unsigned long)*(volatile uint32_t *)(m + k)); }
        printf("\n");
    }
    return r;
}

/* DIAG: original heap free func_000D54F0(p): block header is the 0x40 bytes before p, owner word p[-1]. */
extern void __real_func_000D54F0(void *);
void __wrap_func_000D54F0(void *p) {
    uint32_t a = (uint32_t)(uintptr_t)p, own = *(volatile uint32_t *)(uintptr_t)(a - 4);
    if (own != 0xFEFEFEFEu && (own < 0x00877280u || own >= 0x00877280u + 12 * 0x30)) {
        printf("DIAG FREE bad block %08X owner %08X ra %p\n", (unsigned)a, (unsigned)own, __builtin_return_address(0));
        for (uint32_t q = a - 0x60; q < a + 0x20; q += 16)
            printf("DIAG %08X: %08X %08X %08X %08X\n", (unsigned)q, (unsigned)*(volatile uint32_t *)(uintptr_t)q,
                   (unsigned)*(volatile uint32_t *)(uintptr_t)(q + 4), (unsigned)*(volatile uint32_t *)(uintptr_t)(q + 8),
                   (unsigned)*(volatile uint32_t *)(uintptr_t)(q + 12));
    }
    extern void dc_heaplog_free(uint32_t) __attribute__((weak));   /* HEAPLOG=1 builds: dc_heapcfg.c owner log */
    if (dc_heaplog_free) dc_heaplog_free(a);
    __real_func_000D54F0(p);
}
