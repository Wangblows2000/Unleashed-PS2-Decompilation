// func_00923760 (PS2ROOT/BIN/ENM_DAY.BIN, 64 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" f32 SetObjectCharacter_vfunc01(void*);
extern "C" s32 func_00921A40(void*, f32);
extern "C" s32 func_00923760(u8* p0) {
    *(u32*)(p0 + 0xC94) = 1;
    f32 r0 = SetObjectCharacter_vfunc01(p0);
    s32 r1 = func_00921A40(p0, (60.0f * r0));
    return r1;
}
