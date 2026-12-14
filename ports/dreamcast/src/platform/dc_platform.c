#include "../pvr/pvr_ta.h"
#include <kos.h>
#include <stdio.h>
#include "dc_platform.h"
#include "dc_gs_pvr.h"

static int g_exit;

void dc_platform_init(void) {
    dc_gs_pvr_init();   /* GS->PVR backend list config (dc_gs_pvr.c) */
    pvr_set_bg_color(0.0f, 0.1f, 0.4f);
}

/* Basic hardware sanity checks reported on serial/stdout. */
void dc_platform_selftest(void) {
    printf("UNLEASHED-DC: RAM top %p, PVR VRAM free %lu\n",
           (void *)_arch_mem_top, (unsigned long)pvr_mem_available());
    printf("UNLEASHED-DC: maple controllers %d\n", maple_enum_count());
    printf("UNLEASHED-DC: sizeof int=%d long=%d ptr=%d float=%d double=%d\n",
           (int)sizeof(int), (int)sizeof(long), (int)sizeof(void *),
           (int)sizeof(float), (int)sizeof(double));
}

void dc_platform_begin_frame(void) {
    ta_open(NULL, 0, 0, 0);   /* empty scene: ta_close sends every list's blank header + end-of-list by PVR DMA */
}

void dc_platform_end_frame(void) {
    ta_close();
    maple_device_t *cont = maple_enum_type(0, MAPLE_FUNC_CONTROLLER);
    if (cont) {
        cont_state_t *st = (cont_state_t *)maple_dev_status(cont);
        if (st && (st->buttons & CONT_START) && (st->buttons & CONT_A))
            g_exit = 1;
    }
}

int dc_platform_exit_requested(void) { return g_exit; }
