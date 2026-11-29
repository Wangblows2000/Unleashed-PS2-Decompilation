#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
class UnkVirt_00241C40 {
public:
    virtual void v0(); virtual int v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(f32 f); virtual void v6(); virtual void v7(); virtual f32 v8(); virtual void v9();
    virtual f32 v10(u32 n);
};
extern "C" void* func_00168CE0(void* p);
extern "C" C_0084A2C0 func_00183720(void* p);
extern "C" C_0084A2C0 func_00241A60(void* self, UnkVirt_00241C40* o, C_0084A2C0* v);
extern "C" f32 func_0017F480(void* p);
extern "C" int func_00241C40(void* self, UnkVirt_00241C40* o) {
    void* s0 = func_00168CE0(self);
    C_0084A2C0 a = func_00183720(s0);
    C_0084A2C0 b = func_00241A60(self, o, &a);
    f32 k = func_0017F480(s0);
    o->v5(b.x * k);
    u32 n = o->v1();
    f32 f = o->v10(n >> 1);
    if (f <= o->v8()) return 1;
    return 0;
}
