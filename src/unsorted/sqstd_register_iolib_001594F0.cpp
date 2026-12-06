// sqstd_register_iolib (SLUS_218.46, 292 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007ACA58[];
extern "C" u8 D_007ACAD8[];
extern "C" u8 D_0075A9D0[];
extern "C" u8 D_0075AA00[];
extern "C" u8 D_007ACBD0[];
extern "C" u8 D_0077F760[];
extern "C" u8 D_007ACBD8[];
extern "C" u8 D_007ACBE0[];
extern "C" s32 func_00119AD0(s32);
extern "C" void declare_stream(s32, void*, s32, void*, void*, void*);
extern "C" void sq_pushstring(s32, void*, s32);
extern "C" void sqstd_createfile(s32, s32, s32);
extern "C" void sq_newslot(s32, s32, s32);
extern "C" void sq_settop(s32, s32);
extern "C" s32 sqstd_register_iolib(s32 p0) {
    s32 r0 = func_00119AD0(p0);
    declare_stream(p0, D_007ACA58, 0x80000001, D_007ACAD8, D_0075A9D0, D_0075AA00);
    sq_pushstring(p0, D_007ACBD0, -1);
    sqstd_createfile(p0, *(u32*)((*(u8**)D_0077F760) + 0x8), 0);
    sq_newslot(p0, -3, 0);
    sq_pushstring(p0, D_007ACBD8, -1);
    sqstd_createfile(p0, *(u32*)((*(u8**)D_0077F760) + 0x4), 0);
    sq_newslot(p0, -3, 0);
    sq_pushstring(p0, D_007ACBE0, -1);
    sqstd_createfile(p0, *(u32*)((*(u8**)D_0077F760) + 0xC), 0);
    sq_newslot(p0, -3, 0);
    sq_settop(p0, r0);
    return 0;
}
/* sqstd_register_iolib was func_001594F0 (address 0x001594F0); evidence: analysis/naming/names.csv */
