// func_003FC200 (SLUS_218.46, 72 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8* func_000FDA10(void*, s32);
extern "C" void func_002A3540(void*, s32);
extern "C" void func_000FD190(void*);
extern "C" void func_003FC200(u8* p0) {
    u8* r0 = func_000FDA10(p0 + 0x814, 0);
    func_002A3540(p0, *(u32*)(r0 + 0x14));
    func_000FD190(p0 + 0x814);
    *(u32*)(p0 + 0x80C) = 1;
}
