#include "common.h"
struct B { char b[16]; };
extern "C" void func_00517580(void* o, void* a, void* b, f32 t);
extern "C" void func_005176C0(void* o, void* p1, void* p2, void* p3, void* p4, f32 t) {
    B x;
    B y;
    func_00517580(&x, p1, p4, t);
    func_00517580(&y, p2, p3, t);
    func_00517580(o, &x, &y, 2.0f * t * (1.0f - t));
}
