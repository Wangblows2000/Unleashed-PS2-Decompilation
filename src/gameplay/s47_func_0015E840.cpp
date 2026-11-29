#include "common.h"
struct F { f32 v; f32 w; };
struct O { char pad[0x1E8]; int p1E8; char pad2[0x10]; int p1FC; char pad3[0x258 - 0x200]; int p258; };
struct T { char pad[4]; int f4; };
extern "C" {
f32 func_001602B0(void* a);
void func_0015EC30(void* a, int b);
void func_001612C0(void* a, F b, f32 c);
void* func_00161A80(void* a);
f32 func_00161A10(void* a);
void func_0029BE40(void* a, int b, f32 c);
void func_0015EB30(void* a, int b);
void func_0015E840(O* o, F f) {
    if (o->p1E8) {
        f32 x = func_001602B0((char*)o + 0x228);
        if (o->p258) {
            func_0015EC30(o, o->p258);
            func_001612C0(o, f, x);
            if (o->p1FC) {
                T* t = (T*)func_00161A80(o);
                if (t) {
                    f32 y = func_00161A10(o);
                    func_0029BE40((char*)o + 0x1F0, t->f4, y);
                }
            }
            func_0015EB30(o, o->p258);
        }
    }
}
}
