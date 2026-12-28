#include "common.h"
struct S4 { int v; int w; };
class UnkVirt_00201D30 {
public:
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6();
    virtual S4 v7(int a);
    virtual int v8(int a);   /* has the property; the original leaves the key in $a1 for it */
};
extern "C" int func_00201D30(UnkVirt_00201D30* o, int a, int* out) {
    if (o->v8(a)) {
        *out = o->v7(a).v;
        return 1;
    }
    *out = 0;
    return 0;
}
