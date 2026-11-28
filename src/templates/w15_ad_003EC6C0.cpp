// Family template: straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8 D_@A0@[];
extern "C" void func_@A1@(void*);
extern "C" void func_@A2@(void*);
extern "C" u8* func_@SELF@(u8* p0) {
    *(void**)(p0 + 0x1C) = D_@A0@;
    func_@A1@(p0 + 0x10);
    *(void**)(p0 + 0x2C) = D_@A0@;
    func_@A1@(p0 + 0x20);
    func_@A2@(p0);
    return p0;
}
