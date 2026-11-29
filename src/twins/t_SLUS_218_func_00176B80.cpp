#include "common.h"
class UnkVirt_00176B80 { public: virtual void v0(); virtual int* v1(); };
extern "C" int func_00681890(int a, int b);
extern int D_007A6000[];
extern int D_007AE870[];
extern "C" int func_00176B80(UnkVirt_00176B80** pp) {
    bool ok = false;
    if (pp) {
        UnkVirt_00176B80* o = *pp;
        int* q = o ? o->v1() : D_007A6000;
        bool c = func_00681890(*q, *D_007AE870) == 0;
        if (c) ok = true;
    }
    return ok ? (int)*pp + 4 : 0;
}
