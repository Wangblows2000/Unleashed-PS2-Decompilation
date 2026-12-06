#include "common.h"
extern "C" void func_001FA490(void* d, const void* s);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
struct M40 {
    f32 m[16];
    M40() {}
    M40(const M40& o) { func_001FA490(this, &o); }
};
class UnkVirt_008F7D70 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual const M40& v24();
};
extern "C" {
extern u8 D_009764D8[];
UnkVirt_008F7D70* func_00164070(void* p);
CVector_ENM_NIGH func_008F0CC0(void* o);
CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, void* b);
s32 func_008F0C30(void* o, const CVector_ENM_NIGH& v);
s32 func_008F1C20(void* o, s32 a, s32 b, s32 c);
void func_008F1C70(void* o);
CVector_ENM_NIGH func_001F9C90(const M40& m);
CVector_ENM_NIGH func_001F9CA0(const M40& m);
CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& a, f32 k);
CVector_ENM_NIGH func_008D0250(void* a, const CVector_ENM_NIGH& b);
void func_001F94D0(void* v, f32 k);
s32 func_008F1A90(void* o);
void func_008F0970(void* o, void* p);
}
extern "C" void EnmKillerBee_CStateAvoid_vfunc05_ENM_NIGH(u8* self) {
    UnkVirt_008F7D70* obj = func_00164070(self);
    u8* o = (u8*)obj;
    M40 m(obj->v24());
    CVector_ENM_NIGH d = func_008D2A00(func_008F0CC0(o), o + 0x520);
    *(s32*)(o + 0xA60) += func_008F1C20(o, *(s32*)(o + 0xA60), func_008F0C30(o, d), 0x8000);
    func_008F1C70(o);
    s32 st = *(s32*)(self + 0x5C);
    if (st == 0) {
        CVector_ENM_NIGH t = func_008D29B0(func_001F9C90(m), 7.0f);
        func_008D0250(o + 0xA90, t);
        if (*(f32*)(o + 0xA94) < 6.0f) *(f32*)(o + 0xA94) = 6.0f;
        *(s32*)(self + 0x5C) = 2;
    } else if (st == 1) {
        CVector_ENM_NIGH t = func_008D29B0(func_001F9CA0(m), 7.0f);
        func_008D0250(o + 0xA90, t);
        if (*(f32*)(o + 0xA94) < 6.0f) *(f32*)(o + 0xA94) = 6.0f;
        *(s32*)(self + 0x5C) = 2;
    } else if (st == 2) {
        func_001F94D0(o + 0xA90, 0.9f);
        if (*(f32*)(o + 0xA94) <= *(f32*)(o + 0xAF8)) *(s32*)(o + 0xA14) = 0;
        if (func_008F1A90(o)) {
            *(s32*)(o + 0xA14) = 0;
            *(s32*)(o + 0xA50) = 0;
            func_008F0970(o, D_009764D8);
        }
    }
}
