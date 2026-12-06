#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector {
public:
    f32 x, y, z;
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
extern "C" f32 func_001F93B0(const CVector* v);
extern "C" CVector func_001F93C0(const CVector* v);
extern "C" f32 func_001F9300(const CVector* a, const CVector* b);
extern "C" CVector func_0016F6E0(const CVector* v, f32 s);
extern "C" CVector func_000ED2F0(const CVector* a, const CVector* b);
extern "C" CVector func_00187430(char* self, const CVector* dir) {
    if (!(func_001F93B0((const CVector*)(self + 0x650)) <= 1e-4f)) {
        CVector n = func_001F93C0((const CVector*)(self + 0x650));
        f32 d = func_001F9300(dir, &n);
        return func_000ED2F0(dir, &func_0016F6E0(&n, (0.0f < d) ? 0.0f : d));
    }
    return *dir;
}
