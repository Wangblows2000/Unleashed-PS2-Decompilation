#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 Vec;
class CC_001FA490 { public: f32 m[16]; CC_001FA490(const CC_001FA490& o); };
typedef CC_001FA490 Mtx;
struct Obj {
    char pad[0x60]; char m60[0x310 - 0x60]; char m310[0x360 - 0x310]; char m360[0x3A0 - 0x360]; Mtx m3A0;
    char pad2[0x420 - 0x3E0]; s32 n420; s32 n424; s32 n428; f32 f42C; char pad3[4]; f32 f434; char pad4[4]; s32 n43C;
    Vec v440; f32 f450; char pad5[0x478 - 0x454]; s32 n478;
};
extern "C" void func_0023AF90(Obj* p, s32 a, s32 b);
extern "C" s32 func_002AF780(void*, s32, void*, s32, s32);
extern "C" s32 func_0048ADA0(Obj* p, s32 n);
extern "C" Vec func_001F9D00(const Mtx* m);
extern "C" Vec func_000ED300(const Vec& a, const Vec& b);
extern "C" void func_001F9D70(Mtx* m, const Vec& v);
extern "C" Mtx func_001FA500(void* a, Mtx* b);
extern "C" void func_001F9EC0(Mtx* m, s32 a);
extern "C" void func_001FA090(Mtx* m, f32 x, f32 y, f32 z);
extern "C" void func_002AFA30(void* m, s32 h, Mtx* mt);
extern "C" void func_002AFBD0(void* m, s32 h);
extern "C" void func_0020EF40(void* a, void* b, f32 f);
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400(void*, s32);
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void* D_00873234;
extern s8 D_00872CEC;
extern u8 D_0087C600[];
extern u8 D_00898170[];
static inline void* FxMgr() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            __register_global_object(D_0087C600, (void*)func_002AF400, D_00898170);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
extern "C" void func_0048AAE0(Obj* self) {
    if (self->f42C < self->f434 || self->f434 < 0.0f) {
        if (self->n428) {
            func_0023AF90(self, self->n420, 1);
            if (self->n43C < 0) self->n43C = func_002AF780(FxMgr(), 0x67, 0, 0, 0);
            func_0048ADA0(self, 2);
            self->n478 = func_0048ADA0(self, 3);
            self->n428 = 0;
        }
        Mtx m(self->m3A0);
        func_001F9D70(&m, func_000ED300(func_001F9D00(&m), self->v440));
        Mtx w = func_001FA500(self->m360, &m);
        f32 s = 3.0f * (1.0f + (self->f450 - 0.5f));
        func_001F9EC0(&w, -0x4000);
        func_001FA090(&w, s, s, s);
        func_002AFA30(FxMgr(), self->n43C, &w);
        func_0020EF40(self->m310, self->m60, 1.0f);
    } else {
        func_0023AF90(self, self->n420, 0);
        if (self->n43C >= 0) {
            func_002AFBD0(FxMgr(), self->n43C);
            self->n43C = -1;
        }
        self->f42C = 0.0f;
        self->n428 = 1;
        self->n424 = 2;
    }
}
