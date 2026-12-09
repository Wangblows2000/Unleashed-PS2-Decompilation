/* Host test: DCZ2 SKIP segments (src/platform/cri_adxf_dc.c) and the SE bank pack (src/aica/sebank.c).
 * Data: tests/aica/mk_sebank_test.py OUT ID... ; run: host_sebank OUT ID...
 * Per entry: whole-file read into a buffer pre-filled with 0xA5 -> every non-skip byte equals the logical entry and
 * every skip byte is still 0xA5 (never written); a partial read (seek) gives the logical bytes, zeros in skips. Per bank:
 * the stub after the IOP part resolves in SEBANK.BIN, and the pack bytes (read in 64 KiB pieces, as sndf.c does) equal
 * the converted SPU part the EE copy held before the split. */
#include "cri_adxf_dc.h"
#include "sebank.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned char *slurp(const char *p, long *n) {
    FILE *f = fopen(p, "rb"); unsigned char *b;
    if (!f) return NULL;
    fseek(f, 0, SEEK_END); *n = ftell(f); fseek(f, 0, SEEK_SET);
    b = malloc(*n + 1); if (fread(b, 1, *n, f) != (size_t)*n) { free(b); b = NULL; }
    fclose(f); return b;
}
static uint32_t rd32(const unsigned char *b) { return b[0] | b[1] << 8 | b[2] << 16 | (uint32_t)b[3] << 24; }

int main(int argc, char **argv) {
    char p[600];
    int fail = 0, banks = 0;
    long skipped = 0;
    if (argc < 3) return 2;
    ADXF_DcSetRoot(argv[1]);
    snprintf(p, sizeof p, "%s/SEBANK.BIN", argv[1]); sebank_set_path(p);
    if (ADXF_LoadPartitionNw(0, "ONEPS2.AFS", 0, 0) != 0 || ADXF_GetPtStat(0) != ADXF_STAT_READEND) { puts("FAIL partition"); return 1; }
    for (int a = 2; a < argc; a++) {
        int id = atoi(argv[a]);
        long len, sl = 0;
        snprintf(p, sizeof p, "%s/ref_%d.bin", argv[1], id);
        unsigned char *ref = slurp(p, &len), *buf, *map = calloc(len + 1, 1);
        unsigned o, l;
        snprintf(p, sizeof p, "%s/skips_%d.txt", argv[1], id);
        FILE *g = fopen(p, "r");
        while (g && fscanf(g, "%u %u", &o, &l) == 2) { memset(map + o, 1, l); sl += l; }
        if (g) fclose(g);
        ADXF f = ADXF_OpenAfs(0, id);
        int ns = ADXF_GetFsizeSct(f), r, bad = 0;
        buf = malloc((size_t)ns * ADXF_SCT_SIZE);
        memset(buf, 0xA5, (size_t)ns * ADXF_SCT_SIZE);
        r = ADXF_ReadNw(f, ns, buf);
        for (long i = 0; i < len; i++) bad += map[i] ? buf[i] != 0xA5 : buf[i] != ref[i];
        printf("%s id %d whole read: %ld bytes, %ld in skips untouched, %d mismatches\n",
               r == ns && !bad && ADXF_GetFsizeByte(f) == len ? "OK  " : "FAIL", id, len, sl, bad);
        fail += r != ns || bad || ADXF_GetFsizeByte(f) != len;
        skipped += sl;
        if (ns > 4) {   /* partial read: zcache path, skips read back as zeros (= ref) */
            ADXF_Seek(f, 2, ADXF_SEEK_SET);
            ADXF_ReadNw(f, ns - 2, buf);
            bad = memcmp(buf, ref + 2 * ADXF_SCT_SIZE, len - 2 * ADXF_SCT_SIZE) != 0;
            printf("%s id %d partial read from sector 2\n", bad ? "FAIL" : "OK  ", id);
            fail += bad;
        }
        ADXF_Close(f);
        snprintf(p, sizeof p, "%s/banks_%d.txt", argv[1], id);
        g = fopen(p, "r");
        unsigned leaf, so, sz;
        for (int k = 0; g && fscanf(g, "%u %u %u", &leaf, &so, &sz) == 3; k++) {
            const unsigned char *h = ref + leaf;
            sebank_stub_t st;
            uint32_t iop = rd32(h + 0x10), pk;
            long el;
            memcpy(&st, h + iop, sizeof st);
            snprintf(p, sizeof p, "%s/bank_%d_%d.spu", argv[1], id, k);
            unsigned char *exp = slurp(p, &el), *got = malloc(sz + 1), *piece = malloc(64 << 10);
            int ok = exp && el == (long)sz && !memcmp(st.magic, "DCSB", 4) && st.spu_off == rd32(h + 0x1C) &&
                     st.spu_len == rd32(h + 0x18) && sz == st.spu_len && !sebank_find(st.key, sz, &pk);
            for (uint32_t q = 0, n; ok && q < sz; q += n) {
                n = sz - q < (64u << 10) ? sz - q : (64u << 10);
                ok = !sebank_read(pk + q, n, piece);
                memcpy(got + q, piece, n);
            }
            ok = ok && !memcmp(got, exp, sz);
            unsigned char wrong[16]; memcpy(wrong, st.key, 16); wrong[15] ^= 1;
            ok = ok && sebank_find(wrong, sz, &pk) != 0 && sebank_find(st.key, sz + 16, &pk) != 0;
            printf("%s id %d bank %d at +%#x: wave %u B from the pack == converted SPU part\n", ok ? "OK  " : "FAIL", id, k, leaf, sz);
            fail += !ok; banks++;
            free(exp); free(got); free(piece);
        }
        if (g) fclose(g);
        free(ref); free(buf); free(map);
    }
    printf("host_sebank: %s, %d banks, %ld skip bytes never written\n", fail ? "FAIL" : "OK", banks, skipped);
    return fail != 0;
}
