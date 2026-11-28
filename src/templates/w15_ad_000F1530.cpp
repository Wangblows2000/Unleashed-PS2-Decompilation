// Family template: straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8 D_@A0@[];
extern "C" u8 D_@A1@[];
extern "C" u8 D_@A2@[];
extern "C" u8* func_@SELF@(u8* p0, s32 p1) {
    *(void**)(p0 + 0xC) = D_@A0@;
    *(u32*)p0 = 0;
    *(void**)(p0 + 0xC) = D_@A1@;
    *(void**)(p0 + 0xC) = D_@A2@;
    *(u8*)(p0 + 0x10) = p1;
    return p0;
}
