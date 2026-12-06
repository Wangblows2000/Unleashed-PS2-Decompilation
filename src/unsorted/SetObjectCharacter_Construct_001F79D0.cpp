// SetObjectCharacter_Construct (SLUS_218.46, 92 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084F460[];
extern "C" u8 D_0084F490[];
extern "C" void CGameObject3D_Construct(void*);
extern "C" void DisplayerBase_Construct2(void*);
extern "C" void func_002EA790(void*);
extern "C" u8* SetObjectCharacter_Construct(u8* p0) {
    CGameObject3D_Construct(p0);
    *(void**)(p0 + 0x1C) = D_0084F460;
    *(void**)(p0 + 0x48) = D_0084F490;
    DisplayerBase_Construct2(p0 + 0x50);
    DisplayerBase_Construct2(p0 + 0x7C);
    func_002EA790(p0 + 0xA8);
    *(u32*)(p0 + 0xB8) = 0;
    return p0;
}
/* SetObjectCharacter_Construct was func_001F79D0 (address 0x001F79D0); evidence: analysis/naming/names.csv */
