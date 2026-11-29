#include "common.h"
extern "C" void func_001FA490(void* d, const void* s);
struct Mtx { char b[0x40]; Mtx(const void* s) { func_001FA490(this, s); } };
class UnkVirt_009002B0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
struct O : public UnkVirt_009002B0 {
    char pad20[0x4D0 - 0x20];
    char a4D0[0x700 - 0x4D0];
    s32 i700;
    s32 i704;
    char pad708[0x70C - 0x708];
    f32 f70C;
};
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_00983650[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_009005B0(O* o, f32 x);
void func_009003E0(O* o, f32 x);
void func_008FF730(O* o);
void func_00279180(O* o);
void func_002784C0(O* o);
void func_001FA090(Mtx* m, f32 x, f32 y, f32 z);
void func_002AFA30(void* mgr, s32 id, Mtx* m);
void func_0023B010(O* o, void* p);
}
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_00983650);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" void func_009002B0(O* o, f32 x) {
    func_009005B0(o, x);
    func_009003E0(o, x);
    func_008FF730(o);
    func_00279180(o);
    func_002784C0(o);
    Mtx m(o->v24());
    func_001FA090(&m, o->f70C, o->f70C, o->f70C);
    func_002AFA30(GetMgr(), o->i700, &m);
    func_0023B010(o, o->a4D0);
    if (o->i704 != 0) {
        if (++o->i704 > 2) {
            *(u16*)((char*)o + 4) |= 1;
        }
    }
}
