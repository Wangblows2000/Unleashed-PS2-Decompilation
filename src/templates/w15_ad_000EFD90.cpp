// Family template: straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8 D_@A0@[];
extern "C" u32 D_@A1@;
extern "C" u32 D_@A2@;
extern "C" s32 func_@A3@(void*);
extern "C" s32 func_@A4@(void*);
extern "C" void func_@A5@(void*, s32);
struct W15V000EFD90_4 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); };
extern "C" void func_@SELF@(u8* p0) {
    s32 r0 = func_@A3@(D_@A0@);
    D_@A1@ = r0;
    func_@A4@(D_@A0@);
    s32 r2 = func_@A4@(D_@A0@);
    func_@A5@(D_@A0@, r2);
    D_@A2@ = D_@A1@;
    ((W15V000EFD90_4*)p0)->v17();
}
