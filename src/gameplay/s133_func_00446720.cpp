#include "common.h"
extern "C" float fabsf(float);
extern "C" float func_00238390(int o);
extern "C" void func_002384D0(int o, float f);
extern "C" void func_002385B0(int o, float f, void* p, int z);
extern "C" float func_00238420(int o);
struct T { int o; char pad0[0x8C]; char b90[0x10]; float a0; float a4; char pad1[0x44]; int ec; };
extern "C" void func_00446720(T* t) {
    float dt = func_00238390(t->o);
    func_002384D0(t->o, t->a0);
    func_002385B0(t->o, 5.0f, t->b90, 0);
    float v = func_00238420(t->o);
    if (v != 0.0f) {
        if (t->a0 != dt) t->a4 = v - t->a0;
    }
    if (t->ec) {
        if (!(fabsf(t->a4) <= dt / 2.0f)) {
            if (v > t->a0) t->a4 = t->a4 - dt;
            else t->a4 = t->a4 + dt;
        }
    }
    t->a0 = v;
    if (t->ec) {
        float a = t->a0;
        if (a >= dt) t->a0 = a - dt;
        else if (a <= 0.0f) t->a0 = a + dt;
    } else {
        float a = t->a0;
        if (a >= dt) t->a0 = dt;
        else if (a <= 0.0f) t->a0 = 0.0f;
    }
}
