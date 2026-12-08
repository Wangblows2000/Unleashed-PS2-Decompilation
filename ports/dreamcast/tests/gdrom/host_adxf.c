/* Host test: cri_adxf_dc.c over the Dreamcast ONEPS2.AFS (every entry 'DCZ1'): whole reads of all entries
 * vs zlib, partial reads (zcache path), Stop/ReadNw state rules. Writes "id crc32 bytes" lines to argv[2]
 * (reference for the DC test ELF). usage: host_adxf DISC_DIR OUT.txt */
#define ADXF_DC_ASYNC_API
#include "cri_adxf_dc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <zlib.h>

int main(int argc, char **argv) {
    int n, i, fail = 0;
    FILE *o;
    if (argc < 3) return 2;
    ADXF_DcSetRoot(argv[1]);
    if (ADXF_LoadPartitionNw(0, "ONEPS2.AFS", 0, 0) != 0) { puts("FAIL partition"); return 1; }
    n = ADXF_GetPtNumFiles(0);
    o = fopen(argv[2], "w");
    for (i = 0; i < n; i++) {
        ADXF f = ADXF_OpenAfs(0, i);
        int ns = ADXF_GetFsizeSct(f), nb = ADXF_GetFsizeByte(f), r;
        uint8_t *buf = malloc((size_t)ns * 2048 + 64);
        if (!f || ns < 0 || !buf) { printf("FAIL open %d\n", i); fail++; continue; }
        if (!ADXF_DcIsOpenDone(f)) { printf("FAIL open not done %d\n", i); fail++; }
        r = ADXF_ReadNw(f, ns, buf);
        if (r != ns || ADXF_GetStat(f) != ADXF_STAT_READEND || ADXF_GetNumReadSct(f) != ns || ADXF_Tell(f) != ns) {
            printf("FAIL read %d: r %d stat %d nread %d tell %d\n", i, r, (int)ADXF_GetStat(f), (int)ADXF_GetNumReadSct(f), (int)ADXF_Tell(f)); fail++;
        }
        if (ADXF_ReadNw(f, 1, buf + (size_t)ns * 2048 - 2048) != 0 || ADXF_GetStat(f) != ADXF_STAT_READEND) { printf("FAIL eof read %d\n", i); fail++; }
        fprintf(o, "%d %08lx %d\n", i, (unsigned long)crc32(0, buf, (uInt)nb), nb);
        if (i % 97 == 0 && ns > 3) {   /* partial read at sector 2 must equal the whole read's bytes */
            uint8_t s[2048 * 2];
            ADXF_Seek(f, 2, ADXF_SEEK_SET);
            if (ADXF_ReadNw(f, 2, s) != 2 || memcmp(s, buf + 4096, 4096) || ADXF_Tell(f) != 4) { printf("FAIL partial %d\n", i); fail++; }
            if (ADXF_Stop(f) != 4 || ADXF_GetStat(f) != ADXF_STAT_STOP) { printf("FAIL stop %d\n", i); fail++; }
        }
        ADXF_Close(f); free(buf);
    }
    fclose(o);
    printf("host_adxf: %d entries, %s\n", n, fail ? "FAIL" : "ok");
    return fail != 0;
}
