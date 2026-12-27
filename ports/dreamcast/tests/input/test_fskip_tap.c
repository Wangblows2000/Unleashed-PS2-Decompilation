/* Host test: the options 'Frame Skip' row (src/platform/dc_fskip_menu.c) steps once per Left / Right tap of one vblank, at any
 * place between two game updates. The pad goes through the real latch (dc_padlatch.h); the menu runs after the game's read. */
#define _GNU_SOURCE
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include "dc_padlatch.h"
static dc_padlatch_t latch;
static uint16_t pad_now;                        /* what Maple holds at the moment (control: the menu reads this) */
uint16_t dc_rpc_pad_told(void) { return latch.told; }
uint16_t pad_direct(void) { return pad_now; }
static uint32_t settings;                       /* the settings object, in low memory */
#define FS_SETTINGS settings
#include FSKIP_SRC
int dc_fskip_mode;
#define setting (*(int8_t *)(uintptr_t)(settings + 3))
int dc_csdarena_on(void) { return 0; }
uint32_t __real_func_0047DB50(FS_ARGS) { *(int8_t *)(uintptr_t)(a0 + 3) = (int8_t)a1; return 0; }
uint32_t __real_func_00453DA0(FS_ARGS) { return 0; }
static int at(int v) { for (int i = 0; i < 10; i++) if (fs_cycle[i] == v) return i; return -1; }
int main(void) {
    uint8_t *m = mmap(0, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0);
    if (m == MAP_FAILED) { printf("test_fskip_tap: FAIL no low mapping\n"); return 1; }
    const uint32_t menu = (uint32_t)(uintptr_t)m;
    *(int32_t *)(m + 0x174) = 3; *(int32_t *)(m + 0x17C) = 0;          /* cursor on the row, item 1 */
    settings = menu + 0x800;
    const uint32_t record = menu + 0x900;                              /* a save record, as func_0034DCD0 makes it */
    __wrap_func_0047DB50(settings, 1, 0, 0, 0, 0, 0, 0, FS_F8); dc_fskip_sync();
    if (dc_fskip_mode != -1) { printf("test_fskip_tap: FAIL default %d, not Auto\n", dc_fskip_mode); return 1; }
    for (int i = 0; i < 10; i++) {                                     /* a loaded save: copied over the settings, no call */
        const int v = fs_cycle[i], want = v == 1 ? -1 : v;
        __wrap_func_0047DB50(record, 1, 0, 0, 0, 0, 0, 0, FS_F8);
        *(int8_t *)(uintptr_t)(record + 3) = (int8_t)v; memcpy((void *)(uintptr_t)settings, (void *)(uintptr_t)record, 7);
        dc_fskip_sync();
        if (dc_fskip_mode != want) { printf("test_fskip_tap: FAIL load: setting %d, mode %d\n", v, dc_fskip_mode); return 1; }
        __wrap_func_0047DB50(record, 1, 0, 0, 0, 0, 0, 0, FS_F8);      /* a new record's defaults are not the settings */
        dc_fskip_sync();
        if (dc_fskip_mode != want || *(int8_t *)(uintptr_t)(record + 3) != 1) { printf("test_fskip_tap: FAIL new record: setting %d, mode %d\n", v, dc_fskip_mode); return 1; }
        dc_fskip_mode = 5; dc_fskip_sync();                            /* a test's poke stays */
        if (dc_fskip_mode != 5) { printf("test_fskip_tap: FAIL poke undone\n"); return 1; }
    }
    __wrap_func_0047DB50(settings, 0, 0, 0, 0, 0, 0, 0, FS_F8); dc_fskip_sync();
    if (setting || dc_fskip_mode) { printf("test_fskip_tap: FAIL Off picked: setting %d, mode %d\n", setting, dc_fskip_mode); return 1; }
    srand(3);
    int want = at(setting);
    for (int t = 0; t < 5000; t++) {
        const int gap = 1 + t % 9, when = rand() % gap;
        const uint16_t btn = rand() & 1 ? FS_LEFT : FS_RIGHT;
        want = (want + (btn == FS_RIGHT ? 1 : 9)) % 10;
        for (int u = 0; u < 4; u++) {                                  /* the tap in the first update, then three without */
            for (int v = 0; v < gap; v++) { pad_now = !u && v == when ? btn : 0; dc_padlatch_tick(&latch, pad_now); }
            dc_padlatch_read(&latch, dc_padlatch_out(&latch));
            __wrap_func_00453DA0(menu, 0, 0, 0, 0, 0, 0, 0, FS_F8);
        }
        if (at(setting) != want) { printf("test_fskip_tap: FAIL tap %d (update of %d vblanks): value %d, expected %d\n", t, gap, setting, fs_cycle[want]); return 1; }
    }
    for (int u = 0; u < 50; u++) {                                     /* held: one step */
        dc_padlatch_tick(&latch, FS_RIGHT); dc_padlatch_read(&latch, dc_padlatch_out(&latch));
        __wrap_func_00453DA0(menu, 0, 0, 0, 0, 0, 0, 0, FS_F8);
    }
    if (at(setting) != (want + 1) % 10) { printf("test_fskip_tap: FAIL a held button repeats\n"); return 1; }
    printf("test_fskip_tap: PASS\n");
    return 0;
}
