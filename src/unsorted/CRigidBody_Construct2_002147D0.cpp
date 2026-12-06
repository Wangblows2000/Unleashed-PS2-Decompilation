// CRigidBody_Construct2 (SLUS_218.46, 104 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00850280[];
extern "C" void CEntityUnit_Construct(void*);
extern "C" void func_00214CB0(void*, s32);
extern "C" u8* CRigidBody_Construct2(u8* p0, s32 p1, s32 p2) {
    CEntityUnit_Construct(p0);
    *(void**)p0 = D_00850280;
    *(u32*)(p0 + 0xB0) = 0;
    *(u32*)(p0 + 0xB4) = 0;
    *(u32*)(p0 + 0xB8) = 0;
    *(u32*)(p0 + 0xBC) = 0;
    *(u32*)(p0 + 0xC0) = 0;
    *(u32*)(p0 + 0xC4) = 0;
    *(u32*)(p0 + 0xC8) = 0;
    func_00214CB0(p0, p2);
    return p0;
}
/* CRigidBody_Construct2 was func_002147D0 (address 0x002147D0); evidence: analysis/naming/names.csv */
