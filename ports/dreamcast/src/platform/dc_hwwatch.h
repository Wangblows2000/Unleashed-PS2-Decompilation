/* dc_hwwatch: on-screen hang report and the HW-GUARD event log (dc_hwwatch.c).
 *
 * HW-GUARD: every wait on an interrupt-driven hardware completion is bounded; a wait that runs past its bound, and the
 * recovery taken for it, is noted here (IRQ-safe: counters and the last values only). The watcher thread prints one
 * serial line per new event, "HW-GUARD: <class> #n (a b c)" (the first 8 of a class, then every 64th), and the hang
 * report shows the per-class counts. On Flycast none of these bounds is ever reached (completions arrive within
 * microseconds), so a pad that sees a HW-GUARD line fails (tests/input/game/common/boot_to_title.pad expect_absent):
 * the run did something real hardware would hang on. Weak: test ELFs without dc_hwwatch.c link without it. */
#pragma once
#include <stdint.h>
enum {
    HWG_DMA_LOST_P,    /* PVR (SH-4 DMAC ch2 / Holly C2DST) transfer done in hardware, completion IRQ never ran */
    HWG_DMA_LOST_A,    /* AICA (G2 ch0) transfer done in hardware, completion IRQ never ran */
    HWG_DMA_STUCK_P,   /* PVR transfer still running after DC_DMA_ABORT_MS: aborted, request completed */
    HWG_DMA_STUCK_A,   /* AICA transfer still running after DC_DMA_ABORT_MS: aborted, request completed */
    HWG_DMA_DROP_P,    /* PVR request could not be started for DC_DMA_ABORT_MS (channel busy): dropped */
    HWG_DMA_DROP_A,    /* AICA request could not be started for DC_DMA_ABORT_MS: dropped */
    HWG_DISC_LOST,     /* GD-ROM DMA idle in hardware while the reader still waits: end event re-delivered */
    HWG_DISC_STUCK,    /* GD-ROM command running for more than 5 s */
    HWG_PVR_ERR,       /* PVR / TA error interrupt (ISTERR): the hardware rejected TA input or ran out of memory */
    HWG_EE_TOKEN,      /* EE scheduler: token holder blocked on its own gate, or EE idle with a ready thread */
    HWG_YUV_HOLD,      /* a kick waited more than 1 s for a movie YUV conversion on another thread */
    HWG_MUTEX,         /* a thread waited 5 s for a KOS mutex (a lock held across a wait that needs the waiter: deadlock) */
    HWG_N
};
void dc_hw_guard(int cls, uint32_t a, uint32_t b, uint32_t c) __attribute__((weak));
#define DC_HW_GUARD(cls, a, b, c) do { void (*g_)(int, uint32_t, uint32_t, uint32_t) = dc_hw_guard; if (g_) g_((cls), (uint32_t)(a), (uint32_t)(b), (uint32_t)(c)); } while (0)
/* Paint report lines (and the thread snapshot below them) over the displayed picture; serial too. */
void dc_hw_report(const char *const *l, int n) __attribute__((weak));
/* Name for a wait object in the report (static objects of platform modules; up to 24). */
void dc_hw_name(const void *obj, const char *name) __attribute__((weak));
#define DC_HW_NAME(o, n) do { if (dc_hw_name) dc_hw_name((o), (n)); } while (0)
