/* The bench disc's check of scenes with several passes (src/pvr/ta_passtest.h), run by itself: what it must say when all is right.
 * -DBREAK=1: the last pass is left out of the tile matrix; it must say so (Flycast ignores the depth bits, so those cannot be broken here).
 * XOPT: the emulator keeps render targets out of VRAM otherwise, and all tiles are wrong.
 *   XOPT='--opt reicast_enable_rttb=enabled' OUT=build-pvr/run_pass WALL=200 TMO=300 tools/run_flycast.sh build-pvr/pvrtest_pass.elf 600 'PASSTEST: done' */
#include <kos.h>
#include "../../src/platform/dc_gs_pvr.h"
#include "pvr_ta.h"
#ifdef BREAK
#define ta_strm_last() do { ta_pass--; ta_strm_last(); ta_pass++; } while (0)
#endif
#include "ta_passtest.h"
int main(void) {
    char s[56];
    dc_gs_pvr_init();
    for (int i = 0; i < 3; i++) { s[0] = 0; const int r = ta_passtest(s, sizeof s); printf("PASSTEST: %d %s\n", r, s);
        for (uint32_t n = 1; n < 3; n++) { pvr_ptr_t t = pvr_mem_malloc(PT_W * PT_H * 2); const unsigned b = (unsigned)pt_scene(t, n); printf("PASSTEST: target %08x bad %x:", (unsigned)(uintptr_t)t, b); for (int k = 0; k < 8; k++) printf(" %04x", pt_got[k]); printf("\n"); pvr_mem_free(t); } }
    printf("PASSTEST: guard %u passes\nPASSTEST: done\n", (unsigned)ta_guard_n);
    for (;;) thd_sleep(100);
}
