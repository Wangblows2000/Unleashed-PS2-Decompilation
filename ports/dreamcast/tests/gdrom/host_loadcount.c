/* Host count of the ADXF load path (src/platform/cri_adxf_dc.c built with tests/gdrom/count_shim.h): the game's
 * pattern (OpenAfs, size query, one whole-entry ReadNw, Close) over every stored entry of an ONEPS2.AFS, once each.
 * Prints per read: drive commands (header + ring reads; on the DC each is one dc_disc request = one gdrom thread
 * hand-off), sectors read vs the entry's stored sectors, and the reader's own memcpy / memset / memmove bytes
 * (decoder copies inside dc_lzs / dc_inflate are decoding, not counted). Host only: no boot read-ahead.
 * usage: host_loadcount AFS */
#define ADXF_DC_ASYNC_API
#include "cri_adxf_dc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
unsigned long long cs_cpy_n, cs_cpy_b, cs_set_n, cs_set_b, cs_mov_b, cs_rd_n, cs_rd_b, cs_seeks, cs_proj_us;
long cs_next = -1;
static uint32_t rd32(const uint8_t *b) { return b[0] | (b[1] << 8) | (b[2] << 16) | ((uint32_t)b[3] << 24); }
int main(int argc, char **argv) {
    FILE *f;
    uint8_t tab[8];
    uint32_t n, i, j, *offs, reads = 0, kinds[3] = { 0, 0, 0 };
    unsigned long long stored = 0, out = 0, c0[7], cmd[3] = { 0 }, sct[3] = { 0 }, st[3] = { 0 }, pj[3] = { 0 }, ins[3] = { 0 };
    if (argc < 2 || !(f = fopen(argv[1], "rb"))) return 2;
    if (fread(tab, 1, 8, f) != 8) return 2;
    n = rd32(tab + 4); offs = calloc(n, 4);
    for (i = 0; i < n; i++) { if (fread(tab, 1, 8, f) != 8) return 2; offs[i] = rd32(tab) ? rd32(tab) : 0xFFFFFFFFu; }
    ADXF_DcSetRoot("");
    if (ADXF_LoadPartitionNw(0, argv[1], 0, 0) != 0) return 1;
    c0[0] = cs_cpy_b; c0[1] = cs_set_b; c0[2] = cs_mov_b; c0[3] = cs_rd_n; c0[4] = cs_rd_b; c0[5] = cs_cpy_n; c0[6] = cs_set_n;
    for (i = 0; i < n; i++) {
        uint8_t h[4], *buf;
        ADXF a;
        int ns, k;
        unsigned long long r0 = cs_rd_n, b0 = cs_rd_b, s0 = cs_seeks, p0 = cs_proj_us;
        if (offs[i] == 0xFFFFFFFFu) continue;
        for (j = 0; j < i && offs[j] != offs[i]; j++) ;
        if (j < i) continue;                               /* aliases: the same extent */
        fseek(f, offs[i], SEEK_SET); if (fread(h, 1, 4, f) != 4) return 2;
        k = !memcmp(h, "DCZ3", 4) || !memcmp(h, "DCZ1", 4) ? 1 : !memcmp(h, "DCZ4", 4) || !memcmp(h, "DCZ2", 4) ? 2 : 0;
        a = ADXF_OpenAfs(0, (int32_t)i);
        if (cs_seeks > s0) ins[k] += cs_seeks - s0 - 1;     /* the open's seek to the entry is not inside the read */
        s0 = cs_seeks;
        ns = ADXF_GetFsizeSct(a);
        buf = malloc((size_t)ns * 2048);
        if (ADXF_ReadNw(a, ns, buf) != ns || ADXF_GetStat(a) != ADXF_STAT_READEND) { printf("FAIL read %u\n", (unsigned)i); return 1; }
        ADXF_Close(a); free(buf);
        reads++; kinds[k]++; out += (unsigned)ns * 2048u;
        cmd[k] += cs_rd_n - r0; sct[k] += (cs_rd_b - b0) / 2048; ins[k] += cs_seeks - s0; pj[k] += cs_proj_us - p0;
        fseek(f, 12 + 8 * i, SEEK_SET); if (fread(tab, 1, 4, f) != 4) return 2;
        st[k] += (rd32(tab) + 2047) / 2048; stored += rd32(tab);
    }
    printf("host_loadcount: %u whole reads (raw %u, DCZ1/3 %u, DCZ2/4 %u), %.1f MB out, %.1f MB stored\n", (unsigned)reads,
           (unsigned)kinds[0], (unsigned)kinds[1], (unsigned)kinds[2], out / 1e6, stored / 1e6);
    for (int k = 0; k < 3; k++) if (kinds[k])
        printf("  %-8s drive commands %.2f per read (%llu), sectors read %llu for %llu stored; seeks inside reads %llu, "
               "projected HW %.1f s (dc_disc drive model, reads in id order)\n", k == 0 ? "raw" : k == 1 ? "DCZ1/3" : "DCZ2/4",
               (double)cmd[k] / kinds[k], cmd[k], sct[k], st[k], ins[k], pj[k] / 1e6);
    printf("  reader copies: memcpy %llu calls %.1f KB, memset %llu calls %.1f KB, memmove %.1f KB (per read: %.0f B copied)\n",
           cs_cpy_n - c0[5], (cs_cpy_b - c0[0]) / 1e3, cs_set_n - c0[6], (cs_set_b - c0[1]) / 1e3, (cs_mov_b - c0[2]) / 1e3,
           (double)(cs_cpy_b - c0[0] + cs_mov_b - c0[2]) / reads);
    return 0;
}
