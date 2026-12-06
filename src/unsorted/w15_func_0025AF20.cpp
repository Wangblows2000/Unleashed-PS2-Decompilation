// CSonicViewObject_Construct (SLUS_218.46, 68 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00851770[];
extern "C" u8 D_00851788[];
extern "C" void NNOptMotionObject_Construct(void*);
extern "C" u8* CSonicViewObject_Construct(u8* p0) {
    NNOptMotionObject_Construct(p0);
    *(void**)p0 = D_00851770;
    *(void**)(p0 + 0xE4) = D_00851788;
    *(u32*)(p0 + 0x150) = 0;
    return p0;
}
/* CSonicViewObject_Construct was func_0025AF20 (address 0x0025AF20); evidence: analysis/naming/names.csv */
