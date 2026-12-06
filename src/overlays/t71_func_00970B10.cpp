#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
struct CC_001FA490 {
    u32 m[16];
    CC_001FA490(const void* src);
    CC_001FA490() {}
};
class Owner_00970B10 {
public:
    char pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
    char pad20[0x520 - 0x20];
    CVector_ENM_NIGH v520;
    f32 f530;
    char pad534[0x594 - 0x534];
    void* p594;
    char pad598[0xA0C - 0x598];
    s32 iA0C;
    s32 iA10;
    char padA14[0xA1C - 0xA14];
    s32 iA1C;
    char padA20[0xA28 - 0xA20];
    s32 iA28;
    char padA2C[0xA40 - 0xA2C];
    s32 iA40;
    char padA44[0xA70 - 0xA44];
    char aA70[0xAEC - 0xA70];
    s32 iAEC;
};
struct T_00970B10 {
    char pad0[0x5C];
    f32 f5C;
    char pad60[0x4];
    s32 state;
    s32 i68;
    char pad6C[0x8];
    f32 f74;
};
extern "C" {
extern char D_00982680[];
extern char D_00982620[];
extern char D_00982640[];
Owner_00970B10* func_00164070(void* p);
f32* func_00164090(void* p);
void func_001FA490(void* d, const void* s);
s32 func_0039CCF0(void* o, const char* n, CC_001FA490* b, CC_001FA490* m);
CVector_ENM_NIGH func_001F9D00(const CC_001FA490& m);
void func_0034EF60(Owner_00970B10* o, const CVector_ENM_NIGH& v, void* p, s32 a, s32 b, f32 k);
void func_0096A110(Owner_00970B10* o);
CVector_ENM_NIGH func_009691D0(Owner_00970B10* o, s32 a);
CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
void func_00969990(Owner_00970B10* o, const CVector_ENM_NIGH& v, s32 a);
void func_00278B40(Owner_00970B10* o, const CVector_ENM_NIGH& v);
void func_00969BF0(Owner_00970B10* o, s32 a, s32 b, s32 c, f32 k);
s32 func_00278A50(Owner_00970B10* o);
s32 func_0096A550(Owner_00970B10* o, CVector_ENM_NIGH v);
void func_001F94D0(void* v, f32 k);
s32 func_00969840(Owner_00970B10* o);
void func_00968ED0(Owner_00970B10* o, const char* n);
}
extern "C" void EnmSpooky_CStateReleased_vfunc05_ENM_NIGH(T_00970B10* s) {
    s32 done;
    Owner_00970B10* o = func_00164070(s);
    done = 0;
    s->f5C += 0.016666668f * *func_00164090(s);
    if (o->iA28) {
        if (o->iA10) o->iA28 = 0;
        CC_001FA490 q;
        CC_001FA490 m(o->v24());
        if (func_0039CCF0(o->p594, D_00982680, &q, &m)) {
            func_0034EF60(o, func_001F9D00(q), o->aA70, -1, -1, 2.0f);
        }
    }
    if (s->f5C > 0.15f) {
        if (o->iAEC) func_0096A110(o);
    }
    switch (s->state) {
    case 0: {
        CVector_ENM_NIGH a(o->v520);
        CVector_ENM_NIGH b = func_009691D0(o, 0);
        func_00969990(o, func_008D2A00(b, a), 0x7FFF);
        func_00278B40(o, a);
        func_00969BF0(o, 0xB, 1, 1, 1.0f);
        done = 1;
        break;
    }
    case 1:
        func_00969990(o, func_008D2A00(o->v520, func_009691D0(o, 0)), 0x7FFF);
        o->iA1C = 0;
        func_00969BF0(o, 0xA, 1, 1, 1.0f);
        o->iA0C = 0;
        o->iA40 = 1;
        s->state = 3;
        break;
    case 2:
        if (s->f5C > 0.15f && s->i68 == 0 && func_00278A50(o) && s->f74 > *(f32*)((u8*)o + 0x524)) {
            if (!func_0096A550(o, o->v520)) {
                func_001F94D0(o->aA70, 0.1f);
                func_00969990(o, func_008D2A00(o->v520, func_009691D0(o, 0)), 0x7FFF);
                func_00969BF0(o, 0x16, 0, 1, 1.0f);
                s->state = 10;
                break;
            }
            s->i68 = 1;
        }
        if (o->iA10) {
            func_00969990(o, func_008D2A00(o->v520, func_009691D0(o, 0)), 0x7FFF);
            func_00969BF0(o, 0xA, 1, 1, 1.0f);
            s->state = 3;
        }
        break;
    case 3:
        if (func_00278A50(o)) {
            if (func_00969840(o)) {
                func_00969BF0(o, 0x16, 0, 1, 1.0f);
                s->state = 10;
            }
        } else {
            done = 1;
        }
        break;
    case 10:
        if (func_00969840(o)) done = 1;
        break;
    }
    if (done) {
        if (func_00278A50(o)) func_00968ED0(o, D_00982620);
        else func_00968ED0(o, D_00982640);
    }
}
