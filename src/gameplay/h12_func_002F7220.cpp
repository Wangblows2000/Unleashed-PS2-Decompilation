#include "common.h"
struct H12Obj7220 { char pad[0x20]; s32 f20; };
extern "C" void func_002F7220(H12Obj7220* self, s32 flag, s32 v) {
    if (flag != 0) {
        self->f20 = v;
    } else if (self->f20 == v) {
        self->f20 = 0;
    }
}
