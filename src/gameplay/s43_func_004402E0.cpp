#include "common.h"
class UnkVirt_004402E0 { public: virtual void v0(); virtual int v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual f32 v8(); virtual void v9(); virtual f32 v10(unsigned); virtual void v11(); };
extern "C" void func_00170A40();
extern "C" int func_004402E0(int a, UnkVirt_004402E0* o) {
    func_00170A40();
    unsigned h = (unsigned)o->v1() >> 1;
    f32 x = o->v8();
    f32 y = o->v10(h);
    if (x < 0.0f || y <= x) return 1;
    return 0;
}
