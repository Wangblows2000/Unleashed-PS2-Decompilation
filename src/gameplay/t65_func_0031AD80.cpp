#include "common.h"
struct CD_003171F0 { char pad[0xC]; CD_003171F0(const CD_003171F0& o); ~CD_003171F0(); };
struct T { s8 c; };
extern "C" int func_00316B90(T t, void* a, int i);
extern "C" f32 func_001F4520(T t, void* a, int i);
extern "C" void func_0031AE40(void* a, CD_003171F0* r);
typedef CD_003171F0 (*FP)(int, int, f32);
extern "C" int func_0031AD80(FP fp, void* a, int i) {
    int r1 = func_00316B90(T(), a, i);
    int r2 = func_00316B90(T(), a, i + 1);
    f32 r3 = func_001F4520(T(), a, i + 2);
    CD_003171F0 r = (*fp)(r1, r2, r3);
    func_0031AE40(a, &r);
    return 1;
}
