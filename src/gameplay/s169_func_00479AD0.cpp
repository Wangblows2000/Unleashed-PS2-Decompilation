#include "common.h"
struct S { char pad[0x198]; void* p198; };
extern "C" void func_00341F00(void*, int, int, f32, f32, int, int, int, f32, f32);
extern "C" void func_00479AD0(S* s, int a, int b, f32* v) {
    func_00341F00(s->p198, a, b, v[0], v[1], -1, 0, 0, 0.0f, 0.0f);
}
