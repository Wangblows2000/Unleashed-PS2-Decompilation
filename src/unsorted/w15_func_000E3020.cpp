// func_000E3020 (SLUS_218.46, 60 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" s32 func_000E3100(void*);
extern "C" void func_000E3020(u8* p0, s32 p1) {
    s32 r0 = func_000E3100(p0);
    *(u32*)(p0 + ((s32)p1 << 2)) = r0;
}
