// func_00157CE0 (SLUS_218.46, 72 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00157C60();
extern "C" void Sq_NativeErrorHandler();
extern "C" void func_0011B360(s32, void*);
extern "C" void func_00117E60(s32, void*, s32);
extern "C" s32 func_00116600(s32);
extern "C" s32 func_00157CE0(s32 p0) {
    func_0011B360(p0, (u8*)func_00157C60);
    func_00117E60(p0, (u8*)Sq_NativeErrorHandler, 0);
    s32 r2 = func_00116600(p0);
    return r2;
}
