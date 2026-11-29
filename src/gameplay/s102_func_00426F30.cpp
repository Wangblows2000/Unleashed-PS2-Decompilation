#include "common.h"
extern "C" int func_00688688(f32 a);
extern "C" int func_0067A730(int a);
extern "C" int func_00539600(int a, int b);
extern "C" int func_00688AB0(int a, int b);
extern "C" f32 func_00689188(int a);
struct T { char pad[0x1A0]; f32 a; char pad2[0x7C]; f32 b; f32 c; };
extern "C" void func_00426F30(T* t, f32 d) {
    f32 z = 0.0f;
    if (t->a != z) {
        t->b += d;
        int s = func_0067A730(func_00688688(t->a));
        if (func_00539600(func_00688688(t->b), s)) {
            s = func_0067A730(func_00688688(t->a));
            t->b = func_00689188(func_00688AB0(func_00688688(t->b), s));
        }
        t->c = 360.0f / t->a * t->b;
    }
}
