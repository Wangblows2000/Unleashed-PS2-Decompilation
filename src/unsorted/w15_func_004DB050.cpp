// CSonicStateHomingAttackDG_vfunc06 (SLUS_218.46, 128 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u32 D_008731CC;
extern "C" u8* func_00164070(s32);
extern "C" void func_002D6320(void*, s32);
extern "C" void func_001871F0(void*);
extern "C" void func_00188E80(void*, s32);
extern "C" void func_001856E0(void*, s32);
extern "C" s32 func_001E80D0(void*);
struct W15V004DB050_6 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(s32, f32); };
extern "C" s32 CSonicStateHomingAttackDG_vfunc06(s32 p0) {
    u8* r0 = func_00164070(p0);
    func_002D6320(r0 + 0x3FC, 5);
    func_002D6320(r0 + 0x3FC, 0x10);
    func_001871F0(r0);
    func_00188E80(r0, D_008731CC);
    func_001856E0(r0, 0x19);
    ((W15V004DB050_6*)r0)->v37(2, 0.5f);
    s32 r7 = func_001E80D0(r0);
    return r7;
}
/* CSonicStateHomingAttackDG_vfunc06 was func_004DB050 (address 0x004DB050); evidence: analysis/naming/names.csv */
