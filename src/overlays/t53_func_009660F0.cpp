#include "common.h"
extern "C" void func_001F9760(void* out, const void* in);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(const void* in) { func_001F9760(this, in); }
    virtual ~CVector_ENM_NIGH() {}
};
struct M { char b[0x40]; };
extern "C" void func_001FA490(void* m, void* p);
struct MD { char b[0x40]; MD(void* p) { func_001FA490(this, p); } };
class UnkVirt_009660F0 {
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
extern "C" {
extern u8 D_00981710[];
extern u8 D_009816B8[];
extern u8 D_009816C8[];
u8* func_00164070(void* p);
f32* func_00164090(void* p);
void func_0095FC10(void* o);
s32 func_0039CCF0(s32 h, void* name, M* out, MD* in);
CVector_ENM_NIGH func_001F9D00(M* m);
void func_0034EF60(void* o, const CVector_ENM_NIGH& v, void* p, s32 a, s32 b, f32 k);
CVector_ENM_NIGH func_0095ED10(void* o);
CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const void* b);
void func_0095F4D0(void* o, const CVector_ENM_NIGH& v, s32 a);
void func_00278B40(void* o, CVector_ENM_NIGH* v);
void func_0095F6F0(void* o, s32 a, s32 b, s32 c, f32 k);
s32 func_00278A50(void* o);
void func_0095F2E0(void* o, s32 a);
void func_0039C070(s32 h, f32 k);
s32 func_0095F380(void* o);
void func_0095E930(void* o, void* p);
}
extern "C" void EnmReckLess_CStateReleased_vfunc05_ENM_NIGH(u8* self) {
    s32 flag;
    u8* o = func_00164070(self);
    flag = 0;
    *(f32*)(self + 0x5C) = *(f32*)(self + 0x5C) + 0.016666668f * *func_00164090(self);
    if (*(f32*)(self + 0x5C) > 0.15f) {
        if (*(s32*)(o + 0xB34) != 0) func_0095FC10(o);
    }
    if (*(s32*)(o + 0xA44) != 0) {
        if (*(s32*)(o + 0xA24) != 0) *(s32*)(o + 0xA44) = 0;
        M m;
        MD md(((UnkVirt_009660F0*)o)->v24());
        if (func_0039CCF0(*(s32*)(o + 0x594), D_00981710, &m, &md)) {
            func_0034EF60(o, func_001F9D00(&m), o + 0xA90, -1, -1, 1.0f);
        }
    }
    switch (*(s32*)(self + 0x64)) {
    case 0: {
        CVector_ENM_NIGH p(o + 0x520);
        CVector_ENM_NIGH e = func_0095ED10(o);
        func_0095F4D0(o, func_008D2A00(e, &p), 0x7FFF);
        func_00278B40(o, &p);
        func_0095F6F0(o, 0x1A, 1, 1, 1.0f);
        flag = 1;
        *(f32*)(o + 0xB1C) = 1.0f;
        break;
    }
    case 1:
        func_0095F4D0(o, func_008D2A00(func_0095ED10(o), o + 0x520), 0x7FFF);
        *(s32*)(o + 0xA30) = 0;
        if (func_00278A50(o)) {
            func_0095F6F0(o, 0x19, 0, 1, 1.0f);
        } else {
            func_0095F6F0(o, 10, 0, 0, 0.2f);
        }
        *(s32*)(self + 0x64) = 10;
        break;
    case 2:
        if (*(s32*)(o + 0xA24) != 0) {
            func_0095F2E0(o, 0);
            func_0095F4D0(o, func_008D2A00(func_0095ED10(o), o + 0x520), 0x7FFF);
            func_0095F6F0(o, 8, 0, 1, 1.0f);
            if (*(s32*)(o + 0xC04) != 6 && *(s32*)(o + 0xC04) != 4) {
                func_0039C070(*(s32*)(o + 0x594), 45.0f);
            }
            *(s32*)(self + 0x64) = 3;
        }
        break;
    case 3:
        if (func_0095F380(o)) {
            func_0095F6F0(o, 0x19, 0, 1, 1.0f);
            *(s32*)(self + 0x64) = 10;
        }
        break;
    case 10:
        if (func_0095F380(o)) flag = 1;
        break;
    }
    if (flag) {
        if (func_00278A50(o)) {
            func_0095E930(o, D_009816B8);
        } else {
            func_0095E930(o, D_009816C8);
        }
    }
}
