/* Host program: writes the test's GS IMAGE transfers (tests/pvr/testtex.h; 'adc': pvrtest_adc.c's) as a transfer list for
 * assets/tools/pvrtex/pvrtex.py (format: see cmd_xfers there), so the test ELF gets a build-time texture pack. */
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#ifdef HAVE_SVR
#include "svr_data.h"
#endif
static FILE *F;
static int n;
static void up(uint32_t dbp, uint32_t dbw, uint32_t dpsm, uint32_t w, uint32_t h, const void *data, uint32_t bytes,
               int is_clut, int vpsm, int vtw, int vth, int crel) {
    (void)dbp; (void)dbw;
    uint32_t hdr[6] = { 0x52454658u, dpsm, w, h, bytes, is_clut ? 0u : 1u }, c = (uint32_t)is_clut, z = 0;
    fwrite(hdr, 4, 6, F);
    if (!is_clut) { int32_t v[4] = { vpsm, vtw, vth, crel >= 0 ? n + crel : -1 }; fwrite(v, 4, 4, F); }
    fwrite(&c, 4, 1, F);
    fwrite(data, 1, bytes, F); fwrite(&z, 1, (4 - (bytes & 3)) & 3, F);
    n++;
}
#define TT_UP(dbp, dbw, dpsm, w, h, data, bytes, is_clut, vpsm, vtw, vth, crel) \
    up(dbp, dbw, dpsm, w, h, data, bytes, is_clut, vpsm, vtw, vth, crel)
#define PVRTEST_PRESSURE 1   /* include every transfer of every test variant */
#define PVRTEST_PALS 1
#include "testtex.h"
int main(int argc, char **argv) {
    if (argc < 2 || argc > 3 || !(F = fopen(argv[1], "wb"))) { fprintf(stderr, "usage: dump_xfers OUT.bin [adc]\n"); return 1; }
    if (argc == 3 && !strcmp(argv[2], "adc")) {   /* pvrtest_adc.c upload_tex: one 16x16 CT32 texture */
        static uint32_t tex[16 * 16];
        for (int i = 0; i < 256; i++) tex[i] = 0x80000000u | (i * 0x010203u);
        up(14336, 1, 0, 16, 16, tex, sizeof tex, 0, 0, 4, 4, -1);
    } else gen_textures();
    fclose(F);
    printf("dump_xfers: %d transfers -> %s\n", n, argv[1]);
    return 0;
}
