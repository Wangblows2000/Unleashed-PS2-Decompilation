// func_004799C0 (SLUS_218.46, 72 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_003432D0(s32);
extern "C" void func_004799C0(u8* p0) {
    u32 t0 = *(u32*)(p0 + 0x198);
    func_003432D0(t0);
    u8* t2 = *(u8**)(p0 + 0x198);
    *(u32*)(t2 + 0xC0) = 0;
    u8* t4 = *(u8**)(p0 + 0x198);
    *(u8*)(t4 + 0x94) = 0;
    *(u32*)(t4 + 0xA4) = 0;
    *(u32*)(p0 + 0x19C) = -1;
    *(u32*)(p0 + 0x1AC) = -1;
}
