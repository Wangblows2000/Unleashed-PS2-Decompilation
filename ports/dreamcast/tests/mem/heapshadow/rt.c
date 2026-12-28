/* freestanding i386 runtime for the heap-shadow harness: syscalls, mem*, printing */
typedef unsigned int u32;
static int sys(int n, int a, int b, int c) { int r; __asm__ volatile("int $0x80" : "=a"(r) : "a"(n), "b"(a), "c"(b), "d"(c) : "memory"); return r; }
static int sys6(int n, int a, int b, int c, int d, int e, int f) {
    int r;
    __asm__ volatile("push %%ebp\n\tmov %7, %%ebp\n\tint $0x80\n\tpop %%ebp" : "=a"(r)
                     : "a"(n), "b"(a), "c"(b), "d"(c), "S"(d), "D"(e), "g"(f) : "memory");
    return r;
}
void rt_exit(int c) { sys(1, c, 0, 0); for (;;); }
int rt_write(const void *p, int n) { return sys(4, 1, (int)p, n); }
int rt_open(const char *p) { return sys(5, (int)p, 0, 0); }
int rt_read(int fd, void *p, int n) { return sys(3, fd, (int)p, n); }
void *rt_mmap_fixed(u32 addr, u32 len) {   /* mmap2: PROT_READ|WRITE, MAP_PRIVATE|ANON|FIXED */
    return (void *)sys6(192, (int)addr, (int)len, 3, 0x22 | 0x10, -1, 0);
}
void *memset(void *d, int c, unsigned n) { unsigned char *p = d; while (n--) *p++ = (unsigned char)c; return d; }
void *memcpy(void *d, const void *s, unsigned n) { unsigned char *p = d; const unsigned char *q = s; while (n--) *p++ = *q++; return d; }
void *memmove(void *d, const void *s, unsigned n) {
    unsigned char *p = d; const unsigned char *q = s;
    if (p < q) while (n--) *p++ = *q++; else { p += n; q += n; while (n--) *--p = *--q; }
    return d;
}
int memcmp(const void *a, const void *b, unsigned n) {
    const unsigned char *p = a, *q = b;
    for (; n; n--, p++, q++) if (*p != *q) return *p < *q ? -1 : 1;
    return 0;
}
static char obuf[4096]; static int on;
void rt_flush(void) { if (on) rt_write(obuf, on); on = 0; }
void ps(const char *s) { while (*s) { if (on == sizeof obuf) rt_flush(); obuf[on++] = *s++; } }
void pu(u32 v) { char b[12]; int i = 11; b[i] = 0; do { b[--i] = (char)('0' + v % 10); v /= 10; } while (v); ps(b + i); }
void px(u32 v) { char b[9]; for (int i = 7; i >= 0; i--, v >>= 4) b[i] = "0123456789abcdef"[v & 15]; b[8] = 0; ps(b); }
void dc_heaprel_empty(unsigned t) { (void)t; }   /* src/mem/dc_heaprel.c: no file loader here (heaprel_host tests it) */
