#include "common.h"
struct M;
extern "C" void func_00520CF0(M* m, s32 a);
extern "C" void func_00520DD0(M* m, s32 a);
extern "C" void func_005186D0(M* d, M* s, s32 a);
extern "C" void func_00518750(M* d, M* s, s32 a);
extern "C" void func_00518650(M* d, M* s, s32 a);
extern "C" void func_005188A0(M* d, M* s, f32 x, f32 y, f32 z);
struct T { char pad0[0x14]; f32 x, y, z; u32 order; s32 r24, r28, r2C; };
extern "C" void func_005220B0(M* m, T* t) {
    s32 v;
    switch (t->order) {
    case 0:
        func_00520CF0(m, -t->r24);
        if ((v = -t->r28) != 0) func_005186D0(m, m, v);
        if ((v = -t->r2C) != 0) func_00518750(m, m, v);
        break;
    case 1:
        func_00520CF0(m, -t->r24);
        if ((v = -t->r2C) != 0) func_00518750(m, m, v);
        if ((v = -t->r28) != 0) func_005186D0(m, m, v);
        break;
    case 2:
        break;
    case 3:
        break;
    case 4:
        func_00520DD0(m, -t->r2C);
        if ((v = -t->r24) != 0) func_00518650(m, m, v);
        if ((v = -t->r28) != 0) func_005186D0(m, m, v);
        break;
    case 5:
        break;
    }
    func_005188A0(m, m, -t->x, -t->y, -t->z);
}
