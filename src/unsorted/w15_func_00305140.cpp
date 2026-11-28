// func_00305140 (SLUS_218.46, 96 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_003173C0(void*, void*);
extern "C" void func_00305140(u8* p0, u8* p1) {
    *(u32*)p0 = *(u32*)p1;
    func_003173C0(p0 + 0x4, p1 + 0x4);
    func_003173C0(p0 + 0xC, p1 + 0xC);
    func_003173C0(p0 + 0x14, p1 + 0x14);
    *(f32*)(p0 + 0x1C) = *(f32*)(p1 + 0x1C);
}
