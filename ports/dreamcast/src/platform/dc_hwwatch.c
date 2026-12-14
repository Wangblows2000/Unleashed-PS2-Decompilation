/* dc_hwwatch: hang reporter for real hardware (no serial cable needed). A low-priority thread watches dc_hw_beat
 * (bumped per flip in gs_pvr.c and per shown movie frame in dc_movie.c). Once the game has presented at least one
 * frame, 6 s without a beat (25 s if no frame was ever shown) paints the main thread's saved PC / PR / SP with the BIOS font into VRAM offset 0 and makes
 * it the displayed buffer (vid_set_start), and prints the same line on serial. Symbolize the PC with the release ELF.
 * Costs one thread waking once a second; a hang with IRQs masked cannot be reported. */
#include <kos.h>
#include <dc/biosfont.h>
#include <dc/video.h>
#include <stdio.h>
#include <stdint.h>

volatile uint32_t dc_hw_beat;
static kthread_t *main_thd;

static void *watch(void *arg) {
    (void)arg;
    uint32_t last = 0;
    int still = 0;
    for (;;) {
        thd_sleep(1000);
        uint32_t b = dc_hw_beat;
        if (b != last) { last = b; still = 0; continue; }
        if (++still != (b ? 6 : 25)) continue;          /* no frame at all: report after 25 s */
        const irq_context_t *c = &main_thd->context;
        char l[3][48];
        snprintf(l[0], sizeof l[0], "HANG: no new frame (beat %lu)", (unsigned long)b);
        snprintf(l[1], sizeof l[1], "PC %08lx  PR %08lx", (unsigned long)c->pc, (unsigned long)c->pr);
        snprintf(l[2], sizeof l[2], "SP %08lx  SR %08lx", (unsigned long)c->r[15], (unsigned long)c->sr);
        printf("%s | %s | %s\n", l[0], l[1], l[2]);
        vid_set_start(0);
        for (int y = 380; y < 470; y++) for (int x = 0; x < 640; x++) vram_s[y * 640 + x] = 0;
        for (int i = 0; i < 3; i++) bfont_draw_str(vram_s + (384 + i * 28) * 640 + 24, 640, 1, l[i]);
    }
    return NULL;
}
/* Paint up to 4 report lines (serial too); used by the hang thread and by pvr_ta.c on repeated PVR render timeouts. */
void dc_hw_report(const char *const *l, int n) {
    for (int i = 0; i < n; i++) printf("%s%s", l[i], i + 1 < n ? " | " : "\n");
    vid_set_start(0);
    for (int y = 352; y < 476; y++) for (int x = 0; x < 640; x++) vram_s[y * 640 + x] = 0;
    for (int i = 0; i < n && i < 4; i++) bfont_draw_str(vram_s + (356 + i * 28) * 640 + 24, 640, 1, l[i]);
}
void dc_hw_watch_start(void) {
    main_thd = thd_get_current();
    kthread_t *t = thd_create(1, watch, NULL);
    if (t) thd_set_prio(t, PRIO_DEFAULT + 2);
}
