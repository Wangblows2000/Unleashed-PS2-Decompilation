// CMessageActor_Construct (SLUS_218.46, 92 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084AF40[];
extern "C" void func_0010CB90(void*, void*, void*);
extern "C" void func_0010CAB0(void*);
extern "C" u8* CMessageActor_Construct(u8* p0) {
    u32 l2C;
    u32 l28;
    *(void**)(p0 + 0x28) = D_0084AF40;
    *(u8*)p0 = 0;
    *(u32*)(p0 + 0x4) = 1;
    *(u32*)(p0 + 0x8) = 0;
    *(u32*)(p0 + 0xC) = 0;
    func_0010CB90(p0 + 0x10, (u8*)&l2C, (u8*)&l28);
    func_0010CAB0(p0 + 0x1C);
    return p0;
}
/* CMessageActor_Construct was func_0010BA30 (address 0x0010BA30); evidence: analysis/naming/names.csv */
