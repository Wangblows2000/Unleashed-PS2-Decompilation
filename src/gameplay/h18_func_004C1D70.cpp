#include "common.h"
extern "C" void func_004C1B60(void* self);
extern "C" void func_004C1960(void* self);
struct H18Obj1D70 { u8 pad[0xD4]; s32 v; };
extern "C" void func_004C1D70(H18Obj1D70* self) {
    if (self->v < 0) return;
    if (self->v != 0) {
        func_004C1B60(self);
    } else {
        func_004C1960(self);
    }
}
