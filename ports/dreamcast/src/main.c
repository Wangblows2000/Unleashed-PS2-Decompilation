/* Dreamcast port entry point.
 * Platform bring-up shell: initialises KOS, PVR, Maple and the CD
 * filesystem, then hands control to the retained game code once the
 * game-facing interfaces (platform/) are implemented. */
#include <kos.h>
#include <stdio.h>
#include "platform/dc_platform.h"
#include "platform/dc_disc.h"
#include "platform/cri_adxf_dc.h"
#include <string.h>

KOS_INIT_FLAGS(INIT_DEFAULT);

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    dc_platform_init();
    printf("UNLEASHED-DC: platform init ok\n");
    dc_platform_selftest();
    printf("UNLEASHED-DC: selftest done\n");
    {   /* GD-ROM + ADXF check: AFS partition, file ids 0 and 1842 must start with "one." */
        static unsigned char buf[2048 * 200] __attribute__((aligned(32)));
        int ok = dc_disc_init() == 0;
        ok = ok && ADXF_LoadPartitionNw(0, "ONEPS2.AFS", 0, 0) == 0 && ADXF_GetPtStat(0) == ADXF_STAT_READEND;
        printf("UNLEASHED-DC: disc %s, AFS files %d\n", ok ? "ok" : "FAIL", ok ? (int)ADXF_GetPtNumFiles(0) : -1);
        if (ok) {
            int ids[2] = {0, 1842}, i;
            for (i = 0; i < 2; i++) {
                ADXF f = ADXF_OpenAfs(0, ids[i]);
                int n = f ? ADXF_GetFsizeSct(f) : -1;
                int r = (n > 0 && n <= 200) ? ADXF_ReadNw(f, n, buf) : -1;
                printf("UNLEASHED-DC: id %d sct %d read %d magic %s\n", ids[i], n, r,
                       (r == n && !memcmp(buf, "one.", 4)) ? "one." : "BAD");
                ADXF_Close(f);
            }
        }
    }
    {
        extern int showcase_run(int afs_id, const char *music, int frames);
        showcase_run(3479, "ADX\\SYS\\MENU.ADX", 600);
    }
    /* Frame loop: clear screen, poll input, exit on START+A. */
    for (int frame = 0; frame < 600; frame++) {
        dc_platform_begin_frame();
        dc_platform_end_frame();
        if (dc_platform_exit_requested()) break;
    }
    printf("UNLEASHED-DC: exit\n");
    return 0;
}
