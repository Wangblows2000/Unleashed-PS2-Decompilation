#include "common.h"
extern "C" void func_001F94C0(void* p);
extern "C" void func_001F9760(void* d, const void* s);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY() { func_001F94C0(this); }
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_DAY() {}
};
struct R_0091A250 {
    u8 hit;
    u8 pad1[0xF];
    CVector_ENM_DAY n;
    CVector_ENM_DAY p;
    u8 pad30[0x10];
    R_0091A250() : hit(0), n(0.0f, 1.0f, 0.0f), p(0.0f, 0.0f, 0.0f) {}
};
struct M_0091A250 { f32 m[16]; };
struct O_0091A250 {
    u8 pad0[0x4D0];
    M_0091A250 m4D0;
    u8 pad510[0x520 - 0x510];
    CVector_ENM_DAY v520;
    u8 pad530[0x5D8 - 0x530];
    void* p5D8;
    u8 pad5DC[0x614 - 0x5DC];
    f32 f614;
    u8 pad618[4];
    s32 i61C;
    u8 pad620[0x630 - 0x620];
    CVector_ENM_DAY v630;
    CVector_ENM_DAY v640;
    u8 pad650[0x10];
    CVector_ENM_DAY v660;
    u8 pad670[0x10];
    CVector_ENM_DAY v680;
};
extern "C" CVector_ENM_DAY func_001F9CF0(const M_0091A250* m);
extern "C" CVector_ENM_DAY func_001F93C0(const CVector_ENM_DAY* v);
extern "C" CVector_ENM_DAY func_008CF250(const CVector_ENM_DAY& v, f32 s);
extern "C" void func_001F92E0(CVector_ENM_DAY* d, const CVector_ENM_DAY* s);
extern "C" void func_00212DD0(void* o, CVector_ENM_DAY* p);
extern "C" void func_002119A0(void* o, CVector_ENM_DAY* p);
extern "C" void func_0020F470(void* o, f32 t);
extern "C" CVector_ENM_DAY func_00212E20(void* o);
extern "C" void func_00211A00(void* o, R_0091A250* r, const CVector_ENM_DAY& d, s32 n, f32 t);
extern "C" f32 func_001F9300(const CVector_ENM_DAY* a, const CVector_ENM_DAY* b);
extern "C" f32 func_0067B488(f32 x);
extern "C" CVector_ENM_DAY func_00212E90(void* o);
extern "C" void func_0091B830(O_0091A250* self, const CVector_ENM_DAY& a, CVector_ENM_DAY b);
extern "C" CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* a, const CVector_ENM_DAY& b);
extern "C" CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY* a, const CVector_ENM_DAY* b);
extern "C" void func_001F94D0(CVector_ENM_DAY* v, f32 s);
extern "C" CVector_ENM_DAY func_008D0870(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" void func_00278B40(O_0091A250* self, const CVector_ENM_DAY& v);
extern "C" void func_0091A250(O_0091A250* self) {
    if (self->p5D8) {
        CVector_ENM_DAY a(self->v520);
        func_001F92E0(&a, &func_008CF250(func_001F93C0(&func_001F9CF0(&self->m4D0)), self->f614));
        func_00212DD0(self->p5D8, &a);
        func_002119A0(self->p5D8, &self->v660);
        func_0020F470(self->p5D8, 1.0f);
        CVector_ENM_DAY c = func_00212E20(self->p5D8);
        R_0091A250 r;
        func_00211A00(self->p5D8, &r, self->v660, 1, 1.0f);
        if (r.hit) {
            s32 a = (s32)(10430.381f * func_0067B488(func_001F9300(&r.n, &CVector_ENM_DAY(0.0f, 1.0f, 0.0f))));
            s32 ang = (s32)((360.0f / 65536.0f) * (f32)a) % 360;
            if (ang < 45 || ang > 315) {
                func_0091B830(self, func_00212E90(self->p5D8), r.n);
                return;
            }
        }
    }
    if (self->i61C == 0) {
        CVector_ENM_DAY v;
        func_008CF260(&v, self->v680);
        CVector_ENM_DAY d = func_008D0AE0(&self->v640, &self->v630);
        func_008CF260(&v, func_001F93C0(&v));
        func_001F94D0(&v, func_001F9300(&v, &d));
        func_00278B40(self, func_008D0870(func_008D0870(self->v520, self->v660), v));
    } else {
        func_00278B40(self, func_008D0870(self->v520, self->v660));
    }
}
