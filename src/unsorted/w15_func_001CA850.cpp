// func_001CA850 (SLUS_218.46, 48 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_0017ACE0(void*);
extern "C" s32 func_001DC4E0(s32, s32);
extern "C" s32 func_001CA850(u8* p0) {
    func_0017ACE0(p0);
    s32 r1 = func_001DC4E0(*(u32*)(p0 + 0x170), 0);
    return r1;
}
