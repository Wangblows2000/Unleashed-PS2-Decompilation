#include "common.h"
struct In { char p[0x1A0]; int f1A0, f1A4; };
struct Sg { char p[8]; In* f8; };
extern Sg* D_00873264;
extern s8 D_00872C2C;
extern char D_00874A00[];
extern char D_00885A60[];
extern "C" void func_002C2510(void*);
extern "C" void func_002C2570();
extern "C" void func_00539F80(void*, void*, void*);
static inline Sg* inst() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_00885A60);
            D_00872C2C = 1;
        }
        D_00873264 = (Sg*)D_00874A00;
    }
    return D_00873264;
}
struct T { char p[0x148]; int f148; };
extern "C" int func_002C3480(T* t) {
    if (t->f148 == 0) return inst()->f8->f1A4;
    if (t->f148 == 1) return inst()->f8->f1A0;
    return 0;
}
