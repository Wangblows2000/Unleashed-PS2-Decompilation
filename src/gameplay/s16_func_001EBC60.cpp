#include "common.h"
class UnkVirt_001EBC60 { public: virtual void v0(); virtual int* v1(); };
extern "C" int func_00681890(int a, int b);
extern int D_007A6000[];
extern int D_007B1EC8[];
extern "C" int func_001EBC60(UnkVirt_001EBC60** pp) {
    bool ok = false;
    if (pp) {
        UnkVirt_001EBC60* o = *pp;
        int* q = o ? o->v1() : D_007A6000;
        bool c = func_00681890(*q, *D_007B1EC8) == 0;
        if (c) ok = true;
    }
    return ok ? (int)*pp + 4 : 0;
}
