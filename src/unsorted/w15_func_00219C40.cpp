// CSDLIB_RCPtr_CSDLIB_CScene_Construct2 (SLUS_218.46, 76 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00850390[];
extern "C" void CSDLIB_RCPtrAbs_Construct(void*);
extern "C" void CsdmRCPtr_Assign(void*, s32);
extern "C" u8* CSDLIB_RCPtr_CSDLIB_CScene_Construct2(u8* p0, s32 p1) {
    CSDLIB_RCPtrAbs_Construct(p0);
    *(void**)p0 = D_00850390;
    CsdmRCPtr_Assign(p0, p1);
    return p0;
}
/* CSDLIB_RCPtr_CSDLIB_CScene_Construct2 was func_00219C40 (address 0x00219C40); evidence: analysis/naming/names.csv */
