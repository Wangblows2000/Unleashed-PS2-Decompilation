#include "common.h"
extern "C" void func_001F94C0(void* p);
extern "C" void func_001F9760(void* d, const void* s);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
extern "C" void func_00238430(void* p, CVector* v);
extern "C" CVector func_0016E680(char* self);
extern "C" f32 func_001F9300(const CVector* a, const CVector* b);
extern "C" void func_001F94D0(CVector* v, f32 s);
extern "C" CVector func_00187210(char* self) {
    if (*(u8*)(self + 0x380)) {
        CVector v;
        func_00238430(*(void**)(self + 0x368), &v);
        bool b = func_001F9300(&v, &func_0016E680(self)) < 0.0f;
        if (b) func_001F94D0(&v, -1.0f);
        return v;
    }
    return func_0016E680(self);
}
