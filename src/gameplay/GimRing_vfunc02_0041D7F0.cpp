#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
class UnkVirt_0041D7F0 { public: virtual void v0(); };
extern "C" CVector func_001F9D00(void* s);
extern "C" void func_001F80F0(void* a, const CVector& b);
class Obj { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(int a, int b); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); };
extern "C" void GimRing_vfunc02(Obj* o) {
    o->v25();
    o->v27();
    func_001F80F0(o, func_001F9D00((char*)o + 0xC0));
    o->v19(2, 0x2EDF);
}
/* GimRing_vfunc02 was func_0041D7F0 (address 0x0041D7F0); evidence: analysis/naming/names.csv */
