// CGameObject3D_Construct (SLUS_218.46, 76 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00850DE0[];
extern "C" u8 D_00850E10[];
extern "C" void TObject_Construct(void*);
extern "C" void CMessageActor_Construct(void*);
extern "C" u8* CGameObject3D_Construct(u8* p0) {
    TObject_Construct(p0);
    CMessageActor_Construct(p0 + 0x20);
    *(void**)(p0 + 0x1C) = D_00850DE0;
    *(void**)(p0 + 0x48) = D_00850E10;
    *(u32*)(p0 + 0x4C) = 0;
    return p0;
}
/* CGameObject3D_Construct was func_0023ABD0 (address 0x0023ABD0); evidence: analysis/naming/names.csv */
