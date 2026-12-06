// CLCubeMovable_Construct (SLUS_218.46, 104 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_008559D0[];
extern "C" u8 D_00855990[];
extern "C" void func_00389480(void*);
extern "C" u8* CLCubeMovable_Construct(u8* p0) {
    *(void**)p0 = D_008559D0;
    *(void**)p0 = D_00855990;
    func_00389480(p0 + 0x4);
    func_00389480(p0 + 0x84);
    func_00389480(p0 + 0x104);
    *(u32*)(p0 + 0x184) = 0;
    *(u32*)(p0 + 0x188) = 0;
    *(u32*)(p0 + 0x18C) = 0x80000000;
    *(u32*)(p0 + 0x190) = 0;
    return p0;
}
/* CLCubeMovable_Construct was func_00388FF0 (address 0x00388FF0); evidence: analysis/naming/names.csv */
