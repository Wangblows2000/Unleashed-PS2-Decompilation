// near miss: 24/35, -O3,s; global 3-float copy FP registers f0/f2/f1 not f2/f1/f0
#include "common.h"
extern "C" s8 func_004E9E70(void*);
extern "C" void* func_00364F90(void);
extern "C" void func_00372800(void*, s32, s32);

struct V { f32 x, y, z; };
extern "C" V D_008A4618;
extern "C" void func_004EB770(char* self) {
    if (func_004E9E70(self) >= 2) {
        func_00372800(func_00364F90(), 1, 1);
        V* d = (V*)(self + 0x7B8);
        V* s = (V*)(self + 0x7C4);
        f32 x = s->x; f32 y = s->y; f32 z = s->z;
        d->x = x; d->y = y; d->z = z;
        f32* g = (f32*)&D_008A4618;
        x = D_008A4618.x; z = g[2]; y = g[1];
        s->x = x; s->y = y; s->z = z;
    }
}
