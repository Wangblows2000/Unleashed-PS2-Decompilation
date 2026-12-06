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
class UnkVirt_00949990 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual M40* v24();
};
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_00983980[];
extern u8 D_0097F648[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* mgr, s32 a, M40* m, s32 b, s32 c);
u8* func_00164070(void* s);
f32* func_00164090(void* s);
V func_00922820(u8* o);
V func_008D2A00(const V& a, const V& b);
void func_009217F0(u8* o, const V& v, s32 n);
void func_0091D790(u8* o, s32 a, s32 b, s32 c, s32 d, f32 f);
void func_0091D960(u8* o, s32 a);
s32 func_00922910(u8* o);
f32 func_00922960(u8* o, V v);
void func_00922D30(void* p, s32 a, s32 b, s32 c);
void func_00921CA0(void* p, s32 a);
void func_0091CB80(u8* o, void* p);
u8* func_002EF9B0();
}
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_00983980);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" void EnmCureMaster_CStateAttack_vfunc05_ENM_NIGH(u8* self) {
    u8* o = func_00164070(self);
    V t = func_00922820(o);
    *(f32*)(o + 0xCD0) *= 0.9f;
    *(f32*)(o + 0xCD8) *= 0.9f;
    s32 st = *(s32*)(self + 0x5C);
    if (st == 0) {
        func_009217F0(o, func_008D2A00(t, *(V*)(o + 0x520)), (s32)*(f32*)(func_002EF9B0() + 0x14));
        if (func_00922910(o)) {
            func_0091D960(o, 1);
            *(f32*)(o + 0xD54) = *(f32*)(func_002EF9B0() + 0x3C);
            f32 d = func_00922960(o, t);
            if (d > 4.0f) {
                *(f32*)(o + 0xCD0) = 13.0f * *(f32*)(o + 0xCB0);
                *(f32*)(o + 0xCD8) = 13.0f * *(f32*)(o + 0xCB8);
            } else if (d > 3.0f) {
                *(f32*)(o + 0xCD0) = 10.0f * *(f32*)(o + 0xCB0);
                *(f32*)(o + 0xCD8) = 10.0f * *(f32*)(o + 0xCB8);
            } else if (d > 2.0f) {
                *(f32*)(o + 0xCD0) = 8.0f * *(f32*)(o + 0xCB0);
                *(f32*)(o + 0xCD8) = 8.0f * *(f32*)(o + 0xCB8);
            } else if (d > 1.0f) {
                *(f32*)(o + 0xCD0) = 4.0f * *(f32*)(o + 0xCB0);
                *(f32*)(o + 0xCD8) = 4.0f * *(f32*)(o + 0xCB8);
            } else {
                *(f32*)(o + 0xCD0) = 2.0f * *(f32*)(o + 0xCB0);
                *(f32*)(o + 0xCD8) = 2.0f * *(f32*)(o + 0xCB8);
            }
            *(s32*)(o + 0xD80) = 1;
            func_0091D790(o, 5, 0, 0, 0, 0.2f);
            *(s32*)(self + 0x5C) = 10;
        }
    } else if (st == 10) {
        func_009217F0(o, func_008D2A00(t, *(V*)(o + 0x520)), (s32)*(f32*)(func_002EF9B0() + 0x14));
        if (4.0f < *(f32*)(*(u8**)(o + 0x594) + 0x110)) {
            func_00922D30(o, 0x133AE, 0, -1);
            func_002AF780(GetMgr(), 0x44, ((UnkVirt_00949990*)o)->v24(), 0, 1);
            *(s32*)(self + 0x5C) = 1;
        }
    } else if (st == 1) {
        func_009217F0(o, func_008D2A00(t, *(V*)(o + 0x520)), (s32)*(f32*)(func_002EF9B0() + 0x14));
        if (func_00922910(o)) {
            *(s32*)(o + 0xD80) = 0;
            func_0091D790(o, 6, 0, 0, 0, 0.2f);
            *(s32*)(self + 0x5C) = 2;
        }
    } else if (st == 2) {
        if (func_00922910(o)) {
            func_0091D790(o, 0x1C, 1, 0, 0, 0.2f);
            *(s32*)(self + 0x5C) = 3;
        }
    } else if (st == 3) {
        *(f32*)(self + 0x60) += 0.016666668f * *func_00164090(self);
        if (func_00922910(o) && *(f32*)(self + 0x60) > *(f32*)(func_002EF9B0() + 0x3C)) {
            func_00921CA0(o, 0);
            func_0091D790(o, 0x1C, 1, 0, 0, 0.2f);
            func_0091CB80(o, D_0097F648);
            return;
        }
    }
}
