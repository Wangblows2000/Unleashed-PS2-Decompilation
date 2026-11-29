#include "common.h"
extern "C" void func_001F94C0(void* p);
extern "C" void func_001F9760(void* d, const void* s);
class C_008621F8 {
public:
    f32 x, y, z;
    C_008621F8() { func_001F94C0(this); }
    C_008621F8(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_008621F8(const C_008621F8& o) { func_001F9760(this, &o); }
    virtual ~C_008621F8() {}
};
struct R_0091A250 {
    u8 hit;
    u8 pad1[0xF];
    C_008621F8 n;
    C_008621F8 p;
    u8 pad30[0x10];
    R_0091A250() : hit(0), n(0.0f, 1.0f, 0.0f), p(0.0f, 0.0f, 0.0f) {}
};
struct M_0091A250 { f32 m[16]; };
struct O_0091A250 {
    u8 pad0[0x4D0];
    M_0091A250 m4D0;
    u8 pad510[0x520 - 0x510];
    C_008621F8 v520;
    u8 pad530[0x5D8 - 0x530];
    void* p5D8;
    u8 pad5DC[0x614 - 0x5DC];
    f32 f614;
    u8 pad618[4];
    s32 i61C;
    u8 pad620[0x630 - 0x620];
    C_008621F8 v630;
    C_008621F8 v640;
    u8 pad650[0x10];
    C_008621F8 v660;
    u8 pad670[0x10];
    C_008621F8 v680;
};
extern "C" C_008621F8 func_001F9CF0(const M_0091A250* m);
extern "C" C_008621F8 func_001F93C0(const C_008621F8* v);
extern "C" C_008621F8 func_008CF250(const C_008621F8& v, f32 s);
extern "C" void func_001F92E0(C_008621F8* d, const C_008621F8* s);
extern "C" void func_00212DD0(void* o, C_008621F8* p);
extern "C" void func_002119A0(void* o, C_008621F8* p);
extern "C" void func_0020F470(void* o, f32 t);
extern "C" C_008621F8 func_00212E20(void* o);
extern "C" void func_00211A00(void* o, R_0091A250* r, const C_008621F8& d, s32 n, f32 t);
extern "C" f32 func_001F9300(const C_008621F8* a, const C_008621F8* b);
extern "C" f32 func_0067B488(f32 x);
extern "C" C_008621F8 func_00212E90(void* o);
extern "C" void func_0091B830(O_0091A250* self, const C_008621F8& a, C_008621F8 b);
extern "C" C_008621F8 func_008CF260(C_008621F8* a, const C_008621F8& b);
extern "C" C_008621F8 func_008D0AE0(const C_008621F8* a, const C_008621F8* b);
extern "C" void func_001F94D0(C_008621F8* v, f32 s);
extern "C" C_008621F8 func_008D0870(const C_008621F8& a, const C_008621F8& b);
extern "C" void func_00278B40(O_0091A250* self, const C_008621F8& v);
extern "C" void func_0091A250(O_0091A250* self) {
    if (self->p5D8) {
        C_008621F8 a(self->v520);
        func_001F92E0(&a, &func_008CF250(func_001F93C0(&func_001F9CF0(&self->m4D0)), self->f614));
        func_00212DD0(self->p5D8, &a);
        func_002119A0(self->p5D8, &self->v660);
        func_0020F470(self->p5D8, 1.0f);
        C_008621F8 c = func_00212E20(self->p5D8);
        R_0091A250 r;
        func_00211A00(self->p5D8, &r, self->v660, 1, 1.0f);
        if (r.hit) {
            s32 a = (s32)(10430.381f * func_0067B488(func_001F9300(&r.n, &C_008621F8(0.0f, 1.0f, 0.0f))));
            s32 ang = (s32)((360.0f / 65536.0f) * (f32)a) % 360;
            if (ang < 45 || ang > 315) {
                func_0091B830(self, func_00212E90(self->p5D8), r.n);
                return;
            }
        }
    }
    if (self->i61C == 0) {
        C_008621F8 v;
        func_008CF260(&v, self->v680);
        C_008621F8 d = func_008D0AE0(&self->v640, &self->v630);
        func_008CF260(&v, func_001F93C0(&v));
        func_001F94D0(&v, func_001F9300(&v, &d));
        func_00278B40(self, func_008D0870(func_008D0870(self->v520, self->v660), v));
    } else {
        func_00278B40(self, func_008D0870(self->v520, self->v660));
    }
}
