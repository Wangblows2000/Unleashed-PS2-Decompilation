#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" f32 fabsf(f32);
extern "C" void* func_00170A40();
extern "C" void func_001F94C0(C_0084A2C0*);
extern "C" void func_001699C0(void*, C_0084A2C0*);
extern "C" C_0084A2C0 func_0016E610(void*);
extern "C" f32 func_001F9300(C_0084A2C0*, C_0084A2C0*);
extern "C" void func_00178640(void*, s32);
extern "C" void func_00173A10(void* self, f32 thr) {
    void* p = func_00170A40();
    C_0084A2C0 v;
    func_001F94C0(&v);
    func_001699C0(self, &v);
    f32 f;
    {
        C_0084A2C0 u = func_0016E610(p);
        f = func_001F9300(&u, &v);
    }
    if (fabsf(f) > thr) {
        if (f > 0.0f) func_00178640((char*)p + 0x120, 0xB);
        else func_00178640((char*)p + 0x120, 0xC);
    }
}
