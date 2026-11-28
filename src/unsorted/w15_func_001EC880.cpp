// func_001EC880 (SLUS_218.46, 100 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_001ECA30(void*);
extern "C" void func_001ECAA0(void*);
extern "C" void func_001ECC60(void*);
extern "C" void func_001ED820(void*);
extern "C" void func_001ECED0(void*);
extern "C" void func_001EDA60(void*);
extern "C" void func_001EDAE0(void*, s32);
extern "C" void func_001EC880(u8* p0) {
    func_001ECA30(p0);
    func_001ECAA0(p0);
    func_001ECC60(p0);
    func_001ED820(p0);
    func_001ECED0(p0);
    func_001EDA60(p0);
    func_001EDAE0(p0, 0);
    *(u32*)(p0 + 0x17C) = 0;
    *(u32*)(p0 + 0x180) = 0;
    *(u32*)(p0 + 0xC4) = 0;
}
