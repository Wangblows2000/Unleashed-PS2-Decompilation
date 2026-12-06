/* Dreamcast port entry point.
 * Platform bring-up shell: initialises KOS, PVR, Maple and the CD
 * filesystem, then hands control to the retained game code once the
 * game-facing interfaces (platform/) are implemented. */
#include <kos.h>
#include <stdio.h>
#include "platform/dc_platform.h"

KOS_INIT_FLAGS(INIT_DEFAULT);

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    dc_platform_init();
    printf("UNLEASHED-DC: platform init ok\n");
    dc_platform_selftest();
    printf("UNLEASHED-DC: selftest done\n");
    /* Frame loop: clear screen, poll input, exit on START+A. */
    for (int frame = 0; frame < 600; frame++) {
        dc_platform_begin_frame();
        dc_platform_end_frame();
        if (dc_platform_exit_requested()) break;
    }
    printf("UNLEASHED-DC: exit\n");
    return 0;
}
