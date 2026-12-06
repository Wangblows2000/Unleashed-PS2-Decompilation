#include "common.h"
struct CD_CVectorSq { char pad[0xC]; CD_CVectorSq(const CD_CVectorSq& o); ~CD_CVectorSq(); };
struct T { s8 c; };
extern "C" int func_00316B90(T t, void* a, int i);
extern "C" f32 func_001F4520(T t, void* a, int i);
extern "C" void Sq_PushCVectorInstance(void* a, CD_CVectorSq* r);
typedef CD_CVectorSq (*FP)(int, int, f32);
extern "C" int func_0031AD80(FP fp, void* a, int i) {
    int r1 = func_00316B90(T(), a, i);
    int r2 = func_00316B90(T(), a, i + 1);
    f32 r3 = func_001F4520(T(), a, i + 2);
    CD_CVectorSq r = (*fp)(r1, r2, r3);
    Sq_PushCVectorInstance(a, &r);
    return 1;
}
