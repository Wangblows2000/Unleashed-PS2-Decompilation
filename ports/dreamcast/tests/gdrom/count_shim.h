/* Forced include (-include) for host builds of src/platform/cri_adxf_dc.c in tests/gdrom/host_loadcount.c: counts
 * the reader's own copies / fills and its file reads (each io_read_sct = one fread = one drive command on the DC). */
#include <string.h>
#include <stdio.h>
extern unsigned long long cs_cpy_n, cs_cpy_b, cs_set_n, cs_set_b, cs_mov_b, cs_rd_n, cs_rd_b;
static inline void *cs_memcpy(void *d, const void *s, size_t n) { cs_cpy_n++; cs_cpy_b += n; return (memcpy)(d, s, n); }
static inline void *cs_memset(void *d, int c, size_t n) { cs_set_n++; cs_set_b += n; return (memset)(d, c, n); }
static inline void *cs_memmove(void *d, const void *s, size_t n) { cs_mov_b += n; return (memmove)(d, s, n); }
/* drive model of src/platform/dc_disc.c io_account: 2 ms per command + 2048 B / 1.8 MB/s per sector, and a seek
 * (70 ms + 130 ms x sqrt(distance / 360,000 sectors)) when a command does not continue the previous one */
extern unsigned long long cs_seeks, cs_proj_us; extern long cs_next;
static inline size_t cs_fread(void *p, size_t a, size_t b, FILE *f) {
    long at = ftell(f) / 2048;
    unsigned long long d = (unsigned long long)(at > cs_next ? at - cs_next : cs_next - at), r = 0, bit = 1ull << 40;
    if (at != cs_next) {
        while (bit > d) bit >>= 2;
        while (bit) { if (d >= r + bit) { d -= r + bit; r = (r >> 1) + bit; } else r >>= 1; bit >>= 2; }
        cs_seeks++; cs_proj_us += 70000u + 130000ull * r / 600u;
    }
    cs_proj_us += 2000u + (unsigned long long)(a * b) * 1000000u / 1800000u;
    cs_next = at + (long)((a * b) / 2048);
    cs_rd_n++; cs_rd_b += a * b; return (fread)(p, a, b, f);
}
#define memcpy(d, s, n) cs_memcpy(d, s, n)
#define memset(d, c, n) cs_memset(d, c, n)
#define memmove(d, s, n) cs_memmove(d, s, n)
#define fread(p, a, b, f) cs_fread(p, a, b, f)
