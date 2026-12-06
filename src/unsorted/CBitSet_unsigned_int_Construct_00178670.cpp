// CBitSet_unsigned_int_Construct (SLUS_218.46, 64 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084BF40[];
extern "C" void func_00178720(void*);
extern "C" void func_00178890(void*);
extern "C" u8* CBitSet_unsigned_int_Construct(u8* p0) {
    *(void**)(p0 + 0xC) = D_0084BF40;
    *(u32*)(p0 + 0x8) = 0;
    func_00178720(p0);
    func_00178890(p0);
    return p0;
}
/* CBitSet_unsigned_int_Construct was func_00178670 (address 0x00178670); evidence: analysis/naming/names.csv */
