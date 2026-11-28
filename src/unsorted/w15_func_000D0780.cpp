// func_000D0780 (SLUS_218.46, 60 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_00872CC4;
extern "C" u32 D_00870988;
extern "C" u32 D_00872C30;
extern "C" u32 D_0087098C;
extern "C" void func_000D0810(s32);
struct W15V000D0780_1 { u8 pad[0x4]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); };
extern "C" void func_000D0780() {
    func_000D0810(0);
    ((W15V000D0780_1*)D_00872CC4)->v10();
    D_00872C30 = D_00870988;
    D_0087098C = D_00870988;
}
