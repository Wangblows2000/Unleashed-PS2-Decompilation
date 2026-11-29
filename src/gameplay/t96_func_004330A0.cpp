#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
struct Q { f32 v[4]; };
struct M { f32 m[16]; };
extern "C" f32 D_00870060;
extern "C" Q func_00516E40(void*);
extern "C" void func_001FA1B0(M*, const Q&);
extern "C" M func_001FA270(f32);
extern "C" V func_001DA790(const void*, const V&);
extern "C" V func_001F7E60();
extern "C" V func_0016F6D0(const V&, f32);
extern "C" V func_0016F6E0(const V&, f32);
extern "C" V func_000ED300(const V&, const V&);
extern "C" V func_000DB420(void*, const V&);
extern "C" void func_004330A0(char* s, const V* p) {
    M a;
    func_001FA1B0(&a, func_00516E40(s + 0x184));
    V b = func_001DA790(&func_001FA270(D_00870060 * *(f32*)(s + 0x1A4)), V(0.0f, 0.0f, *(f32*)(s + 0x1A0)));
    V c = func_001DA790(&a, b);
    V d = func_001F7E60();
    f32 t = -(c.y / d.y);
    V j = func_000ED300(func_0016F6D0(c, t), func_0016F6D0(func_0016F6D0(func_0016F6E0(d, 0.5f), t), t));
    func_000DB420(s + 0x250, func_000ED300(*p, j));
}
