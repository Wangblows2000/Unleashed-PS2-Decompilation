#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0();
    virtual ~C_0084A2C0() {}
};
extern "C" void func_001F94C0(C_0084A2C0* v);
inline C_0084A2C0::C_0084A2C0() { func_001F94C0(this); }
struct Self { s32 x0; void* x4; };
extern "C" f32 func_00238420(void* h);
extern "C" f32 func_00238390(void* h);
extern "C" void func_002384E0(void* h, C_0084A2C0* v, void* c, void* d, f32 t);
extern "C" void func_002383A0(void* h, C_0084A2C0& out, void* c, void* d);
extern "C" C_0084A2C0 func_0016F6D0(void* d, f32 t);
extern "C" C_0084A2C0 func_000ED300(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0& d, const C_0084A2C0& s);
extern "C" C_0084A2C0 func_001F9310(void* c, void* d);
extern "C" void func_0022DBD0(Self* s, C_0084A2C0& out, void* b, C_0084A2C0* w);
extern "C" s32 func_0022D810(Self* self, void* b, C_0084A2C0& out, void* c, void* d) {
    f32 t = func_00238420(self->x4);
    if (t < 0.0f || t > func_00238390(self->x4)) {
        C_0084A2C0 v;
        if (t <= 0.0f) {
            func_002384E0(self->x4, &v, c, d, 0.0f);
            func_000DB420(out, func_000ED300(v, func_0016F6D0(d, t)));
        } else {
            void* h = self->x4;
            func_002384E0(h, &v, c, d, func_00238390(h));
            func_000DB420(out, func_000ED300(v, func_0016F6D0(d, t - func_00238390(self->x4))));
        }
    } else {
        func_002383A0(self->x4, out, c, d);
    }
    C_0084A2C0 w = func_001F9310(c, d);
    func_0022DBD0(self, out, b, &w);
    return 1;
}
