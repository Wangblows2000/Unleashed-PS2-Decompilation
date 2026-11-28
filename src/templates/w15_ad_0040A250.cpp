// Family template: straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void*, s32);
extern "C" void func_@A1@(void*, f32);
extern "C" void func_@SELF@(u8* p0) {
    func_@A0@(p0, 0);
    func_@A1@(p0 + 0x1E4, *(f32*)(p0 + 0x214));
    *(u8*)(p0 + 0x211) = (*(u8*)(p0 + 0x211) + 1);
}
