#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001F94C0(void* v);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY() { func_001F94C0(this); }
    CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
    void set(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    virtual ~CVector_ENM_DAY() {}
};
struct O_009135C0 {
    u8 pad0[0x4D0];
    u8 unk4D0[0x594 - 0x4D0];
    void* p594;
    u8 pad598[0x9A4 - 0x598];
    u16 h9A4;
    u8 pad9A6[0x9B0 - 0x9A6];
    CVector_ENM_DAY v9B0;
    CVector_ENM_DAY v9C0;
    u8 pad9D0[4];
    f32 f9D4;
    f32 f9D8;
    u8 pad9DC[0xA84 - 0x9DC];
    f32 fA84;
    f32 fA88;
    void* pA8C;
    u8 padA90[0xAA0 - 0xA90];
    s32 iAA0;
    u8 padAA4[8];
    f32 fAAC;
    u8 padAB0[0xB00 - 0xAB0];
    CVector_ENM_DAY vB00;
    CVector_ENM_DAY vB10;
    u8 padB20[0xB80 - 0xB20];
    f32 fB80;
    f32 fB84;
    u8 padB88[0xB94 - 0xB88];
    s32 iB94;
    s32 iB98;
    u8 padB9C[0xBA8 - 0xB9C];
    f32 fBA8;
    u8 padBAC[0xBB8 - 0xBAC];
    f32 fBB8;
    u8 padBBC[0xBDC - 0xBBC];
    s32 iBDC[2];
    u8 padBE4[0xD00 - 0xBE4];
    CVector_ENM_DAY vD00;
    f32 fD10;
    u8 padD14[0xD20 - 0xD14];
    O_009135C0* pD20;
    s32 iD24;
    s32 iD28;
};
struct V3_9135C0 { f32 x, y, z; };
struct Mgr9135C0 { u8 b0; char pad[3]; void* w4; };
extern "C" {
extern O_009135C0* D_008740A0;
extern const f32 D_00943E94[];
extern void* D_00873234;
extern s8 D_00873F90;
extern u8 D_00948170[];
extern u8 D_009488D0[];
extern Mgr9135C0* D_00873264;
extern s8 D_00873F94;
extern u8 D_009481A0[];
extern u8 D_009488C0[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* mgr, s32 a, void* m, s32 b, s32 c);
void func_002C5000(void* a, s32 b, s32 c, s32 d);
s32 func_002C5D30(s32 id, const CVector_ENM_DAY& v, f32 f, s32 a, s32 b);
CVector_ENM_DAY func_001F9D00(const void* m);
void func_0039C9E0(void* p, f32 f, s32 a, s32 b, s32 c);
f32 func_00238420(void* p);
void func_00238480(void* p, CVector_ENM_DAY* v);
void func_00238560(void* p, f32 t, CVector_ENM_DAY* v);
CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
CVector_ENM_DAY func_008D0870(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* a, const CVector_ENM_DAY& b);
CVector_ENM_DAY func_001F93C0(const CVector_ENM_DAY& a);
CVector_ENM_DAY func_00911040(O_009135C0* self, CVector_ENM_DAY v);
void func_00278B40(O_009135C0* o, const CVector_ENM_DAY& v);
f32 func_001EC4E0(f32 v);
}
extern "C" f32 fabsf(f32);
inline void* GetMgrA() {
    if (!D_00873234) {
        if (!D_00873F90) {
            func_002AF3C0(D_00948170);
            func_00539F80(D_00948170, (void*)func_002AF400, D_009488D0);
            D_00873F90 = 1;
        }
        D_00873234 = D_00948170;
    }
    return D_00873234;
}
inline Mgr9135C0* GetMgrB() {
    if (!D_00873264) {
        if (!D_00873F94) {
            func_002C2510(D_009481A0);
            func_00539F80(D_009481A0, (void*)func_002C2570, D_009488C0);
            D_00873F94 = 1;
        }
        D_00873264 = (Mgr9135C0*)D_009481A0;
    }
    return D_00873264;
}
inline void PlaySe(O_009135C0* p, s32 se) {
    if (p->iD28 != se) {
        s32 id = p->iD24;
        if (id >= 0) {
            Mgr9135C0* m = GetMgrB();
            if (m && m->b0 && m->w4) func_002C5000(m->w4, id, -1, -1);
        }
        p->iD24 = func_002C5D30(se, func_001F9D00(p->unk4D0), 0.0f, 0, 0);
        p->iD28 = se;
    }
}
extern "C" void func_009135C0(O_009135C0* s) {
    if (D_008740A0) {
        if (D_008740A0->pD20 == 0) {
            s->pD20 = D_008740A0;
            D_008740A0->pD20 = s;
            s->fB80 = -3.0f;
            D_008740A0->fB80 = 3.0f;
        }
    } else {
        D_008740A0 = s;
    }
    if (s->p594) func_0039C9E0(s->p594, 0.2f, 9, 1, 0);
    s->iB94 = 0;
    s->fB84 = D_00943E94[0];
    s->fBB8 = 15.0f;
    s->fBA8 = 0.02f;
    s->fAAC = 1.0f;
    s->iAA0 = 1;
    s->iB98 = 0;
    CVector_ENM_DAY p;
    CVector_ENM_DAY q;
    CVector_ENM_DAY d;
    f32 t; { f32 a = fabsf(s->fA88); t = func_00238420(s->pA8C); t = t + a; }
    func_00238480(s->pA8C, &p);
    func_00238560(s->pA8C, t, &q);
    func_008CF260(&d, func_008D0AE0(q, p));
    d.y = 0.0f;
    func_008CF260(&s->vB00, func_001F93C0(d));
    f32 x;
    if (s->fB80 >= 0.0f) x = 5.0f;
    else x = -5.0f;
    s->vB10.x = x;
    s->vB10.y = s->fA84;
    s->vB10.z = 20.0f;
    func_00278B40(s, func_008D0870(p, func_00911040(s, s->vB10)));
    func_008CF260(&s->vD00, s->vB00);
    s->fD10 = 180.0f;
    func_008CF260(&s->v9B0, s->vB10);
    s->v9C0.set(s->fB80, s->fA84, s->fA88);
    f32 r = func_001EC4E0(100.0f);
    s->f9D4 = r;
    s->f9D8 = r;
    s->h9A4 = 0;
    for (int i = 0; i < 2; i++) {
        if (s->iBDC[i] < 0) s->iBDC[i] = func_002AF780(GetMgrA(), 0x64, 0, 0, 0);
    }
    PlaySe(s, 0x2DAE);
}
