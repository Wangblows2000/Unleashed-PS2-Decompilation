#include "common.h"
struct F { f32 v; f32 w; };
struct O { char pad[0xD4]; u8 f; };
extern "C" void func_001C4F40(void* a);
extern "C" void* func_0016B850(void* a);
extern "C" u32 func_001DB1A0(void* a);
extern "C" s32 func_00100740(void* a, s32 b);
extern "C" void func_0049CCA0(void* a);
extern "C" void func_0049CD20(void* a);
extern "C" void func_0049ECB0(void* a, f32 f);
extern s32 D_00872680, D_00872684;
struct Q { char pad[0x170]; O* p; };
extern "C" void func_0049AAF0(Q* self, F f) {
    func_001C4F40(self);
    O* o = self->p;
    void* r = func_0016B850(self);
    if (func_001DB1A0(o) <= 10 && o->f != 0) {
        if (func_00100740(r, D_00872680) != 0 && func_00100740(r, D_00872684) != 0)
            func_0049CCA0(o);
    } else {
        func_0049CD20(o);
    }
    func_0049ECB0(o, f.v);
}
