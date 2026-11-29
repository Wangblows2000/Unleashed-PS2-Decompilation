#include "common.h"
class C_00866548 {
public:
    f32 x, y, z;
    virtual ~C_00866548() {}
};
struct M40 { char b[0x40]; };
class UnkVirt_00913A60 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_00983710[];
extern char D_00979048[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* mgr, s32 a, M40* m, s32 b, s32 c);
s32 func_002AF860(void* m, s32 id);
void func_002AFBD0(void* m, s32 id);
void func_001FA490(M40* d, const void* s);
C_00866548 func_001F9D00(const M40* m);
C_00866548 func_001F9C80(const M40* m);
C_00866548 func_001F9CF0(const M40* m);
C_00866548 func_008D29B0(const C_00866548& a, f32 k);
C_00866548 func_008D1D10(const C_00866548& a, const C_00866548& b);
void func_001F9D70(M40* m, const C_00866548& v);
s32 func_0039CCF0(void* a, const char* n, M40* out, void* m);
}
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_00983710);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" void func_00913A60(UnkVirt_00913A60* o, s32 kind, s32 op) {
    u8* p = (u8*)o;
    if (kind == 0) {
        M40 m;
        func_001FA490(&m, o->v24());
        C_00866548 a = func_001F9C80(&m);
        C_00866548 b = func_001F9D00(&m);
        func_001F9D70(&m, func_008D1D10(b, func_008D29B0(a, 4.5f)));
        func_002AF780(GetMgr(), 0x35, &m, 0, 1);
    } else if (kind == 1) {
        if (op == 1) {
            M40 mm;
            func_0039CCF0(*(void**)(p + 0xD68), D_00979048, &mm, p + 0xEE0);
            *(s32*)(p + 0x1110) = func_002AF780(GetMgr(), 0x36, &mm, 0, 1);
        } else if (op == 2) {
            if (func_002AF860(GetMgr(), *(s32*)(p + 0x1110))) {
                func_002AFBD0(GetMgr(), *(s32*)(p + 0x1110));
                *(s32*)(p + 0x1110) = -1;
            }
        }
    } else if (kind == 2) {
        if (op == 1) {
            M40 m2;
            func_001FA490(&m2, o->v24());
            func_001F9D70(&m2, func_008D1D10(func_001F9D00(&m2), func_008D29B0(func_001F9CF0(&m2), 1.0f)));
            *(s32*)(p + 0x1114) = func_002AF780(GetMgr(), 0x3A, &m2, 0, 1);
        } else if (op == 2) {
            if (func_002AF860(GetMgr(), *(s32*)(p + 0x1114))) {
                func_002AFBD0(GetMgr(), *(s32*)(p + 0x1114));
                *(s32*)(p + 0x1114) = -1;
            }
        }
    }
}
