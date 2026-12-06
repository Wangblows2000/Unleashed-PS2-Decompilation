// CPathRigidBodyCollision_Construct (SLUS_218.46, 72 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_008506E0[];
extern "C" u8 D_0085071C[];
extern "C" void CRigidBody_Construct(void*);
extern "C" void func_0022A7D0(void*);
extern "C" u8* CPathRigidBodyCollision_Construct(u8* p0) {
    CRigidBody_Construct(p0);
    func_0022A7D0(p0 + 0xD0);
    *(void**)p0 = D_008506E0;
    *(void**)(p0 + 0xD0) = D_0085071C;
    return p0;
}
/* CPathRigidBodyCollision_Construct was func_0022CA80 (address 0x0022CA80); evidence: analysis/naming/names.csv */
