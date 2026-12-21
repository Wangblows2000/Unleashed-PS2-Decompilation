/* dc_hwwatch: hang reporter for real hardware (no serial cable needed). A low-priority thread watches dc_hw_beat
 * (bumped per flip in gs_pvr.c and per shown movie frame in dc_movie.c). Once the game has presented at least one
 * frame, 6 s without a beat (25 s if no frame was ever shown) paints the main thread's saved PC / PR / SP with the BIOS font into VRAM offset 0 and makes
 * it the displayed buffer (vid_set_start), and prints the same line on serial. Symbolize the PC with the release ELF.
 * Costs one thread waking once a second; a hang with IRQs masked cannot be reported. */
#include "platform/dc_crumb.h"
#include <kos.h>
#include <dc/biosfont.h>
#include <dc/video.h>
#include <stdio.h>
#include <stdint.h>

volatile uint32_t dc_hw_beat;
void dc_hw_report(const char *const *l, int n);
static kthread_t *main_thd;
static char rl[14][54];
static int rn;
static int thd_line(kthread_t *t, void *u) {
    (void)u;
    if (rn >= 14) return 0;
    snprintf(rl[rn++], sizeof rl[0], "%-7.7s p%-2d s%d %-12.12s %08lx %08lx", t->label, (int)t->prio, (int)t->state,
             t->wait_msg ? t->wait_msg : "-", (unsigned long)t->context.pc, (unsigned long)t->context.pr);
    return 0;
}
/* Every thread: label, priority, state, what it waits on, saved PC and PR (the reporter's own line shows its live state). */
static void thd_list_report(uint32_t beat) {
    rn = 0;
    snprintf(rl[rn++], sizeof rl[0], "HANG beat %lu main %08lx %08lx", (unsigned long)beat,
             (unsigned long)main_thd->context.pc, (unsigned long)main_thd->context.pr);
    thd_each(thd_line, NULL);
    const char *l[14];
    for (int i = 0; i < rn; i++) l[i] = rl[i];
    dc_hw_report(l, rn);
}

static void *watch(void *arg) {
    (void)arg;
    uint32_t last = 0;
    int still = 0;
    for (;;) {
        thd_sleep(1000);
        uint32_t b = dc_hw_beat;
        { static uint32_t tick; DC_CRUMB(CR_TICK, ++tick, b); }
        if (b != last) { last = b; still = 0; continue; }
        if (++still != (b ? 6 : 25)) continue;          /* no frame at all: report after 25 s */
        thd_list_report(b);
    }
    return NULL;
}
/* Paint up to 4 report lines (serial too); used by the hang thread and by pvr_ta.c on repeated PVR render timeouts. */
void dc_hw_report(const char *const *l, int n) {
    for (int i = 0; i < n; i++) printf("%s%s", l[i], i + 1 < n ? " | " : "\n");
    vid_set_start(0);
    int y0 = 476 - n * 26 - 4;
    for (int y = y0; y < 476; y++) for (int x = 0; x < 640; x++) vram_s[y * 640 + x] = 0;
    for (int i = 0; i < n; i++) bfont_draw_str(vram_s + (y0 + 2 + i * 26) * 640 + 4, 640, 1, l[i]);
}
void dc_hw_watch_start(void) {
    main_thd = thd_get_current();
    kthread_t *t = thd_create(1, watch, NULL);
    if (t) thd_set_prio(t, 1);                       /* above every port thread: a spinning thread cannot starve it */
}
