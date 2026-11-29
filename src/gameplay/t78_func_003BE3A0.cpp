#include "common.h"
class C_0084A2C0;
extern "C" void func_001F9760(C_0084A2C0* d, const C_0084A2C0* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
struct M_003BE3A0;
extern "C" void func_001FA1B0(M_003BE3A0* d, const M_003BE3A0* s);
struct M_003BE3A0 { char b[0x40]; M_003BE3A0(const M_003BE3A0& o) { func_001FA1B0(this, &o); } };
extern "C" void* func_00170A40(void* self);
extern "C" C_0084A2C0 func_00190210(void* p);
extern "C" M_003BE3A0* func_00184120(void* p);
extern "C" void func_001FA0E0(M_003BE3A0* m);
extern "C" C_0084A2C0 func_001F93C0(const C_0084A2C0* v);
extern "C" C_0084A2C0 func_001FA620(const M_003BE3A0& m, const C_0084A2C0& v);
extern "C" f32 func_0067AFC8(f32 t);
extern "C" f32 func_001F9300(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" int func_003BE3A0(void* self, const C_0084A2C0* src, f32 t) {
    void* p = func_00170A40(self);
    C_0084A2C0 a = *src;
    C_0084A2C0 b = func_00190210(p);
    M_003BE3A0 m = *func_00184120(p);
    func_001FA0E0(&m);
    C_0084A2C0 c = func_001FA620(m, func_001F93C0(src));
    f32 k = func_0067AFC8(t);
    if (func_001F9300(b, c) < k) return 0;
    return 1;
}
