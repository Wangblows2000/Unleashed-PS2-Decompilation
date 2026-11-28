#include "common.h"
struct T { char b[0x40]; };
extern char D_007C2DE0[];
extern "C" f32 func_001F8800(void*);
extern "C" void func_00520C60(T*, void*);
extern "C" void func_001FA490(void*, void*);
extern "C" void func_001FA1B0(void* self, void* p) {
    T t;
    if (0.0f != func_001F8800(p)) func_00520C60(&t, p);
    else func_001FA490(&t, D_007C2DE0);
    func_001FA490(self, &t);
}
