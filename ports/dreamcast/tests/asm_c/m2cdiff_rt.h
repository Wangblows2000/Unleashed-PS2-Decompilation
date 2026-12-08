/* Harness side of tests/asm_c/m2cdiff.cpp: generated stubs (stubs.cpp) and run wrappers (tab.cpp). */
#pragma once
#include <stdint.h>
#include <string.h>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
extern "C" u64 h_call(u32 id, char rt, const u32 *i, int ni, const f32 *f, int nf);
extern "C" u64 h_call_v(u32 id, char rt, const u32 *i, int ni, const f32 *f, int nf, int ap);
extern "C" void h_dummy(u32 id);
static inline f32 h_f32(u64 v) { return (f32)((int32_t)(v & 0xFFFFF) - 0x80000) / 256.0f; }
extern u64 h_retv;
static inline void h_ret(u32 v) { h_retv = v; }
static inline void h_ret(u64 v) { h_retv = v; }
static inline void h_ret(f32 v) { u32 b; memcpy(&b, &v, 4); h_retv = b; }
struct HFn { const char *name; char rt; int ni, nf; void (*a)(const u32 *, const f32 *); void (*b)(const u32 *, const f32 *); };
extern const HFn h_fns[]; extern const int h_nfns;
