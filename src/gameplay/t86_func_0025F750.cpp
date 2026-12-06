#include "common.h"
class CO_0064FB80_0064FC40 { public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void* v5(void*);
    char pad[0x8C];
    CO_0064FB80_0064FC40(); ~CO_0064FB80_0064FC40(); };
class UnkVirt_0025F750 { public: virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(s32, s32, char*, const char*, s32); };
struct R25F750 { char pad[4]; u16 h4; s16 h6; };
struct Y25F750 { char b[0x10]; };
extern "C" UnkVirt_0025F750* D_00872F5C;
extern "C" void* D_00872F60;
extern "C" char D_007CA260[];
extern "C" char D_007CA290[];
extern "C" u8 D_0084F1E0[];
extern "C" char D_0082B1E0[];
extern "C" void func_00650090(CO_0064FB80_0064FC40*, void*, void*);
extern "C" s32 func_00657D30(CO_0064FB80_0064FC40*, void*);
extern "C" void hkErrStream_Construct2(Y25F750*, char*, s32);
extern "C" void func_00555C20(Y25F750*, const char*);
extern "C" void hkBaseObject_Construct36(Y25F750*, s32);
extern "C" R25F750* func_0064FFA0(CO_0064FB80_0064FC40*);
extern "C" void* func_00553B80(void*);
extern "C" s32 func_00654FF0(void*, void*, s32);
extern "C" s32 func_0025F750(void*, void* a, void* b, void*, void* c) {
    Y25F750 y;
    CO_0064FB80_0064FC40 x;
    char buf[0x200];
    func_00650090(&x, a, b);
    if (func_00657D30(&x, D_00872F60)) {
        hkErrStream_Construct2(&y, buf, 0x200);
        func_00555C20(&y, D_007CA260);
        D_00872F5C->v3(1, 0, buf, D_007CA290, 0x2D2);
        *(void**)&y = D_0084F1E0;
        hkBaseObject_Construct36(&y, 0);
    }
    R25F750* p = func_0064FFA0(&x);
    if (p->h4) p->h6++;
    CO_0064FB80_0064FC40* px = &x;
    s32 r = func_00654FF0(px->v5(func_00553B80(D_0082B1E0)), c, 0);
    return r;
}
