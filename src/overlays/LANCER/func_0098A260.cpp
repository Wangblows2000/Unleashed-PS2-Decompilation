#include "common.h"
struct P { s32 a; s32 b; };
struct T;
extern "C" void func_009885E0(T* s, s32 b, s32 a);
extern "C" s32 func_0098A260(T* s, P p) {
    func_009885E0(s, p.b, p.a);
    return 1;
}
