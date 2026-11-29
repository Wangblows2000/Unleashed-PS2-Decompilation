#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct Vt { virtual void v0(); virtual void v1(); virtual void* v2(); virtual f32 v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(void*, s32, s32, s32); virtual void v13(); virtual void v14(); virtual void v15();  };
struct A170 { char pad[0x170]; void* p170; };
struct Args { char pad[0x10]; s32 f10, f14, f18; s32* p1c; };
extern "C" Vt* func_001D8920(void*);
extern "C" C_0084A2C0 func_0016DE60(void*);
extern "C" C_0084A2C0 func_001835D0(void*);
extern "C" C_0084A2C0 func_00190210(void*);
extern "C" C_0084A2C0 func_000DB420(s32, const C_0084A2C0&);
extern "C" s32 func_001C6420(A170* a, Args* b) {
    Args* s0 = b;
    Vt* s2;
    void* s1 = a->p170;
    s2 = func_001D8920(s1);
    if (s2 == 0) {
        { C_0084A2C0 t1 = func_0016DE60(s1);
        C_0084A2C0 r1 = func_000DB420(s0->f10, t1); }
        { C_0084A2C0 t2 = func_001835D0(s1);
        C_0084A2C0 r2 = func_000DB420(s0->f14, t2); }
        { C_0084A2C0 t3 = func_00190210(s1);
        C_0084A2C0 r3 = func_000DB420(s0->f18, t3); }
        *s0->p1c = 0x40000000;
        return 0;
    }
    void* t = s2->v2();
    s2->v12(t, s0->f10, s0->f14, s0->f18);
    f32 f = s2->v3();
    *(f32*)s0->p1c = f;
    return 1;
}
