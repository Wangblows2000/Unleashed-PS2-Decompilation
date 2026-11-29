#include "common.h"
struct Mtx { char b[0x40]; };
extern "C" void func_001FA490(void* m, const void* p);
struct MD { char b[0x40]; MD(const void* p) { func_001FA490(this, p); } MD(const Mtx& m) { func_001FA490(this, &m); } };
class UnkVirt_008D4DF0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void* v24();
};
struct G8D4DF0 { s32 u0; s32 u4; };
extern "C" s32 D_008713BC;
extern "C" u16 D_0087F838[];
extern "C" char D_00972C58[];
extern "C" u8 D_00983290[];
extern "C" u8 D_00983280[];
extern "C" void* D_00873234;
extern "C" s8 D_00874144;
extern "C" G8D4DF0* func_00212E80(s32 id);
extern "C" void func_001F94D0(void* v, f32 s);
extern "C" void func_002C5D30(s32 id, void* p, s32 a, s32 b, f32 c);
extern "C" void func_00278870(void* o, f32 f);
extern "C" Mtx func_001FA3D0(f32 x, f32 y, f32 z);
extern "C" s32 func_0039CCF0(void* p, const char* n, Mtx* out, MD* in);
extern "C" Mtx func_001FA500(const Mtx* a, const MD* b);
extern "C" void func_002AF3C0(void* p);
extern "C" void func_002AF400(void* p, s32 a);
extern "C" void func_00539F80(void* o, void* d, void* r);
extern "C" s32 func_002AF780(void* m, s32 a, Mtx* b, s32 c, s32 d);
inline void* GetMgr() {
    if (D_00873234 == 0) {
        if (D_00874144 == 0) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_00983280);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" void func_008D4DF0(UnkVirt_008D4DF0* s) {
    char* b = (char*)s;
    if (*(u32*)(b + 0xA48) != 0 && func_00212E80(*(s32*)(b + 0xA6C))->u4 > 0) {
        func_001F94D0(b + 0xCC0, 0.4f);
        if (D_008713BC) func_002C5D30(0xA1CAE, b + 0x520, 0, 0, 0.0f);
        f32 f = (f32)*(u32*)(b + 0xA48);
        if (D_0087F838[0] == 0x14) f = 0.0f;
        func_00278870(s, f);
        *(u32*)(b + 0xA48) = 0;
        Mtx d;
        MD a(s->v24());
        MD c(func_001FA3D0(2.0f, 2.0f, 2.0f));
        if (func_0039CCF0(*(void**)(b + 0x594), D_00972C58, &d, &a)) {
            func_001FA490(&d, &func_001FA500(&d, &c));
            func_002AF780(GetMgr(), 3, &d, 0, 1);
        }
    }
}
