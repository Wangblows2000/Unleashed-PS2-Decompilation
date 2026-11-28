// func_003ED1E0 (SLUS_218.46, 72 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_000DA520(void*, void*, s32);
struct W15V003ED1E0_0 { virtual void v0(); virtual void v1(); virtual void v2(); };
extern "C" s32 func_003ED1E0(u8* p0, s32 p1, s32 p2) {
    ((W15V003ED1E0_0*)p0)->v2();
    s32 r1 = func_000DA520(p0 + 0x1C, p0, p2);
    return r1;
}
