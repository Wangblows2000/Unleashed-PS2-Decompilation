#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
struct M2BFBE0 { f32 m[16]; M2BFBE0(const M2BFBE0& o); };
extern "C" char D_00880F30[];
extern "C" C_0084A2C0 func_000DB420(void* a, const C_0084A2C0& b);
extern "C" M2BFBE0 func_001F8A30(void* a);
extern "C" C_0084A2C0 func_001DA790(const M2BFBE0& m, void* d);
extern "C" void func_001F92E0(void* a, const C_0084A2C0& v);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0& v, f32 f);
extern "C" void func_002BFBE0(void* self, const C_0084A2C0& b, void* c, void* d) {
    func_000DB420(d, b);
    M2BFBE0 m = func_001F8A30(c);
    C_0084A2C0 v = func_001DA790(m, D_00880F30);
    func_001F92E0(d, C_0084A2C0(0.0f, 0.15f, 0.0f));
    func_001F92E0(d, func_0016F6D0(v, 0.2f));
}
