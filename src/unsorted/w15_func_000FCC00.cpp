// func_000FCC00 (SLUS_218.46, 92 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_008776C0[];
extern "C" u8 D_0089B3D0[];
extern "C" void func_000E05F0(void*, void*);
extern "C" void func_0029E180(void*, void*);
extern "C" void func_005182E0(void*, void*);
struct W15V000FCC00_3 { u8 pad[0xD4];  virtual void v0(); };
extern "C" void func_000FCC00(u8* p0) {
    u32 l60[16];
    u32 l20[16];
    func_000E05F0(D_008776C0, (u8*)&l60);
    func_0029E180((u8*)&l20, (u8*)&l60);
    func_005182E0(D_0089B3D0, (u8*)&l20);
    ((W15V000FCC00_3*)p0)->v0();
}
