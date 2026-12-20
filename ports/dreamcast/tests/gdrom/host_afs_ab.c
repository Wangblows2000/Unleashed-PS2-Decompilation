/* Host test: the ADXF reader (cri_adxf_dc.c) over two builds of the same ONEPS2.AFS, REF (any codec) and NEW (any
 * codec, e.g. a transcoded LZ copy): every id is read whole from both and compared (bytes and the zero tail of the
 * last sector), then from NEW only: a head read from offset 0 (DCZ1/DCZ3 head path), and chained partial reads at
 * random offsets on one handle (zcache / DCZ2 segment-cache paths), each compared with the REF whole read.
 * Prints the host time spent reading each AFS (decode + file I/O; host CPU, not SH-4).
 * usage: host_afs_ab REF.AFS NEW.AFS [partials per id (default 6)] */
#define ADXF_DC_ASYNC_API
#include "cri_adxf_dc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec + t.tv_nsec * 1e-9; }
static int whole(int pt, int id, uint8_t **out, int *nb, int *ns, double *t) {
    ADXF f = ADXF_OpenAfs(pt, id);
    double t0 = now();
    int r;
    if (!f) return -1;
    *ns = ADXF_GetFsizeSct(f); *nb = ADXF_GetFsizeByte(f);
    *out = malloc((size_t)*ns * 2048 + 64);
    memset(*out, 0xA5, (size_t)*ns * 2048 + 64);
    r = ADXF_ReadNw(f, *ns, *out);
    *t += now() - t0;
    if (r != *ns || ADXF_GetStat(f) != ADXF_STAT_READEND || ADXF_GetNumReadSct(f) != *ns || ADXF_Tell(f) != *ns) r = -1; else r = 0;
    for (int k = 0; k < 64; k++) if ((*out)[(size_t)*ns * 2048 + k] != 0xA5) r = -1;   /* guard */
    ADXF_Close(f);
    return r;
}
int main(int argc, char **argv) {
    int n, i, fail = 0, heads = 0, parts = 0, per = argc > 3 ? atoi(argv[3]) : 6;
    unsigned seed = 4242;
    double tr = 0, tn = 0;
    unsigned long long bytes = 0;
    if (argc < 3) return 2;
    ADXF_DcSetRoot("");
    if (ADXF_LoadPartitionNw(0, argv[1], 0, 0) != 0 || ADXF_LoadPartitionNw(1, argv[2], 0, 0) != 0) { puts("FAIL partition"); return 1; }
    n = ADXF_GetPtNumFiles(0);
    if (n != ADXF_GetPtNumFiles(1)) { puts("FAIL id count"); return 1; }
    for (i = 0; i < n; i++) {
        uint8_t *a = 0, *b = 0, *buf;
        int na, nb, sa, sb, k, j;
        ADXF f;
        if (whole(0, i, &a, &na, &sa, &tr) | whole(1, i, &b, &nb, &sb, &tn) || na != nb || sa != sb ||
            memcmp(a, b, (size_t)sa * 2048)) {
            if (fail++ < 10) printf("FAIL whole %d (%d vs %d bytes)\n", i, na, nb);
            free(a); free(b); continue;
        }
        bytes += (unsigned)na;
        buf = malloc((size_t)sa * 2048 + 64);
        if (sa > 1) {                                    /* head: sectors [0, c), c < whole, fresh handle */
            int c = 1 + (int)((seed = seed * 1103515245u + 12345u) >> 8) % (sa - 1);
            f = ADXF_OpenAfs(1, i);
            memset(buf, 0x5A, (size_t)c * 2048 + 64);
            if (ADXF_ReadNw(f, c, buf) != c || ADXF_GetStat(f) != ADXF_STAT_READEND || memcmp(buf, a, (size_t)c * 2048) || buf[(size_t)c * 2048] != 0x5A) {
                if (fail++ < 10) printf("FAIL head %d: %d of %d sectors\n", i, c, sa);
            }
            heads++;
            ADXF_Close(f);
        }
        f = ADXF_OpenAfs(1, i);                          /* chained partial reads on one handle */
        for (k = 0; k < per; k++) {
            int s, c;
            seed = seed * 1103515245u + 12345u; s = (int)((seed >> 8) % (unsigned)sa);
            if (k & 1) s = ADXF_Tell(f) < sa ? ADXF_Tell(f) : s;   /* every other read continues the last one */
            seed = seed * 1103515245u + 12345u; c = 1 + (int)((seed >> 8) % (unsigned)(sa - s > 48 ? 48 : sa - s));
            ADXF_Seek(f, s, ADXF_SEEK_SET);
            memset(buf, 0x5A, (size_t)c * 2048 + 64);
            j = ADXF_ReadNw(f, c, buf);
            if (j != c || ADXF_GetStat(f) != ADXF_STAT_READEND || memcmp(buf, a + (size_t)s * 2048, (size_t)c * 2048) || buf[(size_t)c * 2048] != 0x5A) {
                if (fail++ < 10) printf("FAIL partial %d: sectors %d + %d (r %d)\n", i, s, c, j);
            }
            parts++;
        }
        ADXF_Close(f);
        free(buf); free(a); free(b);
    }
    printf("host_afs_ab: %d ids, %.1f MB compared, %d head + %d partial reads, %d failures; whole-read host time REF %.2f s, NEW %.2f s\n",
           n, bytes / 1e6, heads, parts, fail, tr, tn);
    return fail != 0;
}
