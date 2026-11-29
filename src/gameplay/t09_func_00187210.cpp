#include "common.h"
extern "C" void func_001F94C0(void* p);
extern "C" void func_001F9760(void* d, const void* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
extern "C" void func_00238430(void* p, C_0084A2C0* v);
extern "C" C_0084A2C0 func_0016E680(char* self);
extern "C" f32 func_001F9300(const C_0084A2C0* a, const C_0084A2C0* b);
extern "C" void func_001F94D0(C_0084A2C0* v, f32 s);
extern "C" C_0084A2C0 func_00187210(char* self) {
    if (*(u8*)(self + 0x380)) {
        C_0084A2C0 v;
        func_00238430(*(void**)(self + 0x368), &v);
        bool b = func_001F9300(&v, &func_0016E680(self)) < 0.0f;
        if (b) func_001F94D0(&v, -1.0f);
        return v;
    }
    return func_0016E680(self);
}
