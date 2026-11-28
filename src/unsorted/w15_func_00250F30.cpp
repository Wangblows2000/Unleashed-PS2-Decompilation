// func_00250F30 (SLUS_218.46, 64 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00250E40(void*, s32);
extern "C" void func_002676B0(void*, s32, void*);
extern "C" void func_00250F30(u8* p0) {
    func_00250E40(p0, 0);
    func_002676B0(p0 + 0xA50, 0, p0);
    *(u32*)(p0 + 0xA68) = 1;
}
