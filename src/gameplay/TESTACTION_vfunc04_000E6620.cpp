#include "common.h"
extern "C" int func_000E5CA0(void*);
extern "C" void* func_000E62E0(void*, int);
extern "C" void func_000F60E0(void*);
extern "C" void* func_000E66B0(void*);
extern "C" void func_000FCC00(void*);
class C { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); void* f4; };
extern "C" void TESTACTION_vfunc04(C* s) {
    if (func_000E5CA0(s)) {
        if (func_000E62E0(s->f4, 0)) func_000F60E0(func_000E62E0(s->f4, 0));
        if (func_000E66B0(s->f4)) func_000FCC00(func_000E66B0(s->f4));
        s->v18();
    }
}
/* TESTACTION_vfunc04 was func_000E6620 (address 0x000E6620); evidence: analysis/naming/names.csv */
