#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001F94C0(void* d);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 Vec;
class CC_001FA490 { public: f32 m[16]; CC_001FA490(const CC_001FA490& o); };
typedef CC_001FA490 Mtx;
struct T20 { f32 a; char pad[16]; };
extern "C" T20 D_00767618[];
extern "C" Mtx D_007C2DE0;
extern "C" s32 D_00872F48;
extern "C" s32 D_00872FAC;
struct Obj { char pad[0xC0]; char mC0[0xE0]; s32 n1A0; char pad2[0x1FC - 0x1A4]; s32 n1FC; s32 n200; };
extern "C" Vec func_001F9D00(void* p);
extern "C" Vec func_000ED2F0(const Vec& a, const Vec& b);
extern "C" void* func_001ECFA0(s32 a);
extern "C" s32 func_001F2790(void* p, Vec* a, Vec* b, Vec* c, Vec* d, s32 e);
extern "C" void func_001FA0D0(Mtx* m, f32 x, f32 y, f32 z);
extern "C" void func_001FA0B0(Mtx* m, const Vec& v);
extern "C" void func_001FA090(Mtx* m, f32 x, f32 y, f32 z);
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400(void*, s32);
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" s32 func_002AF780(void*, s32, Mtx*, s32, s32);
extern "C" void* D_00873234;
extern s8 D_00872CEC;
extern u8 D_0087C600[];
extern u8 D_00898750[];
static inline void* FxMgr() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            __register_global_object(D_0087C600, (void*)func_002AF400, D_00898750);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
extern "C" void func_004D3900(Obj* self) {
    Vec a;
    Vec b;
    Vec c = func_001F9D00(self->mC0);
    Vec d = func_000ED2F0(func_001F9D00(self->mC0), Vec(0.0f, 0.29999998f + D_00767618[self->n1A0].a, 0.0f));
    if (func_001F2790(func_001ECFA0(D_00872F48), &a, &b, &c, &d, D_00872FAC)) {
        Mtx m(D_007C2DE0);
        func_001FA0D0(&m, 0.0f, -D_00767618[self->n1A0].a, 0.0f);
        func_001FA0B0(&m, func_001F9D00(self->mC0));
        if (self->n1FC) {
            if (++self->n200 < 8) return;
            self->n200 = 0;
            func_001FA090(&m, 3.0f, 3.0f, 3.0f);
            func_002AF780(FxMgr(), 0x12, &m, 0, 1);
        } else {
            self->n1FC = 1;
            func_001FA090(&m, 2.0f, 2.0f, 2.0f);
            func_002AF780(FxMgr(), 0x17, &m, 0, 1);
        }
    } else {
        self->n1FC = 0;
    }
}
