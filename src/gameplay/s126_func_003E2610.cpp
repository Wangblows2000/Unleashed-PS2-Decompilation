#include "common.h"
extern f32 D_00871F44;
extern "C" void func_00219E90(void*, void*, void*, void*);
extern "C" f32 func_00317410(void*);
extern "C" void func_002180B0(void*, void*, void*, f32*, f32*);
extern "C" void func_00217F80(void*, void*, void*, f32, f32);
extern "C" void CVectorSq_Destruct(void*, int);
extern "C" u8 D_007F4B90[];
extern "C" u8 D_007F4C08[];
extern "C" u8 D_007F4C10[];
extern "C" u8 D_007F4C18[];
struct T { char pad0[0x4FC]; char sub[4]; char pad1[0x910 - 0x500]; int a910; char pad2[0x92C - 0x914]; int a92C; };
struct F { char padx[8]; char o58[8]; char o60[8]; f32 f68; f32 f6c; };
extern "C" void func_003E2610(T* t) {
    F f;
    int s1 = t->a92C;
    int s0 = t->a910;
    func_00219E90(f.o60, t->sub, D_007F4B90, D_007F4C08);
    func_00219E90(f.o58, t->sub, D_007F4B90, D_007F4C10);
    f32 r = (f32)s0 / (f32)s1;
    if (r > 1.0f) r = 1.0f;
    f32 a = func_00317410(f.o58);
    f32 diff = a - func_00317410(f.o60);
    f32 d = diff * r - D_00871F44;
    func_002180B0(t->sub, D_007F4B90, D_007F4C18, &f.f6c, &f.f68);
    func_00217F80(t->sub, D_007F4B90, D_007F4C18, f.f6c, d);
    CVectorSq_Destruct(f.o58, -1);
    CVectorSq_Destruct(f.o60, -1);
}
