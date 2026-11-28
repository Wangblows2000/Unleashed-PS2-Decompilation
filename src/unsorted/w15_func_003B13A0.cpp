// func_003B13A0 (SLUS_218.46, 128 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007F0160[];
extern "C" u8 D_007F0F10[];
extern "C" u8 D_007F0F30[];
extern "C" u8 D_007F0F50[];
extern "C" u8 D_007F0F70[];
extern "C" s32 func_00217D10(s32, void*, void*);
extern "C" s32 func_003B13A0(u8* p0) {
    func_00217D10(*(u32*)(p0 + 0x870), D_007F0160, D_007F0F10);
    func_00217D10(*(u32*)(p0 + 0x870), D_007F0160, D_007F0F30);
    func_00217D10(*(u32*)(p0 + 0x870), D_007F0160, D_007F0F50);
    s32 r3 = func_00217D10(*(u32*)(p0 + 0x870), D_007F0160, D_007F0F70);
    return r3;
}
