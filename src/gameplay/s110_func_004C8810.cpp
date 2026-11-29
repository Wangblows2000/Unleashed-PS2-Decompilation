#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    virtual ~C_0084A2C0() {}
};
extern "C" char* func_00164070();
extern "C" C_0084A2C0 func_0016DE60(void*);
extern "C" C_0084A2C0 func_000DB420(void*, void*);
extern "C" void func_001E0370(void*, void*);
extern "C" C_0084A2C0 func_000ED2F0(void*, void*);
extern "C" f32 func_0067B4B8(f32, f32);
extern "C" f32 func_001F93A0(void*);
extern "C" void func_0049F8F0(void*, f32, f32);
extern "C" void func_004C8810() {
    char* h = func_00164070();
    C_0084A2C0 a = func_0016DE60(h);
    func_000DB420(h + 0x1330, &a);
    C_0084A2C0 c;
    func_001E0370(h, &c);
    C_0084A2C0 d = func_000ED2F0(&a, &c);
    f32 r1 = func_0067B4B8(d.x, d.z);
    f32 y = -1.0f * d.y;
    d.y = 0.0f;
    f32 len = func_001F93A0(&d);
    f32 r2 = func_0067B4B8(y, len);
    func_0049F8F0(h, r1, r2);
}
