#include "common.h"
struct T { void* cam; };
struct O { char pad[0x1CC]; char m1CC[0x210 - 0x1CC]; void* p210; char pad2[0x240 - 0x214]; char m240[0x2E4 - 0x240]; char m2E4[0x18]; char m2FC[0x5C0 - 0x2FC]; u8 b5C0; char pad3[0x618 - 0x5C1]; u8 b618; u8 b619; char pad4; u8 b61B; char pad5[0x654 - 0x61C]; f32 f654; };
struct S { char pad[4]; O* o; };
extern "C" f32 D_008709B0;
extern "C" void func_000F6200(void* c);
extern "C" void func_004BD160(void* p);
extern "C" int func_00216E60(void* p);
extern "C" void func_00218440(void* p, f32 k);
extern "C" f32 func_0067B168();
extern "C" void func_002184A0(void* p, f32 a, f32 b, f32 c);
struct St { char b[0x10]; };
extern "C" St* D_00872C64;
extern "C" s8 D_00872C54;
extern "C" St D_008771D0;
extern "C" char D_00898420[];
extern "C" void func_000D2F60(St* s);
extern "C" void func_000D2F90(St* s);
extern "C" void* __register_global_object(void* o, void* d, void* n);
extern "C" void func_000D3120(St* s, int n);
extern "C" s32 D_008738EC, D_008738FC, D_008738F4, D_00873908;
extern "C" void func_004BD900();
extern "C" void func_004BDC90();
extern "C" void func_004BD9B0();
extern "C" void func_004BE1F0();
extern "C" void func_004AF560(O* o);
extern "C" void func_004AF450(O* o);
static inline St* Get() {
    if (!D_00872C64) {
        if (!D_00872C54) {
            func_000D2F60(&D_008771D0);
            __register_global_object(&D_008771D0, (void*)func_000D2F90, D_00898420);
            D_00872C54 = 1;
        }
        D_00872C64 = &D_008771D0;
    }
    return D_00872C64;
}
static inline void* Cam(S* s) { T* t = **(T***)s->o; return t ? t->cam : 0; }
extern "C" void func_004AEE90(S* s) {
    if (Cam(s)) func_000F6200(Cam(s));
    if (!s->o->b61B) {
        if (s->o->b5C0) func_004BD160(s->o->m2FC);
        if (func_00216E60(s->o->m2E4)) {
            func_00218440(s->o->m2E4, D_008709B0);
            func_002184A0(s->o->m2E4, 1.17549435e-38f, 3.40282347e+38f, func_0067B168());
        }
        if (func_00216E60(s->o->m1CC)) {
            func_00218440(s->o->m1CC, D_008709B0);
            func_002184A0(s->o->m1CC, 1.17549435e-38f, 3.40282347e+38f, func_0067B168());
        }
    }
    func_000D3120(Get(), 11);
    if (!s->o->b61B) {
        if (func_00216E60(s->o->m240)) {
            func_00218440(s->o->m240, D_008709B0);
            func_002184A0(s->o->m240, 1.17549435e-38f, 3.40282347e+38f, func_0067B168());
        }
    } else {
        if (func_00216E60(s->o->m2E4)) {
            func_00218440(s->o->m2E4, D_008709B0);
            func_002184A0(s->o->m2E4, 1.17549435e-38f, 3.40282347e+38f, func_0067B168());
        }
    }
    if (!s->o->b61B) {
        if (s->o->p210) {
            func_00218440(s->o->p210, D_008709B0);
            func_002184A0(s->o->p210, 1.17549435e-38f, 3.40282347e+38f, func_0067B168());
        }
    }
    if (D_008738EC) func_004BD900();
    if (D_008738FC) func_004BDC90();
    if (D_008738F4) func_004BD9B0();
    if (D_00873908) func_004BE1F0();
    O* o = s->o;
    if (o->b619 && o->f654) func_004AF560(o);
    else if (o->b618 || o->f654) func_004AF450(o);
}
