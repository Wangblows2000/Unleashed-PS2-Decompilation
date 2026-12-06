#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
extern "C" CVector func_001F9D00(void*);
extern "C" void func_001F80F0(void*, void*);
class UnkVirt_00425690 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
 virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(int, int);
 virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); };
extern "C" void GimCommonFloor_vfunc02(UnkVirt_00425690* t) {
    t->v25();
    t->v27();
    t->v31();
    { CVector v = func_001F9D00((char*)t + 0xC0);
    func_001F80F0(t, &v); }
    t->v19(2, 0x65);
}
/* GimCommonFloor_vfunc02 was func_00425690 (address 0x00425690); evidence: analysis/naming/names.csv */
