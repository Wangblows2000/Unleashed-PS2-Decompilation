/* dc_crumb: last-event markers drawn straight into the scanned-out framebuffer (dc_crumb.c). They stay visible after a
 * hard lock of the CPU, which no thread can report. Row = subsystem; a, b = event data (hex). IRQ-safe, no locks. */
#pragma once
#include <stdint.h>
void dc_crumb(int row, uint32_t a, uint32_t b) __attribute__((weak));
#define DC_CRUMB(r, a, b) do { if (dc_crumb) dc_crumb((r), (uint32_t)(a), (uint32_t)(b)); } while (0)
enum { CR_DISC = 0, CR_DISC_END, CR_PVRDMA, CR_AICADMA, CR_DMAIRQ, CR_MOVIE, CR_TA, CR_FLIP, CR_AST, CR_TICK, CR_MISS, CR_PAGER, CR_RESUME, CR_ABORT, CR_L2W, CR_L2R, CR_NROWS };
