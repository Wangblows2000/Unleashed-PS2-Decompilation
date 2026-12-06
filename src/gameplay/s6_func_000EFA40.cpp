#include "common.h"
extern "C" int func_000E8910(void*);
extern "C" void func_000EFB60(void*);
extern "C" void func_000EFBB0(void*);
class C { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); };
extern "C" void MActionSonic_vfunc04(C* s) {
    if (func_000E8910(s)) {
        s->v18();
        func_000EFB60(s);
        s->v19();
        func_000EFBB0(s);
        s->v20();
        s->v21();
    }
}
/* MActionSonic_vfunc04 was func_000EFA40 (address 0x000EFA40); evidence: analysis/naming/names.csv */
