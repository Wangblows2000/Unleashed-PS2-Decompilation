/* Host test: cri_adxf_dc against the real ONEPS2.AFS and the extracted raw entries.
 * Build/run: cc -O2 -Isrc/platform tests/test_adxf.c src/platform/cri_adxf_dc.c -o build/test_adxf
 *            build/test_adxf ~/Desktop/game/PS2ROOT assets/extracted/oneps2/raw */
#include "cri_adxf_dc.h"
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned char *slurp(const char *dir, int idx, long *len) {
    char pre[16], path[512];
    DIR *d = opendir(dir);
    struct dirent *e;
    unsigned char *b = 0;
    snprintf(pre, sizeof pre, "%04d_", idx);
    while (d && (e = readdir(d)))
        if (!strncmp(e->d_name, pre, 5)) {
            FILE *f;
            snprintf(path, sizeof path, "%s/%s", dir, e->d_name);
            f = fopen(path, "rb"); fseek(f, 0, SEEK_END); *len = ftell(f); fseek(f, 0, SEEK_SET);
            b = malloc(*len + 1); if (fread(b, 1, *len, f) != (size_t)*len) { free(b); b = 0; }
            fclose(f); break;
        }
    if (d) closedir(d);
    return b;
}

int main(int argc, char **argv) {
    static const int ids[] = {0, 1, 735, 1254, 1773, 1842, 2054, 2862, 4198, 4782};
    int fail = 0, i, n;
    if (argc < 3) return 2;
    ADXF_DcSetRoot(argv[1]);
    if (ADXF_LoadPartitionNw(0, "ONEPS2.AFS", 0, 0) != 0 || ADXF_GetPtStat(0) != ADXF_STAT_READEND) { puts("FAIL partition"); return 1; }
    n = ADXF_GetPtNumFiles(0);
    printf("partition files %d\n", n);
    if (n != 4783) fail++;
    for (i = 0; i < (int)(sizeof ids / sizeof ids[0]); i++) {
        long len = 0;
        unsigned char *ref = slurp(argv[2], ids[i], &len), *buf;
        ADXF f = ADXF_OpenAfs(0, ids[i]);
        int ns = ADXF_GetFsizeSct(f), r;
        buf = malloc((size_t)ns * ADXF_SCT_SIZE);
        r = ADXF_ReadNw(f, ns, buf);
        int ok = ref && r == ns && ADXF_GetStat(f) == ADXF_STAT_READEND && ADXF_GetFsizeByte(f) == len && !memcmp(buf, ref, len);
        /* chunked + seek read of the second sector must match too */
        if (ok && ns > 2) {
            ADXF_Seek(f, 1, ADXF_SEEK_SET);
            ADXF_ReadNw(f, 1, buf);
            ok = !memcmp(buf, ref + ADXF_SCT_SIZE, ADXF_SCT_SIZE) && ADXF_Tell(f) == 2;
        }
        printf("%s id %d bytes %ld sct %d\n", ok ? "OK  " : "FAIL", ids[i], len, ns);
        fail += !ok;
        ADXF_Close(f); free(buf); free(ref);
    }
    if (ADXF_OpenAfs(0, 4783) != 0) { puts("FAIL out-of-range id accepted"); fail++; }
    {   /* name open of a disc file */
        ADXF f = ADXF_Open("ADX\\SYS\\MENU.ADX", 0);
        unsigned char b[2048];
        int ok = f && ADXF_ReadNw(f, 1, b) == 1 && b[0] == 0x80 && b[1] == 0;
        printf("%s name open ADX\\SYS\\MENU.ADX\n", ok ? "OK  " : "FAIL"); fail += !ok; ADXF_Close(f);
    }
    printf(fail ? "ADXF TEST: FAILED (%d)\n" : "ADXF TEST: ALL OK\n", fail);
    return fail != 0;
}
