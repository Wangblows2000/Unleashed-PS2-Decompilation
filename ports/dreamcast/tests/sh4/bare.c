/* What a test program for KallistiOS needs to run on sh4run: start, printf (%s %c %d %u %x with width, 0 and l), thd_sleep (the end).  TEST ONLY */
#include <stdarg.h>
#include <stdint.h>
int main(int, char **);
static void ch(int c) { register int r4 __asm__("r4") = c; __asm__ __volatile__("trapa #0" : : "r"(r4) : "memory"); }
void thd_sleep(unsigned ms) { (void)ms; register int r4 __asm__("r4") = 0; __asm__ __volatile__("trapa #1" : : "r"(r4)); for (;;) ; }
void _start(void) { main(0, 0); thd_sleep(0); }
int puts(const char *s) { while (*s) ch(*s++); ch('\n'); return 0; }
int putchar(int c) { ch(c); return c; }
int printf(const char *f, ...) {
    va_list a; va_start(a, f);
    for (; *f; f++) {
        if (*f != '%') { ch(*f); continue; }
        int z = 0, w = 0; f++; if (*f == '0') z = 1; while (*f >= '0' && *f <= '9') w = w * 10 + *f++ - '0'; while (*f == 'l') f++;
        if (*f == '%') { ch('%'); continue; }
        if (*f == 's') { const char *s = va_arg(a, const char *); while (*s) ch(*s++); continue; }
        uint32_t v = va_arg(a, uint32_t); if (*f == 'c') { ch((int)v); continue; }
        char b[12]; int n = 0; const uint32_t base = *f == 'x' ? 16 : 10, neg = *f == 'd' && (int32_t)v < 0; if (neg) v = -v;
        do b[n++] = "0123456789abcdef"[v % base]; while (v /= base);
        if (neg) b[n++] = '-';
        while (w-- > n) ch(z ? '0' : ' ');
        while (n) ch(b[--n]);
    }
    va_end(a); return 0;
}
