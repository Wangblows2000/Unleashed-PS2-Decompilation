// EnmEggFighterMissile_CStateAttack_vfunc04_ENM_DAY (PS2ROOT/BIN/ENM_DAY.BIN, 108 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8* func_00164070(void*);
struct W15V00934560_1 { u8 pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(s32, s32, s32, f32); };
struct W15V00934560_2 { u8 pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); };
extern "C" void EnmEggFighterMissile_CStateAttack_vfunc04_ENM_DAY(u8* p0) {
    u8* r0 = func_00164070(p0);
    ((W15V00934560_1*)r0)->v26(6, 0, 0, 0.2f);
    ((W15V00934560_2*)r0)->v30();
    *(u32*)(p0 + 0x5C) = 0;
    *(u32*)(p0 + 0x60) = 0;
    *(u32*)(r0 + 0xA90) = 0;
}
