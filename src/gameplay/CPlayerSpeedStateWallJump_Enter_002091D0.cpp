#include "common.h"
extern "C" u8 D_007C45B0[];
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
class UnkVirt_002091D0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(void*); };
struct Str16 { char b[16]; };
extern "C" UnkVirt_002091D0* func_00164070();
extern "C" void func_0016E2C0(void*, s32);
extern "C" void func_00183660(void*);
extern "C" CVector func_00184270(void*);
extern "C" void func_001859B0(void*, void*);
extern "C" void func_000DCC90(void*, void*);
extern "C" void func_000D2760(void*, s32);
extern "C" void CPlayerSpeedStateWallJump_Enter() {
    UnkVirt_002091D0* s = func_00164070();
    Str16 l;
    func_0016E2C0(s, 0x40);
    func_00183660(s);
    { CVector v = func_00184270(s);
    func_001859B0(s, &v); }
    func_000DCC90(&l, D_007C45B0);
    s->v35(&l);
    func_000D2760(&l, -1);
}
/* CPlayerSpeedStateWallJump_Enter was func_002091D0 (address 0x002091D0); evidence: analysis/naming/names.csv */
