/* Diagnostic monitoring switch. DC_NOSTATS is defined only by the dist profile (Makefile DIST_VARS): report printfs,
 * stat-only timer reads and stat counters compile out; dev builds keep them (tools/gates.sh parses the report lines).
 * Never wrap state that feeds a decision (particle culling part_prev, VRAM / cache sizing samples). */
#ifndef DC_STATS_H
#define DC_STATS_H
#ifdef DC_NOSTATS
#define DC_STAT_NS() 0ull
#define DC_STAT(...) ((void)0)
#else
#ifdef _arch_dreamcast
#include <arch/timer.h>
#define DC_STAT_NS() timer_ns_gettime64()
#else   /* host tools (build/coldlz) and host tests */
#define DC_STAT_NS() 0ull
#endif
#define DC_STAT(...) __VA_ARGS__
#endif
#endif
