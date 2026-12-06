#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
class UnkVirt_004618F0 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(s32 a, s32 b);
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); };
extern "C" CVector func_001F9D00(void*);
extern "C" void func_001F80F0(void*, const CVector&);
extern "C" void GimSonicDamagable_vfunc02(UnkVirt_004618F0* self) {
    self->v25();
    self->v27();
    self->v29();
    func_001F80F0(self, func_001F9D00((char*)self + 0xC0));
    self->v19(2, 0x7D0);
}
/* GimSonicDamagable_vfunc02 was func_004618F0 (address 0x004618F0); evidence: analysis/naming/names.csv */
