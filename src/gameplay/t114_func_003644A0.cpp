#include "common.h"
class C_0084A2C0;
extern "C" void func_001F9760(C_0084A2C0* d, const C_0084A2C0* s);
extern "C" void func_001F94C0(C_0084A2C0* d);
extern "C" void func_00517E30(C_0084A2C0* d, const f32* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(const f32* s) { func_00517E30(this, s); }
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0084A2C0(const C_0084A2C0& s) { func_001F9760(this, &s); }
    virtual ~C_0084A2C0() {}
};
struct M;
extern "C" void func_001FA490(M* d, const M* s);
struct M {
    f32 m[16];
    M(const M& s) { func_001FA490(this, &s); }
};
extern "C" {
extern char* D_00872F48;
extern const f32 D_007604A0[];
extern const f32 D_007604B0[];
extern const f32 D_007604C0[];
void* func_00164070(void*);
C_0084A2C0 func_001FA590(const M&, const C_0084A2C0&);
C_0084A2C0 func_000DB420(C_0084A2C0&, const C_0084A2C0&);
f32 func_000F6AF0(void*);
void func_0027F460(void*, C_0084A2C0, C_0084A2C0, C_0084A2C0, f32);
void func_00303660(void*, C_0084A2C0, C_0084A2C0, C_0084A2C0, f32);
}
extern "C" void func_003644A0(char* self) {
    void* o = func_00164070(self);
    M m(*(M*)(D_00872F48 + 0x120));
    C_0084A2C0 pos;
    if (*(s32*)(self + 0x5C) == 0) {
        func_000DB420(pos, func_001FA590(m, C_0084A2C0(D_007604A0)));
    } else {
        func_000DB420(pos, func_001FA590(m, C_0084A2C0(D_007604B0)));
    }
    C_0084A2C0 v = func_001FA590(m, C_0084A2C0(D_007604C0));
    func_0027F460(o, pos, C_0084A2C0(0.0f, 1.0f, 0.0f), v, func_000F6AF0(self));
    func_00303660(o, pos, C_0084A2C0(0.0f, 1.0f, 0.0f), v, func_000F6AF0(self));
}
