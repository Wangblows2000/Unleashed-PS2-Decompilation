#include "common.h"
extern "C" void CVectorSq_Destruct(void*, int);
struct O { char p; };
struct R { char b[8]; ~R() { CVectorSq_Destruct(this, -1); } };
typedef R (O::*PM)();
extern "C" void Sq_PushCVectorInstance(void* a, const R& r);
extern "C" int SqPlus_CallMethodReturningCVector_NoArgs(O* o, PM* pm, void* c) {
    PM f = *pm;
    Sq_PushCVectorInstance(c, (o->*f)());
    return 1;
}
/* SqPlus_CallMethodReturningCVector_NoArgs was func_0031B230 (address 0x0031B230); evidence: analysis/naming/names.csv */
