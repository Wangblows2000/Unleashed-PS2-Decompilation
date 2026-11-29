#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V3;
struct Self {
    char pad0[0x70];
    f32 f70;
    f32 f74;
    u8 f78;
    char pad79[0x80 - 0x79];
    V3 f80;
};
extern "C" void* func_00170A40(Self* s);
extern "C" f32 func_0017F480(void* o);
extern "C" void func_001873A0(void* o, f32 a, f32 b);
extern "C" f32 func_00164080(Self* s);
extern "C" V3 func_00183250(void* o);
extern "C" void func_001832D0(void* o, const V3* v);
extern "C" V3 func_000DB420(const V3& a, const V3& b);
extern "C" V3 func_000ED2F0(const V3& a, const V3& b);
extern "C" V3 func_000ED300(const V3& a, const V3& b);
extern "C" V3 func_0016F6D0(f32 k, const V3& v);
extern "C" V3 func_0016F6F0(f32 k, const V3& v);
extern "C" void func_001733F0(Self* s);
extern "C" void func_001F5F80(Self* s) {
    void* o = func_00170A40(s);
    func_001873A0(o, func_0017F480(o), 0.0f);
    if (s->f78) {
        if (func_00164080(s) > s->f70) {
            V3 p = func_00183250(o);
            if (s->f74 > s->f70) {
                func_000DB420(p, s->f80);
            } else {
                V3 d = func_000ED2F0(p, s->f80);
                func_000DB420(p, func_000ED300(s->f80, func_0016F6F0(func_0017F480(o),
                    func_0016F6D0(s->f70 - s->f74, d))));
            }
            func_001832D0(o, &p);
        }
        s->f74 = func_00164080(s);
    }
    func_001733F0(s);
}
