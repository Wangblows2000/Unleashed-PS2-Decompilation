#include "common.h"
extern "C" void* func_00170A40(void*);
extern "C" int func_0016E260(void*);
extern "C" f32 func_001640A0(void*);
extern "C" void func_001873A0(void*, f32, f32);
extern "C" void func_001733F0(void*);
extern "C" f32 D_00870108;
extern "C" void func_004CB660(void* s) {
    void* o = func_00170A40(s);
    if (func_0016E260(o)) {
        func_001873A0(o, func_001640A0(s), D_00870108);
        func_001733F0(s);
    }
}
