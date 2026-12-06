#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_DAY() {}
};
struct R_00911E70 {
    u8 hit;
    u8 pad1[0xF];
    CVector_ENM_DAY n;
    CVector_ENM_DAY p;
    u8 pad30[0x10];
    R_00911E70() : hit(0), n(0.0f, 1.0f, 0.0f), p(0.0f, 0.0f, 0.0f) {}
};
struct Q_00911E70 { f32 x, y, z, w; Q_00911E70() {} };
struct M_00911E70 { f32 m[16]; };
struct O_00911E70 {
    u8 pad0[0x520];
    CVector_ENM_DAY v520;
    u8 pad530[0xA94 - 0x530];
    void* pA94;
    u8 padA98[0xAF0 - 0xA98];
    CVector_ENM_DAY vAF0;
    CVector_ENM_DAY vB00;
    CVector_ENM_DAY vB10;
    u8 padB20[0x20];
    CVector_ENM_DAY vB40;
    u8 padB50[0x10];
    CVector_ENM_DAY vB60;
    CVector_ENM_DAY vB70;
    u8 padB80[8];
    s32 iB88;
    s32 iB8C;
};
extern "C" CVector_ENM_DAY func_00911040(O_00911E70* self, CVector_ENM_DAY v);
extern "C" CVector_ENM_DAY func_008D0870(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" void func_00212DD0(void* o, CVector_ENM_DAY* p);
extern "C" void func_002119A0(void* o, CVector_ENM_DAY* p);
extern "C" void func_0020F470(void* o, f32 t);
extern "C" CVector_ENM_DAY func_00212E20(void* o);
extern "C" void func_00211A00(void* o, R_00911E70* r, const CVector_ENM_DAY& d, s32 n, f32 t);
extern "C" Q_00911E70 func_001F90B0(const CVector_ENM_DAY* a, const CVector_ENM_DAY& b, const CVector_ENM_DAY& c);
extern "C" M_00911E70 func_001FA1B0(const Q_00911E70* q);
extern "C" CVector_ENM_DAY func_001FA620(const M_00911E70& m, const CVector_ENM_DAY& v);
extern "C" CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* a, const CVector_ENM_DAY& b);
extern "C" CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY* a, const CVector_ENM_DAY* b);
extern "C" CVector_ENM_DAY func_00910FA0(O_00911E70* self, const CVector_ENM_DAY& v);
extern "C" void func_00278B40(O_00911E70* self, const CVector_ENM_DAY& v);
extern "C" void func_00911E70(O_00911E70* self) {
    CVector_ENM_DAY v = func_008D0870(func_008D0870(self->vB40, func_00911040(self, self->vB60)), self->vB70);
    if (self->pA94) {
        CVector_ENM_DAY a(self->v520);
        func_00212DD0(self->pA94, &a);
        func_002119A0(self->pA94, &v);
        func_0020F470(self->pA94, 1.0f);
        CVector_ENM_DAY c = func_00212E20(self->pA94);
        R_00911E70 r;
        func_00211A00(self->pA94, &r, CVector_ENM_DAY(v.x, 0.0f, v.z), 1, 1.0f);
        self->iB8C = 0;
        self->iB88 = 0;
        if (r.hit) {
            self->iB88 = 1;
            Q_00911E70 w = func_001F90B0(&self->vB00, CVector_ENM_DAY(0.0f, 0.0f, -1.0f), CVector_ENM_DAY(0.0f, 1.0f, 0.0f));
            CVector_ENM_DAY q = func_001FA620(func_001FA1B0(&w), q);
            if (q.z <= 0.0f) {
                func_008CF260(&q, func_001FA620(func_001FA1B0(&w), func_008D0AE0(&c, &self->v520)));
                if (q.z > 0.0f) self->iB8C = 1;
            }
            func_008CF260(&self->vB40, func_008D0AE0(&c, &a));
        }
        func_008CF260(&self->vB10, func_00910FA0(self, func_008D0AE0(&c, &self->vAF0)));
        func_00278B40(self, c);
    } else {
        func_00278B40(self, func_008D0870(self->v520, v));
    }
}
