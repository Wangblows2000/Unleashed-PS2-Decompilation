// func_0016C9E0 (SLUS_218.46, 92 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
struct W15V0016C9E0_0 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual s32 v17(); };
struct W15V0016C9E0_1 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual s32 v19(); };
extern "C" s32 func_0016C9E0(u8* p0, u8* p1) {
    s32 r0 = ((W15V0016C9E0_0*)*(u8**)(p0 + 0x170))->v17();
    *(u8*)(p1 + 0x10) = r0;
    s32 r1 = ((W15V0016C9E0_1*)*(u8**)(p0 + 0x170))->v19();
    *(u32*)(p1 + 0x14) = r1;
    return 1;
}
