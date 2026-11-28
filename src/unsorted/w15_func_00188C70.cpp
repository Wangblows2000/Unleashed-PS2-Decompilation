// func_00188C70 (SLUS_218.46, 132 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007C2DE0[];
extern "C" void func_00178820(s32, s32);
extern "C" f32 func_0018B640(void*);
extern "C" s32 func_00214770(s32, void*);
extern "C" s32 func_00188C70(u8* p0) {
    func_00178820(*(u32*)(p0 + 0x37C), 0x1B);
    func_00178820(*(u32*)(p0 + 0x37C), 0x1A);
    func_00178820(*(u32*)(p0 + 0x37C), 0x27);
    func_00178820(*(u32*)(p0 + 0x37C), 0x26);
    func_00178820(*(u32*)(p0 + 0x37C), 0x28);
    func_00178820(*(u32*)(p0 + 0x37C), 0x25);
    f32 r6 = func_0018B640(p0);
    *(f32*)(p0 + 0x4F8) = r6;
    s32 r7 = func_00214770(*(u32*)(p0 + 0x4FC), D_007C2DE0);
    return r7;
}
