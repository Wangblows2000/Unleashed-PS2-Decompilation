// func_000FEC40 (SLUS_218.46, 64 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_000FEC40(u8* p0) {
    *(u32*)p0 = (((s32)(*(u32*)p0 & 0xFF) << 24) | (((s32)(*(u32*)p0 & 0xFF00) << 8) | (((u32)(*(u32*)p0 & 0xFF000000) >> 24) | ((u32)(*(u32*)p0 & 0xFF0000) >> 8))));
}
