// func_0022C500 (SLUS_218.46, 72 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00850660[];
extern "C" u8 D_00850694[];
extern "C" void func_001FB440(void*);
extern "C" void func_0022A7D0(void*);
extern "C" u8* func_0022C500(u8* p0) {
    func_001FB440(p0);
    func_0022A7D0(p0 + 0x3C);
    *(void**)p0 = D_00850660;
    *(void**)(p0 + 0x3C) = D_00850694;
    return p0;
}
