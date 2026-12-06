// CSonicAnimationInfo_Construct (SLUS_218.46, 68 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084B360[];
extern "C" void func_00160F50(void*, void*, void*);
extern "C" void func_001608F0(void*);
extern "C" u8* CSonicAnimationInfo_Construct(u8* p0) {
    u32 l2C;
    u32 l28;
    *(void**)(p0 + 0x10) = D_0084B360;
    func_00160F50(p0, (u8*)&l2C, (u8*)&l28);
    func_001608F0(p0);
    return p0;
}
/* CSonicAnimationInfo_Construct was func_00160820 (address 0x00160820); evidence: analysis/naming/names.csv */
