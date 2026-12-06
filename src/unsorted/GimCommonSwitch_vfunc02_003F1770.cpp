// GimCommonSwitch_vfunc02 (SLUS_218.46, 84 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_003F1880(void*);
extern "C" void func_003F19F0(void*);
struct W15V003F1770_2 { u8 pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); };
struct W15V003F1770_3 { u8 pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(s32, s32); };
extern "C" void GimCommonSwitch_vfunc02(u8* p0) {
    func_003F1880(p0);
    func_003F19F0(p0);
    ((W15V003F1770_2*)p0)->v25();
    ((W15V003F1770_3*)p0)->v19(2, 0x7D0);
}
/* GimCommonSwitch_vfunc02 was func_003F1770 (address 0x003F1770); evidence: analysis/naming/names.csv */
