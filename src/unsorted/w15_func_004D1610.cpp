// func_004D1610 (SLUS_218.46, 76 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_001F9D70(void*, void*);
extern "C" void func_004D05A0(void*, f32);
struct W15V004D1610_1 { u8 pad[0x1C]; virtual void v0(); virtual f32 v1(); };
extern "C" s32 func_004D1610(u8* p0, u8* p1) {
    func_001F9D70(p0 + 0xC0, p1 + 0x10);
    f32 r1 = ((W15V004D1610_1*)p0)->v1();
    func_004D05A0(p0, r1);
    return 1;
}
