// EnmAirChaser_CAirChaserParam_Construct_ENM_DAY (PS2ROOT/BIN/ENM_DAY.BIN, 68 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00865140[];
extern "C" void func_002A34D0(void*);
extern "C" u8* EnmAirChaser_CAirChaserParam_Construct_ENM_DAY(u8* p0) {
    func_002A34D0(p0);
    *(void**)(p0 + 0x8) = D_00865140;
    *(u32*)(p0 + 0x18) = 0;
    *(u32*)(p0 + 0x14) = 0;
    *(u32*)(p0 + 0x10) = 1;
    return p0;
}
