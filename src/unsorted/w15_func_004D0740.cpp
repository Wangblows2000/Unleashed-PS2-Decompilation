// func_004D0740 (SLUS_218.46, 104 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8* func_00109970(void*, s32);
struct W15V004D0740_1 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(s32); };
struct W15V004D0740_3 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(s32); };
extern "C" void func_004D0740(u8* p0) {
    u8* r0 = func_00109970(p0, 0);
    ((W15V004D0740_1*)r0)->v3(*(u32*)(p0 + 0x214));
    u8* r2 = func_00109970(p0, 1);
    ((W15V004D0740_3*)r2)->v3(*(u32*)(p0 + 0x214));
    *(u8*)(p0 + 0x1E1) = (*(u8*)(p0 + 0x1E1) + 1);
}
