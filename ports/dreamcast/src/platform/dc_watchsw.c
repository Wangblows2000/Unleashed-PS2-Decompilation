/* Dev tool (make WATCH=0xADDR): software write watch for one longword. Flycast does not emulate the SH-4 UBC, so
 * bulk writers are link-wrapped (Makefile WATCH_WRAPS) and every call whose destination range covers the watched
 * address is logged with caller, size and the value before/after. Not built into normal images. */
#ifdef DC_WATCH_ADDR
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <kos/dbgio.h>
#include "dc_memfast.h"   /* memcpy/memset are always wrapped (GAME_WRAPS): these override dc_memfast.c's weak wraps */
#define W ((uintptr_t)DC_WATCH_ADDR)
static int nlog;
/* armed by dc_watch_install (dc_watchdog_start, after the PS2 window and ANON regions are mapped): a game-heap address
 * read earlier (zvram / psmem init memsets) takes an unhandled TLB miss and hangs the boot */
volatile int dc_watch_armed;
static void rep(const char *what, const void *d, size_t n, uint32_t before, void *ra) {
    if (dc_watch_armed && (uintptr_t)d <= W && W < (uintptr_t)d + n && nlog++ < 200) {
        char b[160]; snprintf(b, sizeof b, "SWATCH %s dst %p n %u: %08lx -> %08lx caller %p\n", what, d, (unsigned)n,
                              (unsigned long)before, (unsigned long)*(volatile uint32_t *)W, ra); dbgio_write_str(b);
    }
}
#define B (dc_watch_armed ? *(volatile uint32_t *)W : 0u)
void *__wrap_memcpy(void *d, const void *s, size_t n) { uint32_t o = B; void *r = dc_memfast_cpy(d, s, n); rep("memcpy", d, n, o, __builtin_return_address(0)); return r; }
void *__real_memmove(void *, const void *, size_t); void *__wrap_memmove(void *d, const void *s, size_t n) { uint32_t o = B; void *r = __real_memmove(d, s, n); rep("memmove", d, n, o, __builtin_return_address(0)); return r; }
void *__wrap_memset(void *d, int c, size_t n) { uint32_t o = B; void *r = dc_memfast_set(d, c, n); rep("memset", d, n, o, __builtin_return_address(0)); return r; }
char *__real_strcpy(char *, const char *); char *__wrap_strcpy(char *d, const char *s) { uint32_t o = B; char *r = __real_strcpy(d, s); rep("strcpy", d, strlen(d) + 1, o, __builtin_return_address(0)); return r; }
char *__real_strncpy(char *, const char *, size_t); char *__wrap_strncpy(char *d, const char *s, size_t n) { uint32_t o = B; char *r = __real_strncpy(d, s, n); rep("strncpy", d, n, o, __builtin_return_address(0)); return r; }
char *__real_strcat(char *, const char *); char *__wrap_strcat(char *d, const char *s) { uint32_t o = B; char *r = __real_strcat(d, s); rep("strcat", d, strlen(d) + 1, o, __builtin_return_address(0)); return r; }
int __wrap_sprintf(char *d, const char *f, ...) { va_list a; va_start(a, f); uint32_t o = B; int r = vsprintf(d, f, a); va_end(a); rep("sprintf", d, r + 1, o, __builtin_return_address(0)); return r; }
typedef uint32_t (*gfn)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, float, float, float, float, float, float, float, float);
#define GWRAP(name, what) \
    uint32_t __real_##name(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, float, float, float, float, float, float, float, float); \
    uint32_t __wrap_##name(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2, uint32_t t3, float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19) { \
        uint32_t o = B; uint32_t r = __real_##name(a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19); \
        rep(what, (void *)(uintptr_t)a0, a2, o, __builtin_return_address(0)); return r; }
GWRAP(func_0067EB10, "game memcpy")
GWRAP(func_0067EBC0, "game memmove")
int32_t __real_ADXF_ReadNw(void *, int32_t, void *); int32_t __wrap_ADXF_ReadNw(void *f, int32_t n, void *buf) { uint32_t o = B; int32_t r = __real_ADXF_ReadNw(f, n, buf); rep("ADXF_ReadNw", buf, (size_t)(n > 0 ? n : 0) * 2048, o, __builtin_return_address(0)); return r; }
/* Task tree check before the original walker func_000E48A0 (children +0x14, siblings +0x0C, vtable +0x1C; slots 0x08/0x10/
 * 0x14/0x1C are called). Logs every node whose vtable slot is null, with the node words and its parent. */
