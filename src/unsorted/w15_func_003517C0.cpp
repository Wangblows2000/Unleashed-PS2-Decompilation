// CVector_Construct58 (SLUS_218.46, 128 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084A2C0[];
extern "C" void func_001F94C0(void*);
extern "C" s32 Heap_Alloc(s32, s32, s32, s32);
extern "C" void func_00351A60(void*);
extern "C" u8* CVector_Construct58(u8* p0) {
    *(void**)(p0 + 0x1C) = D_0084A2C0;
    func_001F94C0(p0 + 0x10);
    *(void**)(p0 + 0x2C) = D_0084A2C0;
    func_001F94C0(p0 + 0x20);
    *(void**)(p0 + 0x3C) = D_0084A2C0;
    func_001F94C0(p0 + 0x30);
    s32 r3 = Heap_Alloc(0x40, 0, 0, 0);
    *(u32*)(p0 + 0x50) = r3;
    func_00351A60(p0);
    return p0;
}
/* CVector_Construct58 was func_003517C0 (address 0x003517C0); evidence: analysis/naming/names.csv */
