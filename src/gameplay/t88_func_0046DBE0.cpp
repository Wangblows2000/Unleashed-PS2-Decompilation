#include "common.h"
struct W { u32 d[4]; };
struct T { u32 d[8]; };
extern T D_00874C40;
extern W D_00897EB0;
extern T* D_00872CC0;
extern s8 D_00872C34;
extern "C" void func_000E1670(T*);
extern "C" void func_000E16E0();
extern "C" void func_00539F80(T* m, void (*d)(), W* b);
struct Fl { u32 x0; u32 x4; u32 x8; };
extern "C" Fl* func_000E19A0(T*);
inline T* inst() {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(&D_00874C40);
            func_00539F80(&D_00874C40, func_000E16E0, &D_00897EB0);
            D_00872C34 = 1;
        }
        D_00872CC0 = &D_00874C40;
    }
    return D_00872CC0;
}
struct S {
    char pad[0x2C];
    u8 f0 : 1; u8 f1 : 1; u8 f2 : 1; u8 f3 : 1; u8 f4 : 1; u8 f5 : 1; u8 f6 : 1; u8 f7 : 1;
    bool busy() {
        if (f6 || f2 || f3 || f4 || f5) return true;
        return false;
    }
};
extern "C" s32 func_00469D10(S* s);
extern "C" void func_0046B1C0(S* s);
extern "C" void func_0046CA90(S* s);
extern "C" void func_0046BE50(S* s);
extern "C" void func_0046DBE0(S* s) {
    if (!func_00469D10(s)) return;
    Fl* f = func_000E19A0(inst());
    if (f->x8 & 1) func_0046B1C0(s);
    if (f->x8 & 2) func_0046CA90(s);
    if (f->x8 & 0x200) {
        if (!s->busy()) func_0046BE50(s);
    }
}
