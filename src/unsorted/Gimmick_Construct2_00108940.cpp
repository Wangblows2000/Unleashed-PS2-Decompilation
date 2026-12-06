// Gimmick_Construct2 (SLUS_218.46, 156 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084AEA0[];
extern "C" u8 D_0084AED0[];
extern "C" void SetObjectCharacter_Construct(void*, s32);
extern "C" void func_00109CA0(void*);
extern "C" void func_00108C50(void*, s32);
extern "C" u8* Gimmick_Construct2(u8* p0, s32 p1, s32 p2) {
    SetObjectCharacter_Construct(p0, p2);
    *(void**)(p0 + 0x1C) = D_0084AEA0;
    *(void**)(p0 + 0x48) = D_0084AED0;
    func_00109CA0(p0 + 0x100);
    func_00109CA0(p0 + 0x10C);
    func_00109CA0(p0 + 0x118);
    func_00109CA0(p0 + 0x124);
    func_00109CA0(p0 + 0x130);
    func_00109CA0(p0 + 0x13C);
    func_00109CA0(p0 + 0x148);
    func_00109CA0(p0 + 0x154);
    func_00108C50(p0, p1);
    return p0;
}
/* Gimmick_Construct2 was func_00108940 (address 0x00108940); evidence: analysis/naming/names.csv */