static int ntask;
static uint32_t *dc_task_roots; static int dc_task_nroots;
static void taskchk(uint32_t n, uint32_t parent, int depth);
void dc_null_call_hook(uint32_t r9) { ntask = 0; char b[200]; snprintf(b, sizeof b, "TASKCHK at null call: roots %d r9 %08lx\n", dc_task_nroots, (unsigned long)r9); dbgio_write_str(b);
    if (r9 >= 0x00100000u && r9 < 0x02000000u) { int k = snprintf(b, sizeof b, "TASKCHK r9 node:"); for (int i = 0; i < 12; i++) k += snprintf(b + k, sizeof b - k, " %08lx", (unsigned long)*(volatile uint32_t *)(r9 + 4 * i)); snprintf(b + k, sizeof b - k, "\n"); dbgio_write_str(b);
        uint32_t vt = *(volatile uint32_t *)(r9 + 0x1C); if (vt >= 0x00100000u && vt < 0x02000000u) { k = snprintf(b, sizeof b, "TASKCHK r9 vt %08lx:", (unsigned long)vt); for (int i = 0; i < 10; i++) k += snprintf(b + k, sizeof b - k, " %08lx", (unsigned long)*(volatile uint32_t *)(vt + 4 * i)); snprintf(b + k, sizeof b - k, "\n"); dbgio_write_str(b); } }
    for (int i = 0; i < dc_task_nroots; i++) { snprintf(b, sizeof b, "TASKCHK root %08lx\n", (unsigned long)dc_task_roots[i]); dbgio_write_str(b); } for (int i = 0; i < dc_task_nroots; i++) taskchk(*(volatile uint32_t *)(dc_task_roots[i] + 0x14), dc_task_roots[i], 0); }
static void taskchk(uint32_t n, uint32_t parent, int depth) {
    for (int guard = 0; n && guard < 4096 && depth < 32; guard++) {
        uint32_t vt = *(volatile uint32_t *)(n + 0x1C);
        int bad = !vt || !*(volatile uint32_t *)(vt + 0x08) || !*(volatile uint32_t *)(vt + 0x10) ||
                  !*(volatile uint32_t *)(vt + 0x14) || !*(volatile uint32_t *)(vt + 0x1C);
        if (bad && ntask++ < 8) {
            char b[256]; int k = snprintf(b, sizeof b, "TASKCHK node %08lx parent %08lx depth %d vt %08lx:", (unsigned long)n, (unsigned long)parent, depth, (unsigned long)vt);
            for (int i = 0; i < 12; i++) k += snprintf(b + k, sizeof b - k, " %08lx", (unsigned long)*(volatile uint32_t *)(n + 4 * i));
            snprintf(b + k, sizeof b - k, "\n"); dbgio_write_str(b);
            if (vt) { k = snprintf(b, sizeof b, "TASKCHK  vt words:"); for (int i = 0; i < 10; i++) k += snprintf(b + k, sizeof b - k, " %08lx", (unsigned long)*(volatile uint32_t *)(vt + 4 * i));
                      snprintf(b + k, sizeof b - k, "\n"); dbgio_write_str(b); }
        }
        taskchk(*(volatile uint32_t *)(n + 0x14), n, depth + 1);
        n = *(volatile uint32_t *)(n + 0x0C);
    }
}
uint32_t __real_func_000E48A0(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, float, float, float, float, float, float, float, float);
uint32_t __wrap_func_000E48A0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2, uint32_t t3, float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19) {
    static uint32_t roots[16]; static int nr; int i;
    for (i = 0; i < nr && roots[i] != a0; i++) ;
    if (i == nr && nr < 16) roots[nr++] = a0;
    dc_task_roots = roots; dc_task_nroots = nr;
    taskchk(*(volatile uint32_t *)(a0 + 0x14), a0, 0);
    return __real_func_000E48A0(a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
}
#endif

