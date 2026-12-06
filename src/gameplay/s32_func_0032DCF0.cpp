#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
class UnkVirt_0032DCF0 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(s32 a, s32 b); char pad2[0x1B0 - 0x20]; s32 f; };
extern "C" void func_0032DDF0(void*);
extern "C" void func_0032DF00(void*);
extern "C" void func_0032E130(void*);
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" void func_001F80F0(void*, const C_0084A2C0&);
extern "C" void GimSonicJumpStand_vfunc02(UnkVirt_0032DCF0* self) {
    func_0032DDF0(self);
    func_0032DF00(self);
    func_0032E130(self);
    {
        C_0084A2C0 t = func_001F9D00((char*)self + 0xC0);
        func_001F80F0(self, t);
    }
    if (self->f == 0) self->v19(2, 0x7D0);
}
/* GimSonicJumpStand_vfunc02 was func_0032DCF0 (address 0x0032DCF0); evidence: analysis/naming/names.csv */
