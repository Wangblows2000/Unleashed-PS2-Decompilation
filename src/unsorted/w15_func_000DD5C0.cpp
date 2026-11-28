// func_000DD5C0 (SLUS_218.46, 104 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00881440[];
extern "C" void func_00518920();
extern "C" void* D_00870A20;
extern "C" void func_005189C0();
extern "C" void* D_00870A1C;
extern "C" u8 D_000DD5A0[];
extern "C" u8 D_000DD5B0[];
extern "C" void func_000FF070(void*);
extern "C" void func_00107AA0(s32);
extern "C" void func_00108510(void*, void*);
extern "C" s32 func_00107AD0();
extern "C" s32 func_000DD5C0(s32 p0) {
    func_000FF070(D_00881440);
    D_00870A20 = (u8*)func_00518920;
    D_00870A1C = (u8*)func_005189C0;
    func_00107AA0(p0);
    func_00108510(D_000DD5A0, D_000DD5B0);
    s32 r3 = func_00107AD0();
    return r3;
}
