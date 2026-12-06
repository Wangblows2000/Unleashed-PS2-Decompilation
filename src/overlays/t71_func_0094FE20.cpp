#include "common.h"
struct M40 { f32 m[16]; };
extern "C" void func_001F8AC0(void* q, const void* axis, s32 ang);
struct Q { f32 v[4]; Q(const void* axis, s32 ang) { func_001F8AC0(this, axis, ang); } };
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
class UnkVirt_0094FE20 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual M40* v24();
};
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_009839A0[];
extern u8 D_0097FBC8[];
extern u8 D_00880F30[];
extern u8 D_00880F90[];
u8* func_002EF640();
M40 func_001F8A30(void* q);
CVector_ENM_NIGH func_008D0240(const M40& m, const void* v);
CVector_ENM_NIGH func_008D0250(void* d, const CVector_ENM_NIGH& s);
s32 func_00921850(void* o, void* p);
void func_00278BB0(void* o, const Q& q);
void func_0092AC70(void* o, void* p);
void func_0092AE20(void* o, s32 a);
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* mgr, s32 a, M40* m, s32 b, s32 c);
s32 func_002AF860(void* m, s32 id);
void func_002AFBD0(void* m, s32 id);
u8* func_00164070(void* p);
f32* func_00164090(void* p);
s32 func_00922910(void* p);
void func_001FA490(M40* d, M40* s);
void func_00405E10(M40* m);
void func_001FA0A0(M40* m);
void func_001F9D70(M40* m, void* v);
void func_0041B9C0(s32 a, void* b, s32 c, s32 d, s8 e);
void func_00922D30(void* p, s32 a, s32 b, s32 c);
void func_002F9530(void* p);
void func_00921350(void* p);
void func_00278A30(void* p, f32 k);
void func_00921BE0(void* p, s32 a);
void func_00921CA0(void* p, s32 a);
void func_00278B20(void* p, void* q);
void func_00278B80(void* p, void* q);
void func_00279180(void* p);
}
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_009839A0);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" void EnmFireMaster_CStateDeath_vfunc05_ENM_NIGH(u8* self) {
    u8* o = func_00164070(self);
    f32 dt = 0.016666668f * *func_00164090(self);
    s32 st = *(s32*)(self + 0x5C);
    if (st == 0) {
        *(f32*)(self + 0x60) += dt;
        if (*(f32*)(self + 0x60) > *(f32*)(func_002EF640() + 0x38) || *(s32*)(o + 0xDA8) != 0) {
            if (*(s32*)(self + 0x5C) < 1) {
                *(s32*)(self + 0x5C) = 1;
                return;
            }
        }
        if (func_00922910(o) != 0 && *(s32*)(o + 0xD78) != 0) {
            *(s32*)(self + 0x5C) = 1;
        }
    } else if (st == 1) {
        M40 a;
        M40 b;
        if (*(s32*)(o + 0xA24) == 1) {
            func_001FA490(&a, ((UnkVirt_0094FE20*)o)->v24());
            func_00405E10(&a);
        }
        if (func_002AF860(GetMgr(), *(s32*)(o + 0x10A4))) {
            func_002AFBD0(GetMgr(), *(s32*)(o + 0x10A4));
        }
        *(s32*)(o + 0xD80) = 0;
        func_001FA0A0(&b);
        func_001F9D70(&b, o + 0x520);
        func_002AF780(GetMgr(), 0x2A, &b, 0, 1);
        func_0041B9C0(0xF, o + 0x520, *(s32*)(o + 0x9D4), 0, *(s8*)(o + 0xA66));
        *(s32*)(o + 0xD64) = 0;
        func_00922D30(o, 0x11CAE, 0, -1);
        *(s32*)(self + 0x5C) = 2;
    } else if (st == 2) {
        if (*(s32*)(o + 0xD30) == 0) {
            if (*(s32*)(o + 0x9F0) != 0) func_002F9530(o);
            func_00921350(o);
            *(u16*)(o + 4) |= 1;
            return;
        }
        if (*(s32*)(o + 0xD30) > 0) *(s32*)(o + 0xD30) -= 1;
        if (*(s32*)(o + 0xC4) != 0) *(u8*)(o + 0xD20) = 1;
        *(s32*)(o + 0xD64) = 0;
        *(s32*)(o + 0xD68) = 0;
        *(s32*)(o + 0xD74) = 0;
        *(s32*)(o + 0xD9C) = 1;
        *(s32*)(o + 0xD8C) = 0;
        *(s32*)(o + 0xD84) = 0;
        *(s32*)(o + 0x1060) = 2;
        *(s32*)(o + 0x10B4) = 0;
        *(s32*)(o + 0x10B0) = 0;
        *(u8*)(o + 0x10BC) = 0;
        *(s32*)(o + 0x10C0) = 0;
        for (u32 i = 0; i < 3; i++) *(s32*)(o + 0x10A4 + i * 4) = -1;
        func_0092AE20(o, 0);
        func_00278A30(o, *(f32*)(func_002EF640() + 0x24));
        func_00921BE0(o, 0);
        func_00921CA0(o, 1);
        func_00278B20(o, o + 0x998);
        func_00278B80(o, o + 0x9A4);
        func_008D0250(o + 0xCB0, func_008D0240(func_001F8A30(o + 0x530), D_00880F30));
        *(s32*)(o + 0xD5C) = func_00921850(o, o + 0xCB0);
        func_00278BB0(o, Q(D_00880F90, *(s32*)(o + 0xD5C)));
        func_00279180(o);
        func_0092AC70(o, D_0097FBC8);
    }
}
