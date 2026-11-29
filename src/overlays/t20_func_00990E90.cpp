#include "common.h"
struct C_0086F090 {
    f32 x, y, z;
    C_0086F090(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0086F090() {}
};
struct M { char b[0x40]; };
extern "C" char D_007C2DE0[];
extern "C" void func_00990CB0(void*, M*, C_0086F090*);
extern "C" C_0086F090 func_001F9D00(const M&);
extern "C" void func_0099BFC0(const C_0086F090&);
extern "C" s32 func_00680488();
extern "C" void func_001FA490(M*, const void*);
extern "C" void func_001F9FE0(M*, s32);
extern "C" void func_001F94E0(C_0086F090*, const M&);
extern "C" void func_0099BD40(s32, C_0086F090*);
extern "C" void func_00990E90(void* t) {
    M m;
    func_00990CB0(t, &m, 0);
    C_0086F090 p = func_001F9D00(m);
    func_0099BFC0(p);
    C_0086F090 d(0.0f, 20.0f + 50.0f * (4.656613e-10f * func_00680488()), 20.0f + 50.0f * (4.656613e-10f * func_00680488()));
    M r;
    func_001FA490(&r, D_007C2DE0);
    func_001F9FE0(&r, (s32)(182.04443359375f * (360.0f * (4.656613e-10f * func_00680488()))));
    func_001F94E0(&d, m);
    func_001F94E0(&d, r);
    func_0099BD40(1, &d);
}
