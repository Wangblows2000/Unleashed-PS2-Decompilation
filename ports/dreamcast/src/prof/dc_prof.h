/* SH-4 sampling profiler (dev builds): timer unit TMU1 (unused by KOS) interrupts at a fixed rate (priority 15); the ISR records the interrupted context's PC, its PR (return address = caller of a
 * leaf) and the interrupted KOS thread into fixed-size open-addressing histograms. A low-priority thread prints the
 * histograms to the serial console (dbgio) every `period_ms` and resets them, so each dump is one time window.
 * Host side: tools/prof/symbolize.py (ELF symbols / link map -> function self time, PS2 addresses, origin class).
 *
 * Output (one window):  PROF W <seq> <t_ms> <samples> <dropped> <hz> <paused> <tag>
 *                       PROF F <frames> <vblanks>                 (KOS pvr_get_stats deltas over the window)
 *                       PROF T <tid> <samples> <label>
 *                       PROF P <pc> <n> [<pc> <n> ...]            (hex, every non-zero entry, 12 per line)
 *                       PROF R <pc> <pr> <n> [<pc> <pr> <n> ...]  (hex, 8 per line)
 *                       PROF E <seq>
 * Samples are not taken while interrupts are masked at IMASK 15 (they land on the first instruction after the unmask)
 * or inside other interrupt handlers (they land on the interrupted code after the handler returns).
 */
#ifndef DC_PROF_H
#define DC_PROF_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
/* hz: sample rate (0 = 997, prime to stay out of step with 60 Hz frames and the 100 Hz scheduler tick).
 * period_ms: dump+reset interval in milliseconds (0: no dump thread; call dc_prof_dump yourself). */
void dc_prof_start(unsigned hz, unsigned period_ms);
/* as dc_prof_start; frames > 0: a window every `frames` rendered frames (PVR scenes) instead of every period_ms */
void dc_prof_start_frames(unsigned hz, unsigned period_ms, unsigned frames);
void dc_prof_init(void);                 /* dc_prof_start(997, 10000) */
void dc_prof_stop(void);
void dc_prof_dump(const char *tag, int reset);   /* print the current window (tag in the W line), optionally reset */
#ifdef __cplusplus
}
#endif
#endif
