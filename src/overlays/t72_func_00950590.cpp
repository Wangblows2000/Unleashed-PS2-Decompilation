#include "common.h"
extern "C" void func_001FA490(void* d, const void* s);
extern "C" void func_001F9760(void* d, const void* s);
struct M40 {
    f32 m[16];
    M40() {}
    M40(const M40& o) { func_001FA490(this, &o); }
};
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
typedef CVector_ENM_NIGH V;
class UnkVirt_00950590 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual const M40& v24();
};
extern "C" {
extern u8 D_0097FBA8[];
extern u8 D_0097FC00[];
extern u8 D_0097FB88[];
extern u8 D_0097FB80[];
extern u8 D_0097FB78[];
extern u8 D_0097FBB8[];
u8* func_00164070(void* s);
f32* func_00164090(void* s);
V func_00922820(u8* o);
V func_008D2A00(const V& a, const V& b);
void func_009217F0(u8* o, const V& v, s32 n);
void func_00278B40(u8* o, V* v);
void func_0092C160(u8* o, s32 a, s32 b, s32 c, s32 d, f32 f);
u8 func_00278A50(u8* o);
s32 func_00922910(u8* o);
void func_0039C070(s32 a, f32 f);
void func_0092AC70(u8* o, void* p);
s32 func_0039CCF0(void*, void*, M40*, M40*);
V func_001F9D00(const M40&);
void func_0034EF60(void*, const V&, void*, s32, s32, f32);
void func_009229F0(u8* o);
u8* func_002EF640();
s32 func_00921960(u8* o, const V& v, f32 r);
s32 func_00922850(u8* o, f32 r);
}
extern "C" void EnmFireMaster_CStateReleased_vfunc05_ENM_NIGH(u8* self) {
    s32 flag;
    u8* o;
    o = func_00164070(self);
    flag = 0;
    *(f32*)(self + 0x5C) += 0.016666668f * *func_00164090(self);
    switch (*(s32*)(self + 0x64)) {
    case 0: {
        V p(*(V*)(o + 0x520));
        V t = func_00922820(o);
        func_009217F0(o, func_008D2A00(t, p), 0x7FFF);
        func_00278B40(o, &p);
        func_0092C160(o, 0x1B, 1, 1, 0, 1.0f);
        *(s32*)(self + 0x64) = 10;
        break;
    }
    case 1:
        func_009217F0(o, func_008D2A00(func_00922820(o), *(V*)(o + 0x520)), 0x7FFF);
        *(s32*)(o + 0xD84) = 0;
        *(s32*)(o + 0xD74) = 0;
        if (func_00278A50(o)) *(s32*)(o + 0xDA4) = 1;
        func_0092C160(o, 0x2D, 0, 1, 0, 1.0f);
        *(s32*)(self + 0x64) = 2;
        break;
    case 2:
        if (func_00922910(o)) {
            if (func_00278A50(o)) {
                func_0092C160(o, 0x27, 0, 0, 0, 0.2f);
                *(s32*)(self + 0x64) = 11;
            } else {
                *(s32*)(self + 0x64) = 10;
            }
        }
        break;
    case 3:
        if (*(s32*)(o + 0xD78) != 0) {
            func_009217F0(o, func_008D2A00(func_00922820(o), *(V*)(o + 0x520)), 0x7FFF);
            func_0092C160(o, 0x13, 0, 1, 0, 1.0f);
            func_0039C070(*(s32*)(o + 0x594), 15.0f);
            *(s32*)(self + 0x64) = 2;
            break;
        }
        *(f32*)(self + 0x60) += 0.016666668f * *func_00164090(self);
        if (func_00278A50(o)) {
            if (*(f32*)(self + 0x60) > 0.8f && *(s32*)(o + 0xD9C) != 0) {
                func_009217F0(o, func_008D2A00(func_00922820(o), *(V*)(o + 0x520)), 0x7FFF);
                *(s32*)(o + 0xD34) = 2;
                if (*(s32*)(o + 0x1060) < 2 && *(s32*)(o + 0x10C0) == 0) *(s32*)(o + 0xD34) = 4;
                *(s32*)(o + 0xDA0) = 0;
                func_0092AC70(o, D_0097FBA8);
                return;
            }
        } else {
            flag = 1;
            *(s32*)(o + 0xD8C) = flag;
        }
        break;
    case 10:
        flag = 1;
        break;
    case 11:
        if (func_00922910(o)) flag = 1;
        break;
    }
    if (*(s32*)(o + 0xD88) != 0) {
        if (*(s32*)(o + 0xD78) != 0) *(s32*)(o + 0xD88) = 0;
        M40 c0;
        M40 m = ((UnkVirt_00950590*)o)->v24();
        if (func_0039CCF0(*(void**)(o + 0x594), D_0097FC00, &c0, &m)) {
            func_0034EF60(o, func_001F9D00(c0), o + 0xCD0, -1, -1, 1.5f);
        }
    }
    if (*(f32*)(self + 0x5C) > 0.15f && *(s32*)(o + 0xD24) != 0) func_009229F0(o);
    if (flag) {
        if (func_00278A50(o)) {
            if (func_00921960(o, *(V*)(o + 0xCC0), *(f32*)(func_002EF640() + 0x1C)) == 1) {
                func_0092AC70(o, D_0097FB88);
            } else if (func_00922850(o, *(f32*)(o + 0x9EC))) {
                func_0092AC70(o, D_0097FB80);
            } else {
                func_0092AC70(o, D_0097FB78);
            }
        } else {
            *(s32*)(o + 0xD84) = 0;
            func_0092AC70(o, D_0097FBB8);
        }
    }
}
