#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
class UnkVirt_28DEE0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(void*); };
class UnkVirt_000D1950 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(int); };
class UnkObj_000D1950 : public UnkVirt_000D1950 { public: int pad[3]; int f10; int f14; };
extern "C" u8 D_0084A0F0[];
extern S509 D_00877240;
extern W19B D_00877228;
extern S509* D_00873C08;
extern s8 D_00872C60;
extern int D_00815CA0[];
extern "C" void func_00509170(S509*);
extern "C" void func_005091C0();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" void func_005095F0(S509*, int*);
extern "C" void func_000D1CA0();
extern "C" void func_00280180(void*, int);
extern "C" UnkVirt_28DEE0* func_0028DEE0();
extern "C" UnkObj_000D1950* func_000D1950(UnkObj_000D1950* t, s16 n) {
    if (t) {
        *(void**)t = D_0084A0F0;
        if (!D_00873C08) {
            if (!D_00872C60) {
                func_00509170(&D_00877240);
                func_00539F80(&D_00877240, func_005091C0, &D_00877228);
                D_00872C60 = 1;
            }
            D_00873C08 = &D_00877240;
        }
        func_005095F0(D_00873C08, &t->f14);
        t->f14 = D_00815CA0[0];
        t->v7(t->f10);
        func_000D1CA0();
        func_00280180(t, 0);
        if (n > 0) func_0028DEE0()->v4(t);
    }
    return t;
}
