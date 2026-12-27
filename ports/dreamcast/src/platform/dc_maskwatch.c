/* Stats discs: is a game function that tests/mem/pinned.py lets go to .cold (src/mem/unpinned.txt) ever entered with
 * interrupts masked, or on the interrupt thread (dc_ps2k_intc.c)?  There a page that is away is fatal, or leaves a handler
 * half done; whether it is away at that moment is chance, so every entry is looked at, page there or not.  The link wraps the
 * functions with stubs (tools/maskwatch.py -> build/maskwatch.S); an entry that is wrong comes here before the function runs.
 * Inside a real interrupt SR.BL is set and IMASK as it was; there a TLB miss resets the machine: looked at too.
 * Expected: no "maskwatch: ... entered" line. The report names those that ran. The game disc has none of this. */
#ifndef DC_NOSTATS
#include <kos.h>
#include <stdio.h>
extern const uint16_t dc_maskwatch_n;
extern uint8_t dc_maskwatch_ran[];
extern const uint32_t dc_maskwatch_fn[];
void dc_maskwatch_hit(uint32_t fn, uint32_t pr, uint32_t sr);
void dc_maskwatch_hit(uint32_t fn, uint32_t pr, uint32_t sr) {
    static struct { uint32_t fn, pr; } was[32];
    static volatile uint32_t n;
    const int o = irq_disable();
    uint32_t i = 0;
    while (i < n && (was[i].fn != fn || was[i].pr != pr)) i++;
    const int fresh = i == n && n < 32;
    if (fresh) { was[n].fn = fn; was[n].pr = pr; n++; }
    irq_restore(o);
    if (!fresh) return;
    char b[160];                             /* (no printf: stdout's lock cannot be waited for here) */
    snprintf(b, sizeof b, "maskwatch: %08lx entered %s, sr %08lx, from %08lx, thread '%.24s'\n", (unsigned long)fn,
             sr >> 28 & 1u ? "inside an interrupt" : sr & 0xF0u ? "with interrupts masked" : "on the interrupt thread", (unsigned long)sr, (unsigned long)pr,
             thd_current ? thd_current->label : "?");
    dbgio_write_str(b);
}
extern int dc_cold_playing(void);
void dc_maskwatch_report(void);
void dc_maskwatch_report(void) {        /* dc_cold.c rate_reporter: the ones that ran since the last look, each named once in play and once
                                         * outside it. Those of play may cost a page read there: candidates for src/mem/hot.txt */
    static uint8_t hello, said[480];            /* 480: tools/maskwatch.py's limit */
    if (!hello) { hello = 1; printf("maskwatch: %u unpinned functions watched\n", dc_maskwatch_n); }
    const uint8_t play = dc_cold_playing() ? 2 : 1;
    for (uint32_t i = 0; i < dc_maskwatch_n;) {
        char b[160]; int n = 0;
        for (; i < dc_maskwatch_n && n < 130; i++) if (dc_maskwatch_ran[i]) {
            dc_maskwatch_ran[i] = 0;
            if (said[i] & play) continue;
            said[i] |= play;
            n += snprintf(b + n, sizeof b - (size_t)n, " %08lx", (unsigned long)dc_maskwatch_fn[i]);
        }
        if (n) printf("maskwatch: ran (%s):%s\n", play == 2 ? "play" : "else", b);
    }
}
#endif
