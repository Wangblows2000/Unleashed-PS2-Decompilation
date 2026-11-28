#include "common.h"
class UnkVirt_001139B0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual int v7(); };
struct M { char pad[0xC]; f32 f; };
struct P { char pad[4]; M* m; };
struct T { char pad0[0x4C]; s32 k; char pad1[0x68-0x50]; P* p; };
extern UnkVirt_001139B0* D_00872CAC;
extern "C" s32 func_005160C0(void* a, f32 f, s32 b);
extern "C" s32 func_001139B0(T* t) {
    if (t->k == 8) return 0;
    return func_005160C0((char*)t + 0x160, t->p->m->f, D_00872CAC->v7()) == 0x10;
}
