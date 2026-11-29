#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
struct W { f32 x, y, z, w; char pad[0x30]; };
struct Obj { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();  char pad[0x6C]; };
struct Unk164 { char pad[0x114]; void* p114; };
extern "C" Unk164* func_00164070(void*);
extern "C" C_0084A2C0 func_001842C0(void*);
extern "C" void func_001DC420(void*);
extern "C" C_0084A2C0 func_00183250(void*);
extern "C" void func_001859B0(void*, void*);
extern "C" C_0084A2C0 func_00188FA0(void*);
extern "C" C_0084A2C0 func_000DB420(void*, const C_0084A2C0&);
extern "C" s32 func_00167510(void*, void*, void*, s32);
extern "C" f32 func_00167660(void*);
extern "C" C_0084A2C0 func_0016F6D0(f32, void*);
extern "C" void func_00189070(void*, void*);
extern "C" void func_001FA410(W*, const C_0084A2C0&);
extern "C" void func_001F9F00(W*, f32);
extern "C" void func_0016EA50(void*, W*);
extern "C" void func_001856D0(void*, s32);
extern f32 D_00872EE8;
extern f32 D_0087010C;
extern f32 D_00870288;
extern "C" void func_001BA1C0(Obj* s1) {
    Unk164* s0 = func_00164070(s1);
    s1->v10();
    void* q; f32 w; f32 t;
    C_0084A2C0 c0 = func_001842C0(s0);
    W w80;
    func_001DC420(s0);
    {
        C_0084A2C0 c70 = func_00183250(s0);
        func_001859B0(s0, &c70);
    }
    {
        C_0084A2C0 c60 = func_00188FA0(s0);
        C_0084A2C0 c50 = func_000DB420((char*)s1 + 0x70, c60);
    }
    if (func_00167510(s0->p114, &q, &w, 0xCB)) t = w * func_00167660(q);
    else t = D_00872EE8;
    {
        C_0084A2C0 c40 = func_0016F6D0(t, (char*)((int)s1 + 0x70));
        func_00189070(s0, &c40);
    }
    func_001FA410(&w80, C_0084A2C0(0.0f, D_00870288, -0.5f));
    func_001F9F00(&w80, D_0087010C);
    func_0016EA50(s0, &w80);
    func_001856D0(s0, 0x26);
    func_001856D0(s0, 0x17);
}
