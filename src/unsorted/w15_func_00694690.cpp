// CPlayerSpeedStateReactionAttack_vfunc06 (SLUS_218.46, 168 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_008731D0;
extern "C" u8* func_00164070(void*);
extern "C" void func_00185C20(void*);
extern "C" void func_001856D0(void*, s32);
extern "C" void func_001856E0(void*, s32);
extern "C" void func_00189070(void*, void*);
extern "C" void func_00188E80(void*, s32);
extern "C" void func_002D6320(void*, s32);
struct W15V00694690_9 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(s32, f32); };
extern "C" void CPlayerSpeedStateReactionAttack_vfunc06(u8* p0) {
    u8* r0 = func_00164070(p0);
    func_00185C20(r0);
    func_001856D0(r0, 0x1A);
    func_001856E0(r0, 1);
    func_001856E0(r0, 2);
    func_001856D0(r0, 4);
    func_00189070(r0, p0 + 0xA0);
    func_00188E80(r0, D_008731D0);
    func_002D6320(r0 + 0x3FC, 0x10);
    ((W15V00694690_9*)r0)->v37(4, 0.5f);
}
/* CPlayerSpeedStateReactionAttack_vfunc06 was func_00694690 (address 0x00694690); evidence: analysis/naming/names.csv */
