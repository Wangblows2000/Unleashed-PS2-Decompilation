#include "common.h"
struct Mgr { u32 d[4]; };
struct W { u32 d[4]; };
extern Mgr D_00874C40;
extern W D_008983E0;
extern Mgr* D_00872CC0;
extern s8 D_00872C34;
extern "C" char D_00802BB0[], D_00802BA8[];
class C { public: void func_004AC420(); void func_004ACF20(); void func_004AC0E0(); };
typedef void (C::*PM)();
struct St { PM a; PM b; void set(PM x, PM y) { a = x; b = y; } };
struct Nd { char p0[0x18]; s32 n18; char p1C[0xC]; Nd* p28; Nd* p2C; };
extern "C" int func_004CA980();
extern "C" void func_000E1670(Mgr* m);
extern "C" void func_000E16E0();
extern "C" void func_00539F80(Mgr* m, void (*d)(), W* b);
extern "C" char* func_000E19A0(Mgr* m);
extern "C" void* func_00364F90();
extern "C" u32 func_0036A120(void* p);
extern "C" void func_004AAAD0(char* a, Nd* n, int k);
extern "C" void func_004AAA70(f32 f, char* a, Nd* n);
extern "C" void func_004AC810(char* a, Nd* n);
extern "C" void func_004AB300(char* a, Nd* n, char* s, int k);
extern "C" void func_004AC7A0(char* a, Nd* n);
extern "C" void func_004AC760(char* a, Nd* n);
extern "C" void func_004AC750(int id, int z);
extern "C" f32 func_004AC740();
extern "C" void func_004AC420(char* s);
static inline Mgr* inst() {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(&D_00874C40);
            func_00539F80(&D_00874C40, func_000E16E0, &D_008983E0);
            D_00872C34 = 1;
        }
        D_00872CC0 = &D_00874C40;
    }
    return D_00872CC0;
}
extern "C" void func_004ACF20(char* self) {
    if (func_004CA980()) return;
    char* m = func_000E19A0(inst());
    if ((*(u32*)m & 0x20) || *(f32*)(m + 0x98) < -0.6f) {
        s32 cur = *(s32*)(self + 0x260) + *(s32*)(self + 0x264);
        if (*(s32*)(self + 0x25C) != cur) {
            if (cur < *(s32*)(self + 0x25C)) {
                s32 v = *(s32*)(self + 0x260) + 1;
                *(s32*)(self + 0x260) = v;
                if (*(s32*)(self + 0x258) < v) *(s32*)(self + 0x258) = v;
            }
            Nd* nd = *(Nd**)(self + 0x50C);
            s32 k = nd->n18;
            if (k >= (s32)((func_0036A120(func_00364F90()) & 0xFFFF) + 0xE)) {
                Nd* nx = nd->p2C;
                *(Nd**)(self + 0x50C) = nx;
                func_004AAA70((f32)0x247, self + 0x268, nx);
                (*(Nd**)(self + 0x50C))->n18 = (func_0036A120(func_00364F90()) & 0xFFFF) + 0xF;
            } else {
                Nd* nx = nd->p2C;
                *(Nd**)(self + 0x50C) = nx;
                func_004AAAD0(self + 0x268, nx, nx->p28->n18 + 1);
                func_004AAA70((f32)0x247, self + 0x268, *(Nd**)(self + 0x50C));
                func_004AC810(self + 0x268, *(Nd**)(self + 0x50C));
                func_004AB300(self + 0x268, *(Nd**)(self + 0x50C), D_00802BB0, 1);
            }
            func_004AB300(self + 0x268, *(Nd**)(self + 0x508), D_00802BA8, 1);
            func_004AC7A0(self + 0x268, *(Nd**)(self + 0x508));
            func_004AC760(self + 0x268, *(Nd**)(self + 0x508));
            *(Nd**)(self + 0x508) = (*(Nd**)(self + 0x508))->p2C;
            *(Nd**)(self + 0x510) = (*(Nd**)(self + 0x510))->p2C;
            *(Nd**)(self + 0x514) = (*(Nd**)(self + 0x514))->p2C;
            func_004AC750(0xA04A9, 0);
            *(s32*)(self + 0x54C) = 0;
            *(f32*)(self + 0x550) = func_004AC740() / 6.0f;
            func_004AC420(self);
            ((St*)(self + 0x598))->set(&C::func_004AC420, &C::func_004ACF20);
        }
    } else {
        ((St*)(self + 0x598))->a = &C::func_004AC0E0;
    }
}
