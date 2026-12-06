#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_ENM_DAY(const CVector_ENM_DAY& o);
    CVector_ENM_DAY(const void* p);
    virtual ~CVector_ENM_DAY() {}
};
extern "C" void func_001F9760(CVector_ENM_DAY* d, const CVector_ENM_DAY* s);
extern "C" void func_00517E30(CVector_ENM_DAY* d, const void* p);
inline CVector_ENM_DAY::CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
inline CVector_ENM_DAY::CVector_ENM_DAY(const void* p) { func_00517E30(this, p); }
struct M4 {
    u8 b[0x40];
    M4(const M4& o);
    M4& operator=(const M4& o);
};
extern "C" void func_001FA490(M4* d, const M4* s);
inline M4::M4(const M4& o) { func_001FA490(this, &o); }
inline M4& M4::operator=(const M4& o) { func_001FA490(this, &o); return *this; }
struct Ent {
    u8 on;
    u8 pad1[3];
    u32 t;
    u8 pad8[0x20 - 8];
    CVector_ENM_DAY pos;
    u8 pad30[0x40 - 0x30];
    f32 f40;
    u8 pad44[0x50 - 0x44];
};
struct O8DD050 {
    u8 pad0[0x17C];
    u8 unk17C[0x1BC - 0x17C];
    u8 unk1BC[0x1DC - 0x1BC];
    u8 unk1DC[0x210 - 0x1DC];
    f32 unk210;
    s32 unk214;
    u8 pad218[0x220 - 0x218];
    Ent ents[48];
};
extern "C" M4 D_007C2DE0;
extern "C" f32 func_008DE3A0(O8DD050* self);
extern "C" f32 func_008DE3C0(O8DD050* self);
extern "C" f32 func_008DE3E0(O8DD050* self);
extern "C" void func_001F7FF0(M4* m);
extern "C" void func_001F9D70(M4* m, const CVector_ENM_DAY* v);
extern "C" void func_001F9E60(M4* m);
extern "C" void func_005316E0(s32 a, f32 r, f32 g, f32 b);
extern "C" void func_00531760(s32 a);
extern "C" void func_000D9530(void* p);
extern "C" CVector_ENM_DAY func_008DD2E0(Ent* e);
extern "C" void func_001FA070(M4* m, const CVector_ENM_DAY* v);
extern "C" CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" M4 func_001FA2C0(s32 a);
extern "C" CVector_ENM_DAY func_008D5DE0(const M4& m, const CVector_ENM_DAY& v);
extern "C" CVector_ENM_DAY func_008CF260(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" CVector_ENM_DAY func_008D0870(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" void func_00531710(s32 a, f32 f);
extern "C" void func_000D9CF0(M4* m, void* p, s32 a, s32 b);
extern "C" void EnmEggFlameCyclone_vfunc05_ENM_DAY(O8DD050* self) {
    f32 r = func_008DE3A0(self);
    f32 g = func_008DE3C0(self);
    f32 b = func_008DE3E0(self);
    M4 view(D_007C2DE0);
    M4 m(D_007C2DE0);
    func_001F7FF0(&view);
    func_001F9D70(&view, &CVector_ENM_DAY(0.0f, 0.0f, 0.0f));
    func_001F9E60(&view);
    func_005316E0(1, r, g, b);
    func_00531760(1);
    func_000D9530(self->unk1DC);
    for (s32 i = 0; i < 48; i++) {
        s32 b = self->ents[i].on != 0;
        if (b) {
            m = view;
            func_001FA070(&m, &func_008DD2E0(&self->ents[i]));
            CVector_ENM_DAY pos(self->ents[i].pos);
            if (self->unk214) {
                CVector_ENM_DAY c(self->unk17C);
                CVector_ENM_DAY d = func_008D0AE0(pos, c);
                M4 rot = func_001FA2C0((s32)(182.04445f * (self->unk210 * (f32)self->ents[i].t)));
                func_008CF260(d, func_008D5DE0(rot, d));
                func_008CF260(pos, func_008D0870(c, d));
            }
            func_001F9D70(&m, &pos);
            func_00531710(1, self->ents[i].f40);
            func_000D9CF0(&m, self->unk1BC, 0x102, 0x2100080);
        }
    }
}
