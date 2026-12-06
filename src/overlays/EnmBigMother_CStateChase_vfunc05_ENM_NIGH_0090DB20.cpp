#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o);
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_001F9760(CVector_ENM_NIGH* d, const CVector_ENM_NIGH* s);
inline CVector_ENM_NIGH::CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
extern "C" void func_001FA490(void* d, const void* s);
struct Mtx {
    u8 b[0x40];
    Mtx(const void* s) { func_001FA490(this, s); }
};
class UnkVirt_0090DB20 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
struct M { u8 pad[0x110]; f32 f110; u8 p114[0x128 - 0x114]; s32 f128; };
class O : public UnkVirt_0090DB20 {
public:
    char p0[0x520 - 0x20];
    CVector_ENM_NIGH v520;
    char p1[0x594 - 0x530]; M* f594;
    char p2[0xCC4 - 0x598]; s32 fCC4;
    char p3[0xCF0 - 0xCC8]; f32 fCF0; f32 fCF4; f32 fCF8;
    char p4[0xD00 - 0xCFC]; f32 fD00; f32 fD04; f32 fD08;
    char p5[0xD80 - 0xD0C]; s32 fD80;
};
struct St {
    u8 pad0[0x5C];
    s32 f5C;
    s32 f60;
};
struct G { u8 pad[0x10]; f32 f10; f32 f14; u8 p18[0x30 - 0x18]; f32 f30; };
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_009836D0[];
extern u8 D_00978AC8[];
void func_002AF3C0(void* obj);
void func_002AF400(void* obj, s32 flags);
void func_00539F80(void* o, void* d, void* m);
s32 func_002AF780(void* mgr, s32, void*, s32, s32);
O* func_00164070(St* st);
void func_001FA090(Mtx* m, f32 x, f32 y, f32 z);
s32 func_00405D70(s32 a);
void func_0090A1C0(O* o, s32 a);
G* func_002EE080();
void func_00909450(O* o, void* p);
s32 func_00909790(O* o, CVector_ENM_NIGH* v);
s32 func_009097D0(O* o, s32 a, s32 b, s32 c);
void func_00909820(O* o);
}
extern "C" CVector_ENM_NIGH func_009098F0(O* o);
extern "C" CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" f32 func_001F93A0(CVector_ENM_NIGH* v);
static inline void* Reg() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_009836D0);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" void EnmBigMother_CStateChase_vfunc05_ENM_NIGH(St* st) {
    s32 h;
    O* o = func_00164070(st);
    M* mm = o->f594;
    f32 t = mm->f110;
    t = t / 30.0f;
    if (st->f60 != mm->f128) {
        st->f60 = mm->f128;
        st->f5C = 0;
    }
    f32 tbl[2] = { 1.3f, 2.5f };
    if (st->f5C != 2 && !(t < tbl[st->f5C])) {
        Mtx m(o->v24());
        func_001FA090(&m, 2.0f, 2.0f, 2.0f);
        h = o->fCC4;
        func_002AF780(Reg(), func_00405D70(h), &m, 0, 1);
        func_0090A1C0(o, 0x3CAE);
        st->f5C++;
    }
    CVector_ENM_NIGH w = func_008D2A00(func_009098F0(o), o->v520);
    f32 d = func_001F93A0(&w);
    if (d < func_002EE080()->f30) {
        func_00909450(o, D_00978AC8);
        return;
    }
    CVector_ENM_NIGH c(w);
    h = func_00909790(o, &c);
    o->fD80 += func_009097D0(o, o->fD80, h, (s32)func_002EE080()->f14);
    func_00909820(o);
    f32 k = func_002EE080()->f10;
    o->fD00 = o->fCF0 * k;
    o->fD08 = o->fCF8 * k;
}
