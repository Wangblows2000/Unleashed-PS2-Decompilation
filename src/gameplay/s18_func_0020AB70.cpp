#include "common.h"
extern "C" void* func_00164070();
extern "C" u8 D_007C2DD0[];
extern "C" void func_00176D90(void*);
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_00183250(void*);
extern "C" f32 func_0017F480(void*);
extern "C" void func_001F9840(void*, void*, f32, f32);
extern "C" void func_001832D0(void*, void*);
extern "C" void func_0020AB70(void* a) {
    void* s = func_00164070();
    func_00176D90(a);
    CVector v = func_00183250(s);
    f32 f = func_0017F480(s);
    func_001F9840(&v, D_007C2DD0, 16.5f, f);
    func_001832D0(s, &v);
}
