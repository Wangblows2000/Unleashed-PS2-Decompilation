#include "common.h"
struct CD_00312490 { int p; CD_00312490(const CD_00312490& o) : p(o.p) {} ~CD_00312490(); };
struct T { s8 c; };
extern "C" int func_00316B90(T t, void* a, int i);
extern "C" void SqPlus_PushNewCQuaternionCopy(void* a, CD_00312490* r);
typedef CD_00312490 (*FP)(int, int, int);
extern "C" int func_00316AD0(FP fp, void* a, int i) {
    int r1 = func_00316B90(T(), a, i);
    int r2 = func_00316B90(T(), a, i + 1);
    int r3 = func_00316B90(T(), a, i + 2);
    CD_00312490 r = (*fp)(r1, r2, r3);
    SqPlus_PushNewCQuaternionCopy(a, &r);
    return 1;
}
