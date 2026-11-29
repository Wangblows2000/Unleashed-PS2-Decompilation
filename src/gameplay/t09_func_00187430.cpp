#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
extern "C" f32 func_001F93B0(const C_0084A2C0* v);
extern "C" C_0084A2C0 func_001F93C0(const C_0084A2C0* v);
extern "C" f32 func_001F9300(const C_0084A2C0* a, const C_0084A2C0* b);
extern "C" C_0084A2C0 func_0016F6E0(const C_0084A2C0* v, f32 s);
extern "C" C_0084A2C0 func_000ED2F0(const C_0084A2C0* a, const C_0084A2C0* b);
extern "C" C_0084A2C0 func_00187430(char* self, const C_0084A2C0* dir) {
    if (!(func_001F93B0((const C_0084A2C0*)(self + 0x650)) <= 1e-4f)) {
        C_0084A2C0 n = func_001F93C0((const C_0084A2C0*)(self + 0x650));
        f32 d = func_001F9300(dir, &n);
        return func_000ED2F0(dir, &func_0016F6E0(&n, (0.0f < d) ? 0.0f : d));
    }
    return *dir;
}
