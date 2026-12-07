/* Dev tool (make WATCH=0xADDR): software write watch for one longword. Flycast does not emulate the SH-4 UBC, so
 * bulk writers are link-wrapped (Makefile WATCH_WRAPS) and every call whose destination range covers the watched
 * address is logged with caller, size and the value before/after. Not built into normal images. */
#ifdef DC_WATCH_ADDR
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <kos/dbgio.h>
#define W ((uintptr_t)DC_WATCH_ADDR)
static int nlog;
static void rep(const char *what, const void *d, size_t n, uint32_t before, void *ra) {
    if ((uintptr_t)d <= W && W < (uintptr_t)d + n && nlog++ < 200) {
        char b[160]; snprintf(b, sizeof b, "SWATCH %s dst %p n %u: %08lx -> %08lx caller %p\n", what, d, (unsigned)n,
                              (unsigned long)before, (unsigned long)*(volatile uint32_t *)W, ra); dbgio_write_str(b);
    }
}
#define B (*(volatile uint32_t *)W)
void *__real_memcpy(void *, const void *, size_t); void *__wrap_memcpy(void *d, const void *s, size_t n) { uint32_t o = B; void *r = __real_memcpy(d, s, n); rep("memcpy", d, n, o, __builtin_return_address(0)); return r; }
void *__real_memmove(void *, const void *, size_t); void *__wrap_memmove(void *d, const void *s, size_t n) { uint32_t o = B; void *r = __real_memmove(d, s, n); rep("memmove", d, n, o, __builtin_return_address(0)); return r; }
void *__real_memset(void *, int, size_t); void *__wrap_memset(void *d, int c, size_t n) { uint32_t o = B; void *r = __real_memset(d, c, n); rep("memset", d, n, o, __builtin_return_address(0)); return r; }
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
#endif
