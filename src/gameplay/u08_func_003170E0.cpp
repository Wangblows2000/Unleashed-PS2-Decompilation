#include "common.h"
extern "C" void func_00312490(void*, int);
struct O { char p; };
struct R { char b[4]; ~R() { func_00312490(this, -1); } };
struct Tag { s8 v; };
typedef R (O::*PM)(s32);
extern "C" s32 func_00316A90(Tag t, void* a, void* b);
static inline s32 call(void* c, void* d) { Tag t = {0}; return func_00316A90(t, c, d); }
extern "C" void SqPlus_PushNewCQuaternionCopy(void* a, const R& r);
extern "C" int func_003170E0(O* o, PM* pm, void* c, void* d) {
    PM f = *pm;
    SqPlus_PushNewCQuaternionCopy(c, (o->*f)(call(c, d)));
    return 1;
}
