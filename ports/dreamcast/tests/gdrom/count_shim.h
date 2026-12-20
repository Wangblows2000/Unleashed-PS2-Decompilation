/* Forced include (-include) for host builds of src/platform/cri_adxf_dc.c in tests/gdrom/host_loadcount.c: counts
 * the reader's own copies / fills and its file reads (each io_read_sct = one fread = one drive command on the DC). */
#include <string.h>
#include <stdio.h>
extern unsigned long long cs_cpy_n, cs_cpy_b, cs_set_n, cs_set_b, cs_mov_b, cs_rd_n, cs_rd_b;
static inline void *cs_memcpy(void *d, const void *s, size_t n) { cs_cpy_n++; cs_cpy_b += n; return (memcpy)(d, s, n); }
static inline void *cs_memset(void *d, int c, size_t n) { cs_set_n++; cs_set_b += n; return (memset)(d, c, n); }
static inline void *cs_memmove(void *d, const void *s, size_t n) { cs_mov_b += n; return (memmove)(d, s, n); }
static inline size_t cs_fread(void *p, size_t a, size_t b, FILE *f) { cs_rd_n++; cs_rd_b += a * b; return (fread)(p, a, b, f); }
#define memcpy(d, s, n) cs_memcpy(d, s, n)
#define memset(d, c, n) cs_memset(d, c, n)
#define memmove(d, s, n) cs_memmove(d, s, n)
#define fread(p, a, b, f) cs_fread(p, a, b, f)
