// CActorPosi_Construct (SLUS_218.46, 72 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084A2C0[];
extern "C" u8 D_00850F20[];
extern "C" void func_001F94C0(void*);
extern "C" void func_00253A40(void*);
extern "C" u8* CActorPosi_Construct(u8* p0) {
    *(void**)(p0 + 0xC) = D_0084A2C0;
    func_001F94C0(p0);
    *(void**)(p0 + 0xC) = D_00850F20;
    func_00253A40(p0);
    return p0;
}
/* CActorPosi_Construct was func_002539C0 (address 0x002539C0); evidence: analysis/naming/names.csv */
