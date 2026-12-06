#include "common.h"
extern "C" void* func_000D6BD0(int);
extern "C" void CMessageActor_Construct(void*);
extern "C" char D_0084F090[];
struct S { char p[0x1C]; char* o; };
extern "C" void func_001ED170(S*, void*);
extern "C" void CSystemActor_CreateForOwner(S* s) {
    char* o;
    void* r = func_000D6BD0(0x30);
    o = (char*)r;
    if (r) {
        CMessageActor_Construct(o);
        *(void**)(o + 0x28) = D_0084F090;
        *(S**)(o + 0x2C) = s;
    }
    s->o = o;
    func_001ED170(s, o);
}
/* CSystemActor_CreateForOwner was func_001ECFE0 (address 0x001ECFE0); evidence: analysis/naming/names.csv */
