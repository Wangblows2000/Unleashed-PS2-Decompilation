/* Dreamcast port wrapper for the decomp's include/common.h (found first via gamelink.py's -I order).
 * The original game was compiled for the PS2 MIPS EABI, where 64-bit types (long long, double) are 8-byte aligned;
 * GCC for SH-4 aligns them to 4. Decomp structs with a 64-bit member after a 4-byte one would get different member
 * offsets and sizes than the original binary, the translated MIPS code and the PS2 data window use. Re-declare the
 * decomp's 64-bit typedefs with the EABI alignment (raw `double` / `long long` in decomp sources are rewritten to
 * these by gamelink.py). Layout-only: the types stay identical for overloading and arithmetic. */
#ifndef DC_COMMON_WRAP_H
#define DC_COMMON_WRAP_H
#define s64 dc_mw_s64_raw
#define u64 dc_mw_u64_raw
#define f64 dc_mw_f64_raw
#include_next "common.h"
#undef s64
#undef u64
#undef f64
typedef signed long long s64 __attribute__((aligned(8)));
typedef unsigned long long u64 __attribute__((aligned(8)));
typedef double f64 __attribute__((aligned(8)));
#endif
