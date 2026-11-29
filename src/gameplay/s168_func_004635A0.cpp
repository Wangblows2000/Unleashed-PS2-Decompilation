#include "common.h"
struct S { char pad[0x50]; char* f50; };
extern "C" int func_00216E60(void* p);
extern "C" f32 func_0067B168();
extern "C" void func_002184A0(void* p, f32 lo, f32 hi, f32 v);
extern "C" void func_004635A0(S* s) {
    if (func_00216E60(s->f50 + 0x38)) {
        func_002184A0(s->f50 + 0x38, 1.17549435e-38f, 3.40282347e+38f, func_0067B168());
    }
}
