// func_004A51E0 (SLUS_218.46, 112 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0087C320[];
extern "C" u32 D_008709A0;
extern "C" u32 D_008709A4;
extern "C" s32 func_000E68A0(void*);
extern "C" s32 func_000E6890(void*);
extern "C" void func_000E6880(void*, s32);
struct W15V004A51E0_4 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); };
extern "C" void func_004A51E0(u8* p0) {
    s32 r0 = func_000E68A0(D_0087C320);
    D_008709A0 = r0;
    func_000E6890(D_0087C320);
    s32 r2 = func_000E6890(D_0087C320);
    func_000E6880(D_0087C320, r2);
    D_008709A4 = D_008709A0;
    ((W15V004A51E0_4*)p0)->v17();
}
