#include "common.h"
struct P { void* f; };
class Y { public: char pad[0xD4]; virtual void v0(); virtual void v1(); virtual void v2(); };
extern P** D_00872D68;
extern "C" void func_000F6200(void* a);
extern "C" void func_00528130(s32 a);
extern "C" void func_00525660(s32 a);
extern "C" void func_00525760(s32 a, s32 b);
extern "C" void func_00525A30(s32 a, void* p, s32 n, f32 f);
extern "C" void func_00525EC0();
extern "C" void func_000FCD60(Y* a) {
    P* p = *D_00872D68;
    void* x = p ? p->f : 0;
    if (x) func_000F6200(x);
    f32 q[12] = {0.0f, 0.0f, 0.0f, 512.0f, 0.0f, 0.0f, 0.0f, 448.0f, 0.0f, 512.0f, 448.0f, 0.0f};
    func_00528130(1);
    func_00525660(1);
    func_00525760(1, 1);
    func_00525A30(1, q, 4, -100.0f);
    func_00525EC0();
    func_00528130(2);
    a->v1();
}
