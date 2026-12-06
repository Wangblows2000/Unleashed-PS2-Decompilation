#include "common.h"
struct S25R { void* v; s32 x; s32 cnt; };
struct S25H { void* vp; S25R* ref; };
extern "C" void func_002862A0(S25R* r);
extern "C" void CsdmRCPtr_Assign(S25H* t, S25H* o) {
    if (t->ref) {
        if (o->ref && t->ref->v == o->ref->v) return;
        func_002862A0(t->ref);
        t->ref = 0;
    }
    if (o->ref) {
        t->ref = o->ref;
        t->ref->cnt++;
    }
}
/* CsdmRCPtr_Assign was func_00286620 (address 0x00286620); evidence: analysis/naming/names.csv */
