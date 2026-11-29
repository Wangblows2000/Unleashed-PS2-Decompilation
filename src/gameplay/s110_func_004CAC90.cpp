#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" char D_007C2DD0[];
extern "C" char* func_00170A40();
extern "C" void func_0016E840(void*, void*);
extern "C" f32 func_0017F480(void*);
extern "C" void func_001873A0(void*, f32, f32);
extern "C" C_0084A2C0 func_00183720(void*);
extern "C" C_0084A2C0 func_0016FF70(const C_0084A2C0&);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0&, f32);
extern "C" void func_001834F0(void*, const C_0084A2C0&, f32);
extern "C" void func_001733F0(void*);
extern "C" void func_004CAC90(void* self) {
    char* s = func_00170A40();
    func_0016E840(s, D_007C2DD0);
    func_001873A0(s, func_0017F480(s), 0.0f);
    {
    C_0084A2C0 a = func_00183720(s);
    C_0084A2C0 b = func_0016FF70(a);
    C_0084A2C0 c = func_0016F6D0(b, 10.0f);
    func_001834F0(s, c, func_0017F480(s));
    }
    func_001733F0(self);
}
