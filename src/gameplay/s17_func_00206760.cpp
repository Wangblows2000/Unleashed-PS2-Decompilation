#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" int func_00170A40();
extern "C" f32 func_0017F480(int);
extern "C" void func_001873A0(int, f32, f32);
extern "C" C_0084A2C0 func_00183720(int);
extern "C" C_0084A2C0 func_0016FF70(C_0084A2C0*);
extern "C" C_0084A2C0 func_0016F6D0(f32, C_0084A2C0*);
extern "C" void func_001834F0(int, C_0084A2C0*, f32);
extern "C" void func_00206760() {
    int s = func_00170A40();
    func_001873A0(s, func_0017F480(s), 0.0f);
    C_0084A2C0 o3 = func_00183720(s);
    C_0084A2C0 o2 = func_0016FF70(&o3);
    C_0084A2C0 o1 = func_0016F6D0(10.0f, &o2);
    func_001834F0(s, &o1, func_0017F480(s));
}
