// func_000E3690 (SLUS_218.46, 68 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_000D6170();
struct W15V000E3690_0 { u8 pad[0x4]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); };
struct W15V000E3690_2 { u8 pad[0x4]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); };
extern "C" void func_000E3690(u8* p0) {
    ((W15V000E3690_0*)p0)->v9();
    func_000D6170();
    ((W15V000E3690_2*)p0)->v7();
}
