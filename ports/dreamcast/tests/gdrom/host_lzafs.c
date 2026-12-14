/* Host test: the ADXF reader (cri_adxf_dc.c + dc_lzs.c) over the synthetic LZ AFS of tests/gdrom/mk_lz_afs.py:
 * 'DCZ3', 'DCZ4' (inline, shared unit owned here / elsewhere, SKIP), raw. Whole reads, then partial reads at every
 * kind of offset (head, mid-segment, across segments, tail), each compared with ref_<id>.bin.
 * usage: host_lzafs DIR */
#include "cri_adxf_dc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint8_t *slurp(const char *p, long *n) {
    FILE *f = fopen(p, "rb"); uint8_t *b;
    if (!f) return 0;
    fseek(f, 0, SEEK_END); *n = ftell(f); fseek(f, 0, SEEK_SET);
    b = calloc(1, (size_t)*n + 4096);
    if (fread(b, 1, (size_t)*n, f) != (size_t)*n) { fclose(f); free(b); return 0; }
    fclose(f);
    return b;
}
int main(int argc, char **argv) {
    int n, i, fail = 0, parts = 0;
    unsigned seed = 12345;
    if (argc < 2) return 2;
    ADXF_DcSetRoot(argv[1]);
    if (ADXF_LoadPartitionNw(0, "ONEPS2.AFS", 0, 0) != 0) { puts("FAIL partition"); return 1; }
    n = ADXF_GetPtNumFiles(0);
    for (i = 0; i < n; i++) {
        char p[1024]; long len; uint8_t *ref, *buf;
        ADXF f;
        int ns, r, k;
        snprintf(p, sizeof p, "%s/ref_%d.bin", argv[1], i);
        if (!(ref = slurp(p, &len))) { printf("FAIL ref %d\n", i); return 1; }
        f = ADXF_OpenAfs(0, i);
        ns = f ? ADXF_GetFsizeSct(f) : -1;
        if (!f || ADXF_GetFsizeByte(f) != len || ns != (int)((len + 2047) / 2048)) { printf("FAIL open %d\n", i); return 1; }
        buf = malloc((size_t)ns * 2048 + 64);
        memset(buf, 0xA5, (size_t)ns * 2048 + 64);
        r = ADXF_ReadNw(f, ns, buf);
        if (r != ns || ADXF_GetStat(f) != ADXF_STAT_READEND || memcmp(buf, ref, (size_t)len)) { printf("FAIL whole read %d\n", i); fail++; }
        for (k = 0; k < 64; k++) if (buf[(size_t)ns * 2048 + k] != 0xA5) { printf("FAIL guard %d\n", i); fail++; break; }
        ADXF_Close(f);
        for (k = 0; k < 40; k++) {       /* partial reads on a fresh handle each (head path) and chained (cache paths) */
            int a, c, j;
            f = ADXF_OpenAfs(0, i);
            for (j = 0; j < 3; j++) {
                seed = seed * 1103515245u + 12345u; a = k < 4 && !j ? 0 : (int)((seed >> 8) % (unsigned)ns);
                seed = seed * 1103515245u + 12345u; c = 1 + (int)((seed >> 8) % (unsigned)(ns - a > 40 ? 40 : ns - a));
                memset(buf, 0x5A, (size_t)c * 2048 + 64);
                ADXF_Seek(f, a, ADXF_SEEK_SET);
                r = ADXF_ReadNw(f, c, buf);
                if (r != c || memcmp(buf, ref + (size_t)a * 2048, (size_t)c * 2048) || buf[(size_t)c * 2048] != 0x5A) {
                    printf("FAIL partial %d: sectors %d + %d (r %d)\n", i, a, c, r); fail++;
                }
                parts++;
            }
            ADXF_Close(f);
        }
        free(buf); free(ref);
    }
    printf("host_lzafs: %d entries, %d partial reads, %s\n", n, parts, fail ? "FAIL" : "ok");
    return fail != 0;
}
