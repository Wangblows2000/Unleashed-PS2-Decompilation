// func_001FA8B0 (SLUS_218.46, 68 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_001FAA20(void*);
struct W15V001FA8B0_1 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(s32); };
extern "C" void func_001FA8B0(u8* p0, s32 p1, s32 p2) {
    func_001FAA20(p0);
    ((W15V001FA8B0_1*)p0)->v3(p2);
}
