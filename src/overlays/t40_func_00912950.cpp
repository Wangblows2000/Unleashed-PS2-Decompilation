#include "common.h"
class C_00866548 {
public:
    f32 x, y, z;
    C_00866548();
    C_00866548(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_00866548() {}
};
extern "C" void func_001F94C0(C_00866548* v);
inline C_00866548::C_00866548() { func_001F94C0(this); }
struct Hit {
    u8 hit;
    u8 pad[0xF];
    C_00866548 n;
    C_00866548 p;
    u8 tail[0x10];
    Hit() : hit(0), n(0.0f, 1.0f, 0.0f), p(0.0f, 0.0f, 0.0f) {}
};
struct S {
    u8 pad0[0x520];
    u8 m520[0xA70 - 0x520];
    void* pA70;
    u8 padA74[0x1090 - 0xA74];
    C_00866548 v1090;
    u8 pad10A0[0x10F0 - 0x10A0];
    C_00866548 v10F0;
    u8 pad1100[0x1154 - 0x1100];
    s32 f1154;
};
extern "C" f32 D_008709B4;
extern "C" C_00866548 func_008D0250(const void* a, const void* b);
extern "C" C_00866548 func_008D1D10(const C_00866548& a, const C_00866548& b);
extern "C" void func_00212DD0(void* o, C_00866548* v);
extern "C" void func_002119A0(void* o, C_00866548* v);
extern "C" f32 func_001EC4E0(f32 dt);
extern "C" void func_0020F470(void* o, f32 v);
extern "C" C_00866548 func_00212E20(void* o);
extern "C" void func_00361250(void* o, C_00866548* v);
extern "C" C_00866548 func_008D29C0(const C_00866548& v);
extern "C" void func_00211A00(void* o, Hit* h, const C_00866548& d, s32 n, f32 k);
extern "C" f32 func_001F96E0(C_00866548* a, C_00866548* b);
extern "C" void func_001F9A70(C_00866548* d, C_00866548* a, C_00866548* n);
extern "C" s32 func_00278A50(S* s);
extern "C" void func_001F94D0(C_00866548* v, f32 k);
extern "C" C_00866548 func_008D29B0(const C_00866548& a, f32 k);
extern "C" void func_001F92E0(C_00866548* a, const C_00866548& b);
extern "C" void func_00278B40(S* s, C_00866548* v);
extern "C" void func_00912950(S* s, f32 dt) {
    C_00866548 a;
    C_00866548 b;
    func_008D0250(&a, s->m520);
    C_00866548 d = func_008D1D10(s->v1090, s->v10F0);
    func_00212DD0(s->pA70, &a);
    func_002119A0(s->pA70, &d);
    func_0020F470(s->pA70, func_001EC4E0(dt));
    func_008D0250(&b, &func_00212E20(s->pA70));
    func_00361250(s->pA70, &s->v10F0);
    Hit hit;
    func_00211A00(s->pA70, &hit, func_008D29C0(C_00866548(0.0f, 1.0f, 0.0f)), 1, D_008709B4);
    if (hit.hit) {
        if (func_001F96E0(&hit.n, &s->v1090) < 0.0f) {
            func_001F9A70(&s->v1090, &s->v1090, &hit.n);
            if (func_00278A50(s)) {
                func_001F94D0(&s->v1090, 0.2f);
            }
            s->f1154 = 1;
            func_001F92E0(&b, func_008D29B0(s->v1090, D_008709B4));
        }
    } else {
        s->f1154 = 0;
    }
    func_00278B40(s, &b);
}
