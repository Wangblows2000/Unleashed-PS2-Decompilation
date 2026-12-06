// CSDLIB_CSceneMotionRepeat_Construct2 (SLUS_218.46, 92 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00850350[];
extern "C" u8 D_00852010[];
extern "C" u8 D_00851FE0[];
extern "C" void func_00109CA0(void*);
extern "C" u8* CSDLIB_CSceneMotionRepeat_Construct2(u8* p0) {
    *(void**)p0 = D_00850350;
    func_00109CA0(p0 + 0x4);
    *(void**)p0 = D_00852010;
    *(void**)p0 = D_00851FE0;
    *(u32*)(p0 + 0x10) = 1;
    *(u32*)(p0 + 0x14) = 1;
    return p0;
}
/* CSDLIB_CSceneMotionRepeat_Construct2 was func_00219D00 (address 0x00219D00); evidence: analysis/naming/names.csv */
