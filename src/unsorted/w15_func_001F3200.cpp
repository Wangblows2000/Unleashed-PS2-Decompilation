// func_001F3200 (SLUS_218.46, 96 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_001EF830(s32, s32, s32);
struct W15V001F3200_0 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual s32 v4(s32); };
extern "C" void func_001F3200(u8* p0, s32 p1, u8* p2, s32 p3, u8* p4, s32 p5) {
    s32 r0 = ((W15V001F3200_0*)p4)->v4(p5);
    s32 r1 = func_001EF830(p1, *(u32*)(p2 + 0x20), r0);
    *(u8*)p0 = r1;
}
