// func_004DFC70 (SLUS_218.46, 100 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_003D83D0(void*, f32);
extern "C" void func_003D84C0(void*, f32);
extern "C" void func_004DFC70(u8* p0) {
    func_003D83D0(p0 + 0x250, 0.0f);
    func_003D84C0(p0 + 0x250, 1.0f);
    func_003D83D0(p0 + 0x278, 0.0f);
    func_003D84C0(p0 + 0x278, 1.0f);
    *(u8*)(p0 + 0x2A1) = (*(u8*)(p0 + 0x2A1) + 1);
}
