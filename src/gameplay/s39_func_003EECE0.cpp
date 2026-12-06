#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
class V { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(int, int); virtual void v20(); virtual void v21(int, int); };
extern "C" void func_003EEE80(V*);
extern "C" void func_003EEF40(V*);
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" void func_001F80F0(V*, const C_0084A2C0&);
extern "C" void GimCommonItemBox_vfunc02(V* s) {
    func_003EEE80(s);
    func_003EEF40(s);
    func_001F80F0(s, func_001F9D00((char*)s + 0xC0));
    s->v19(2, 0x7D0);
    s->v21(4, 0x7D0);
}
/* GimCommonItemBox_vfunc02 was func_003EECE0 (address 0x003EECE0); evidence: analysis/naming/names.csv */
