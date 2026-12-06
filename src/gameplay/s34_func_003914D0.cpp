#include "common.h"
class UnkVirt_003914D0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(s32 a); };
extern "C" UnkVirt_003914D0* func_00164070();
extern "C" s32 func_001DD5C0(void* a);
extern "C" void func_001DCE50(void* a, s32 b);
extern "C" void func_0016E2C0(void* a, s32 b);
extern "C" void CPlayerSpeedStateHangOnBase_Enter(void* a);
extern "C" void func_003914D0(void* t) {
    UnkVirt_003914D0* s = func_00164070();
    if (func_001DD5C0(s)) func_001DCE50(s, 0);
    func_0016E2C0(s, 0x1F);
    s->v36(6);
    CPlayerSpeedStateHangOnBase_Enter(t);
}
