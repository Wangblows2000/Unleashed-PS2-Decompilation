// SquirrelObject_CopyConstruct (SLUS_218.46, 76 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084F410[];
extern "C" u32 D_00872F70;
extern "C" void func_00116B70(s32, void*);
extern "C" u8* SquirrelObject_CopyConstruct(u8* p0, u8* p1) {
    *(void**)p0 = D_0084F410;
    *(u32*)(p0 + 0x4) = *(u32*)(p1 + 0x4);
    *(f32*)(p0 + 0x8) = *(f32*)(p1 + 0x8);
    func_00116B70(D_00872F70, p0 + 0x4);
    return p0;
}
/* SquirrelObject_CopyConstruct was func_001F4770 (address 0x001F4770); evidence: analysis/naming/names.csv */
