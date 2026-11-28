#include "common.h"
extern "C" void* func_00164070();
extern "C" u8 D_007C2DD0[];
extern "C" void func_00176D90(void*);
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_00183250(void*);
extern "C" f32 func_0017F480(void*);
extern "C" void func_001F9840(void*, void*, f32, f32);
extern "C" void func_001832D0(void*, void*);
extern "C" void func_0020AB70(void* a) {
    void* s = func_00164070();
    func_00176D90(a);
    C_0084A2C0 v = func_00183250(s);
    f32 f = func_0017F480(s);
    func_001F9840(&v, D_007C2DD0, 16.5f, f);
    func_001832D0(s, &v);
}
