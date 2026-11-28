// func_003929D0 (SLUS_218.46, 48 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00872F98;
extern "C" u8* func_001090D0(s32, s32);
struct W15V003929D0_1 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(s32); };
extern "C" void func_003929D0(s32 p0) {
    u8* r0 = func_001090D0(p0, 0);
    ((W15V003929D0_1*)r0)->v3(D_00872F98);
}
