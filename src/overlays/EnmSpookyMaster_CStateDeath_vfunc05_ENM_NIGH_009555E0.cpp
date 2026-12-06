#include "common.h"
class UnkVirt_009555E0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
struct Mtx { char b[0x40]; };
struct Q2 { f32 x, y, z, w; };
struct Prm { u8 pad[0x24]; f32 f24; u8 pad28[4]; f32 f2C; };
extern "C" {
extern f32 D_0087006C;
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_009839C0[];
extern u8 D_00880F30[];
extern u8 D_00880F90[];
extern u8 D_00980150[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* mgr, s32 a, Mtx* m, s32 b, s32 c);
u8* func_00164070(void* p);
f32* func_00164090(void* p);
Prm* func_002EF2E0();
s32 func_00922910(u8* o);
void func_001FA490(Mtx* d, void* s);
void func_00405E10(Mtx* m);
void func_001FA0A0(Mtx* m);
void func_001F9D70(Mtx* d, void* v);
void func_0041B9C0(s32 a, void* p, s32 b, s32 c, s8 d);
s32 func_00922D30(u8* o, s32 a, s32 b, s32 c);
s32 func_003BFB10(void* p);
void func_002F9530(u8* o);
void func_00921350(u8* o);
void func_00921CA0(u8* o, s32 a);
void func_00278A30(u8* o, f32 k);
void func_00925240(u8* o, s32 a);
void func_00921BE0(u8* o, s32 a);
void func_00278B20(u8* o, void* v);
void func_00278B80(u8* o, void* q);
Mtx func_001F8A30(void* p);
CVector_ENM_NIGH func_008D0240(const Mtx& m, void* v);
CVector_ENM_NIGH func_008D0250(void* a, const void* b);
s32 func_00921850(u8* o, void* p);
Q2 func_001F8AC0(void* axis, s32 a);
void func_00278BB0(u8* o, const Q2& q);
void func_00279180(u8* o);
void func_00925050(u8* o, void* p);
}
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_009839C0);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" void EnmSpookyMaster_CStateDeath_vfunc05_ENM_NIGH(u8* self) {
    u8* o = func_00164070(self);
    f32 d = D_0087006C * *func_00164090(self);
    s32 st = *(s32*)(self + 0x5C);
    if (st == 0) {
        *(f32*)(self + 0x60) = *(f32*)(self + 0x60) + d;
        if (!(*(f32*)(self + 0x60) <= func_002EF2E0()->f2C) || *(s32*)(o + 0xDA8) != 0) {
            if (*(s32*)(self + 0x5C) <= 0) {
                *(s32*)(self + 0x5C) = 1;
                return;
            }
        }
        if (func_00922910(o)) {
            if (*(s32*)(o + 0xD78) != 0) *(s32*)(self + 0x5C) = 1;
        }
    } else if (st == 1) {
        if (*(s32*)(o + 0xA24) == 1) {
            Mtx t;
            func_001FA490(&t, ((UnkVirt_009555E0*)o)->v24());
            func_00405E10(&t);
        }
        Mtx m;
        func_001FA0A0(&m);
        func_001F9D70(&m, o + 0x520);
        func_002AF780(GetMgr(), 0x2A, &m, 0, 1);
        func_0041B9C0(0x10, o + 0x520, *(s32*)(o + 0x9D4), 0, *(s8*)(o + 0xA66));
        *(s32*)(o + 0xD64) = 0;
        func_00922D30(o, 0x11CAE, 0, -1);
        *(s32*)(self + 0x5C) = 2;
    } else if (st == 2) {
        if (*(s32*)(o + 0xD30) == 0) {
            if (func_003BFB10(*(void**)(o + 0xFCC)) == 0) {
                if (*(s32*)(o + 0x9F0) != 0) func_002F9530(o);
                func_00921350(o);
                *(u16*)(o + 4) |= 1;
            } else {
                func_00921CA0(o, 6);
                *(s32*)(o + 0xDA4) = 1;
            }
        } else {
            if (*(s32*)(o + 0xD30) > 0) *(s32*)(o + 0xD30) = *(s32*)(o + 0xD30) - 1;
            if (*(s32*)(o + 0xC4) != 0) *(u8*)(o + 0xD20) = 1;
            *(s32*)(o + 0xD64) = 0;
            *(s32*)(o + 0xD68) = 0;
            *(s32*)(o + 0xD74) = 0;
            *(s32*)(o + 0xD9C) = 1;
            *(s32*)(o + 0xD8C) = 0;
            *(s32*)(o + 0xDA4) = 0;
            func_00278A30(o, func_002EF2E0()->f24);
            func_00925240(o, 0);
            func_00921BE0(o, 0);
            func_00921CA0(o, 0);
            func_00278B20(o, o + 0x998);
            func_00278B80(o, o + 0x9A4);
            func_008D0250(o + 0xCB0, &func_008D0240(func_001F8A30(o + 0x530), D_00880F30));
            *(s32*)(o + 0xD5C) = func_00921850(o, o + 0xCB0);
            func_00278BB0(o, func_001F8AC0(D_00880F90, *(s32*)(o + 0xD5C)));
            func_00279180(o);
            func_00925050(o, D_00980150);
        }
    }
}
