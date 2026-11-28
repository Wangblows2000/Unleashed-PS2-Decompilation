#include "common.h"
struct S25R { void* v; s32 x; s32 cnt; };
extern "C" void func_002862A0(S25R* r);
class UnkVirt_002865A0 { public: virtual void v0(); virtual S25R* v1(); S25R* ref; };
extern "C" void func_002865A0(UnkVirt_002865A0* t, void* p) {
    if (t->ref) {
        if (t->ref->v == p) return;
        func_002862A0(t->ref);
        t->ref = 0;
    }
    if (p) {
        t->ref = t->v1();
        t->ref->v = p;
        t->ref->cnt++;
    }
}
