/* src/mem/dc_fileorder.h */
#include "dc_fileorder.h"
#ifndef FO_TABLE                                         /* the host test brings its own */
#define FO_TABLE "../../build/file_order.inc"
#endif
#include FO_TABLE                                        /* tools/file_order.py: fo_first[][2] = { stage, first page }, fo_page[] = partition:3 index:13 offset/64:16 */
#define NST (sizeof fo_first / sizeof fo_first[0] - 1)   /* the last row ends the list of the one before */
extern uint32_t dc_adxf_entry_lba(uint32_t part, uint32_t idx) __attribute__((weak));   /* src/platform/cri_adxf_dc.c */
static struct { uint32_t sa, off; } fo[FO_MAX];
static uint8_t fo_done[FO_MAX];                          /* 0x80 asked for, else reads: 1 given up, 2 filed; none from FO_TRY on */
#define FO_TRY 4u
static volatile uint32_t fo_n;
static uint32_t fo_at;                                   /* the place after the page asked for last */
void dc_fo_stage(uint32_t id) {
    uint32_t n = 0;
    fo_n = 0; fo_at = 0;                                 /* a reader in an interrupt sees no list while it changes */
    __asm__ volatile("" : : : "memory");
    for (uint32_t s = 0; s < NST; s++) {
        if (fo_first[s][0] != id) continue;
        for (uint32_t i = fo_first[s][1]; i < fo_first[s + 1][1] && n < FO_MAX; i++) {
            const uint32_t w = fo_page[i], sa = dc_adxf_entry_lba ? dc_adxf_entry_lba(w >> 29, w >> 16 & 0x1FFFu) : 0;
            if (!sa) continue;
            fo[n].sa = sa; fo[n].off = (w & 0xFFFFu) << 6; fo_done[n++] = 0;
        }
    }
    __asm__ volatile("" : : : "memory");
    fo_n = n;
}
uint32_t dc_fo_n(void) { return fo_n; }
int dc_fo_find(uint32_t sa, uint32_t eo) {
    for (uint32_t i = 0; i < fo_n; i++) if (fo[i].sa == sa && eo - fo[i].off + 0x7FFFu < 0xFFFFu) return (int)i;   /* less than 32 KiB apart */
    return -1;
}
void dc_fo_asked(uint32_t sa, uint32_t eo) {
    const int i = dc_fo_find(sa, eo);
    if (i >= 0) { fo_done[i] = 0x80; fo_at = (uint32_t)i + 1; }
}
int dc_fo_next(uint32_t k, uint32_t *sa, uint32_t *off) {
    const uint32_t n = fo_n, at = fo_at;
    for (uint32_t j = 0; j < n; j++) {
        const uint32_t i = at + j < n ? at + j : at + j - n;
        if (fo_done[i] >= FO_TRY || k--) continue;
        *sa = fo[i].sa; *off = fo[i].off;
        return (int)i;
    }
    return -1;
}
void dc_fo_tried(int i, int ok) { if ((uint32_t)i < fo_n && fo_done[i] < FO_TRY) fo_done[i] += ok ? FO_TRY / 2 : 1; }
int dc_fo_left(int i) { return (uint32_t)i < fo_n && fo_done[i] < FO_TRY; }
int dc_fo_was(int i) { return (uint32_t)i < fo_n && fo_done[i] == 0x80; }
