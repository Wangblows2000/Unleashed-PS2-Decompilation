#include "common.h"
extern "C" void func_001F94C0(void* p);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0084A2C0(const C_0084A2C0& o);
    virtual ~C_0084A2C0() {}
};
struct M { char b[0x40]; };
extern "C" void func_001FA490(M* d, const M* s);
struct MM : M { MM(const M& o) { func_001FA490(this, &o); } };
struct S { char pad[0xC0]; M mC0; char p100[0x1A0 - 0x100]; u32 n1A0; char p1A4[8]; char o1AC[0x20C - 0x1AC]; void* p20C; char o210[0x258 - 0x210]; void* p258; };
extern "C" s32 func_001099E0(S* s, s32 k);
extern "C" f32 func_003C60C0(S* s);
extern "C" C_0084A2C0 func_001DA790(const M* m, const C_0084A2C0& v);
extern "C" C_0084A2C0 func_000DB420(void* out, const C_0084A2C0& src);
extern "C" void func_001F9D70(M* m, const C_0084A2C0* v);
extern "C" void func_000D9530(void* p);
extern "C" void func_000D9DD0(M* m, void* p, u32 a, s32 b);
extern "C" void func_003C4B30(S* s) {
    if (!func_001099E0(s, 1)) return;
    MM m(s->mC0);
    C_0084A2C0 p;
    f32 step = func_003C60C0(s);
    f32 end;
    f32 x = -(0.5f * (step * (f32)s->n1A0));
    f32 h = 0.5f * step;
    end = -x;
    for (; x < end; x += step) {
        func_000DB420(&p, func_001DA790(&s->mC0, C_0084A2C0(x + h, 0.0f, 0.0f)));
        func_001F9D70(&m, &p);
        if (func_001099E0(s, 2)) {
            func_000D9530(s->o210);
            func_000D9DD0(&m, s->o1AC, 0x80000000, 0);
        }
        if (func_001099E0(s, 4) && s->p20C) {
            func_000D9530(s->p258);
            func_000D9DD0(&m, s->p20C, 0x80000000, 0);
        }
    }
}
