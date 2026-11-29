#include "common.h"
class UnkVirt_003BCA00 { public: virtual void v0(); virtual int* v1(); };
extern "C" int func_00681890(int a, int b);
extern int D_007A6000[];
extern int D_007BE590[];
extern "C" int func_003BCA00(UnkVirt_003BCA00** pp) {
    bool ok = false;
    if (pp) {
        UnkVirt_003BCA00* o = *pp;
        int* q = o ? o->v1() : D_007A6000;
        bool c = func_00681890(*q, *D_007BE590) == 0;
        if (c) ok = true;
    }
    return ok ? (int)*pp + 4 : 0;
}
