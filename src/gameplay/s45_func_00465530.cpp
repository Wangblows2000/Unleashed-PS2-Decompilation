#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
class UnkVirt_00465530 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(int a, int b);
};
extern "C" void func_00465620(void* p);
extern "C" void func_004656E0(void* p);
extern "C" void func_004658C0(void* p);
extern "C" C_0084A2C0 func_001F9D00(void* p);
extern "C" void func_001F80F0(void* p, const C_0084A2C0& v);
extern "C" void GimEvilDamagable_vfunc02(UnkVirt_00465530* s) {
    func_00465620(s);
    func_004656E0(s);
    func_004658C0(s);
    func_001F80F0(s, func_001F9D00((char*)s + 0xC0));
    s->v19(2, 0x7D0);
}
/* GimEvilDamagable_vfunc02 was func_00465530 (address 0x00465530); evidence: analysis/naming/names.csv */
