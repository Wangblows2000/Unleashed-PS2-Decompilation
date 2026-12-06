#include "common.h"
class UnkVirt_00963570 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
struct O : public UnkVirt_00963570 {
    u8 p20[0x9F8 - 0x20];
    f32 f9F8;
    s32 i9FC;
    s32 iA00;
    u8 pA04[0xA24 - 0xA04];
    s32 iA24;
    u8 pA28[0xA90 - 0xA28];
    u8 mA90[0xB1C - 0xA90];
    f32 fB1C;
};
struct T { u8 p0[0x5C]; s32 i5C; };
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_00983A40[];
extern char D_009816A8[];
extern char D_009816B0[];
extern char D_009816B8[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* mgr, s32 a, void* m, s32 b, s32 c);
O* func_00164070(void* p);
void func_001F94D0(void* v, f32 k);
void func_0095F6F0(O* o, s32 a, s32 b, s32 c, f32 k);
void func_0095F0F0(O* o, s32 a);
f32 func_0095F940(O* o);
s32 func_0095F380(O* o);
s32 func_0095F680(O* o);
void func_0095E930(O* o, const char* n);
}
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_00983A40);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" void EnmReckLess_CStateSpawn_vfunc05_ENM_NIGH(T* self) {
    O* o = func_00164070(self);
    if (self->i5C == 0) {
        func_001F94D0(o->mA90, 0.92f);
        if (o->iA24) {
            func_002AF780(GetMgr(), 0x16, o->v24(), 0, 1);
            if (o->iA00 == 0) {
                func_0095F6F0(o, 0x1A, 0, 0, 0.2f);
                o->fB1C = 1.0f;
                o->fB1C = 1.0f;
            } else if (o->iA00 == 1) {
                func_0095F6F0(o, 3, 0, 0, 0.2f);
            }
            self->i5C = 100;
        }
    } else if (self->i5C == 1) {
        if (o->iA24) {
            func_002AF780(GetMgr(), 0x16, o->v24(), 0, 1);
            if (o->iA00 == 0) {
                func_0095F6F0(o, 0x1A, 0, 0, 0.2f);
                o->fB1C = 1.0f;
            } else if (o->iA00 == 1) {
                func_0095F6F0(o, 3, 0, 0, 0.2f);
            }
            self->i5C = 100;
        }
    } else if (self->i5C == 100) {
        func_0095F0F0(o, 0);
        if ((u32)(o->i9FC - 1) < 2) {
            if (func_0095F940(o) < o->f9F8) {
                func_0095E930(o, D_009816A8);
            } else {
                func_0095E930(o, D_009816B0);
            }
        } else if (func_0095F380(o)) {
            if (func_0095F680(o)) {
                if (func_0095F940(o) < o->f9F8) {
                    func_0095E930(o, D_009816A8);
                } else {
                    func_0095E930(o, D_009816B0);
                }
            } else {
                func_0095E930(o, D_009816B8);
            }
        }
    }
}
