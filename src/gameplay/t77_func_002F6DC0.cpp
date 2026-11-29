#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    virtual ~C_0084A2C0() {}
};
extern "C" const C_0084A2C0 D_007C2DD0;
extern "C" char* func_00164070();
extern "C" f32 func_00184230(char*);
extern "C" f32 func_001E3400(char*);
extern "C" f32 func_001646F0(void*);
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0*, const C_0084A2C0&);
extern "C" C_0084A2C0 func_0016E680(char*);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0&, f32);
extern "C" void func_0016E840(char*, const C_0084A2C0&);
extern "C" void func_002F6DC0(void* self) {
    char* h = func_00164070();
    C_0084A2C0 v;
    f32 a = func_00184230(h);
    if (a > func_001E3400(h)) {
        func_000DB420(&v, D_007C2DD0);
    } else {
        func_000DB420(&v, func_0016E680(h));
    }
    func_0016E840(h, func_0016F6D0(v, func_001646F0(self)));
}
