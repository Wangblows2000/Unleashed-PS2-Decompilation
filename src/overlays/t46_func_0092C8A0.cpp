#include "common.h"
struct CVector_ENM_DAY {
    f32 x, y, z;
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_DAY() {}
};
struct Hit {
    u8 hit;
    u8 pad1[0xF];
    CVector_ENM_DAY n;
    CVector_ENM_DAY p;
    u8 pad2[0x10];
    Hit() : hit(0), n(0.0f, 1.0f, 0.0f), p(0.0f, 0.0f, 0.0f) {}
};
struct O {
    u8 p0[0x520]; u8 u520[0x10];
    u8 p1[0xA70 - 0x530]; void* uA70;
    u8 p2[0xA84 - 0xA74]; s32 uA84; s32 uA88; s32 pA8C; s32 uA90;
    u8 p3[0xAB0 - 0xA94]; f32 uAB0; f32 uAB4;
};
extern "C" f32 D_007A7094[];
extern "C" f32 D_008709B4;
extern "C" void func_00212DD0(void* a, void* b);
extern "C" void func_002119A0(void* a, void* b);
extern "C" void func_0020F470(void* a, f32 f);
extern "C" CVector_ENM_DAY func_00212E20(void* a);
extern "C" CVector_ENM_DAY func_008CF2B0(const void* a);
extern "C" CVector_ENM_DAY func_001F93C0(const CVector_ENM_DAY& v);
extern "C" CVector_ENM_DAY func_008CF260(void* a, const CVector_ENM_DAY& b);
extern "C" void func_00211A00(void* a, Hit* h, const CVector_ENM_DAY& v, s32 n, f32 f);
extern "C" f32 func_001F96E0(const CVector_ENM_DAY* a, void* b);
extern "C" void func_001F9A70(void* d, void* s, const CVector_ENM_DAY* n);
extern "C" void func_001F94D0(void* v, f32 f);
extern "C" CVector_ENM_DAY func_008CF250(void* v, f32 f);
extern "C" void func_001F92E0(CVector_ENM_DAY* d, const CVector_ENM_DAY& s);
extern "C" void func_0092C8A0(O* s) {
    if (s->uA70 == 0) return;
    if (s->uA90 != 0) return;
    if (s->uA84 == 0) {
        if (s->uA88 != 0) {
            s->uAB4 = D_007A7094[0] * D_008709B4;
        } else {
            s->uAB4 = s->uAB4 + D_007A7094[0] * D_008709B4;
        }
    }
    func_00212DD0(s->uA70, s->u520);
    func_002119A0(s->uA70, &s->uAB0);
    func_0020F470(s->uA70, 0.016666668f);
    CVector_ENM_DAY c = func_00212E20(s->uA70);
    Hit h;
    CVector_ENM_DAY v = func_008CF2B0(&s->uAB0);
    func_008CF260(&v, func_001F93C0(v));
    func_00211A00(s->uA70, &h, func_008CF2B0(&v), 1, 0.016666668f);
    if (h.hit) {
        if (s->uA88 == 0 && func_001F96E0(&h.n, &s->uAB0) < 0.0f) {
            func_001F9A70(&s->uAB0, &s->uAB0, &h.n);
            func_001F94D0(&s->uAB0, 0.2f);
            if (s->uAB4 < 3.0f) s->uA88 = 1;
            func_001F92E0(&c, func_008CF250(&s->uAB0, 0.016666668f));
        }
    } else {
        s->uA88 = 0;
    }
    func_008CF260(s->u520, c);
}
