#include "common.h"
class UnkVirt_002C38C0 { public: char pad[8]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual int v7(s8);
 virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual int v13(s8, int); virtual void v14(); virtual void v15(s8, int); };
extern "C" UnkVirt_002C38C0* func_002C3480(void*);
extern "C" void func_002C3A80(void*, int);
extern "C" void func_002C38B0(void*, int, int);
extern "C" void func_002C3340(int);
extern "C" void func_002C39D0(void*, int);
extern "C" int func_00681AF0(int);
extern "C" int func_00681890(void*, int);
struct T { char p0[0x20]; s8 b20; char p1[3]; int f24; char p2[0x194 - 0x28]; int f194; };
extern "C" void func_002C38C0(T* t, int a) {
    if (func_00681AF0(a)) {
        if (func_00681890((char*)t + 0x194, a)) {
            func_002C39D0(t, a);
            UnkVirt_002C38C0* o = func_002C3480(t);
            if (o) {
                if (!o->v7(t->b20)) func_002C3A80(t, 0);
                if (!(t->f24 & 0x30)) func_002C38B0(t, 2, 2);
                o->v15(t->b20, a);
                func_002C39D0(t, a);
                func_002C3340(o->v13(t->b20, 2));
            }
        }
    }
}
