#include "common.h"
struct CD_00312490 { int p; CD_00312490(const CD_00312490& o) : p(o.p) {} ~CD_00312490(); };
struct T { s8 c; };
extern "C" int func_00316A90(T t, void* a, int i);
extern "C" f32 func_001F4520(T t, void* a, int i);
extern "C" void SqPlus_PushNewCQuaternionCopy(void* a, CD_00312490* r);
typedef CD_00312490 (*FP)(int, int, f32);
extern "C" int func_003168A0(FP fp, void* a, int i) {
    int r1 = func_00316A90(T(), a, i);
    int r2 = func_00316A90(T(), a, i + 1);
    f32 r3 = func_001F4520(T(), a, i + 2);
    CD_00312490 r = (*fp)(r1, r2, r3);
    SqPlus_PushNewCQuaternionCopy(a, &r);
    return 1;
}
