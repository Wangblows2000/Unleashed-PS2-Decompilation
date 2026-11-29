#include "common.h"
extern "C" float fabsf(float);
extern "C" float func_00238390(int o);
extern "C" void func_002384D0(int o, float f);
extern "C" void func_002385B0(int o, float f, void* p, int z);
extern "C" float func_00238420(int o);
extern "C" void func_00447460(void* t, float f);
extern "C" float D_008702C4;
struct T { int o; char pad0[0x70]; float f74; char pad1[0x38]; float b0; float b4; char pad2[4]; float bc; };
extern "C" void func_00447210(T* t, void* p) {
    func_00238390(t->o);
    func_002384D0(t->o, t->b0);
    func_002385B0(t->o, 5.0f, p, 0);
    float v = func_00238420(t->o);
    t->b4 = v - t->b0;
    t->b0 = v;
    float d = t->f74 - t->b0;
    if (d > t->bc) {
        if (d > 0.0f) func_00447460(t, t->b4 - D_008702C4 * (fabsf(d) - t->bc));
        else if (d < 0.0f) func_00447460(t, t->b4 + D_008702C4 * (fabsf(d) - t->bc));
    } else {
        func_00447460(t, t->b4 + D_008702C4 * (t->bc - d));
    }
}
