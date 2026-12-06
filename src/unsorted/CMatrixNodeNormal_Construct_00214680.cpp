// CMatrixNodeNormal_Construct (SLUS_218.46, 84 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00850240[];
extern "C" u8 D_007C2DE0[];
extern "C" void CMatrixNode_Construct(void*);
extern "C" void func_001FA490(void*, void*);
extern "C" u8* CMatrixNodeNormal_Construct(u8* p0) {
    CMatrixNode_Construct(p0);
    *(void**)p0 = D_00850240;
    func_001FA490(p0 + 0x30, D_007C2DE0);
    func_001FA490(p0 + 0x70, D_007C2DE0);
    return p0;
}
/* CMatrixNodeNormal_Construct was func_00214680 (address 0x00214680); evidence: analysis/naming/names.csv */
