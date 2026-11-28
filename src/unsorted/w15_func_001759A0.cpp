// func_001759A0 (SLUS_218.46, 92 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00175AD0(void*);
extern "C" s32 func_00175BB0(void*);
extern "C" void func_001856D0(s32, s32);
extern "C" s32 func_0018B300(s32);
extern "C" void func_001759A0(u8* p0) {
    func_00175AD0(p0);
    s32 r1 = func_00175BB0(p0);
    func_001856D0(r1, 0x11);
    func_001856D0(r1, 5);
    s32 r4 = func_0018B300(r1);
    *(u8*)(p0 + 0x60) = r4;
}
