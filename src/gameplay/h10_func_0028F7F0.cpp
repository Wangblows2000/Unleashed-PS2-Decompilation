#include "common.h"
struct H10V2 { f32 x, y; };
extern "C" void func_0028F7F0(H10V2* self, f32 x, f32 y) {
    volatile f32 tmp[2];
    tmp[0] = x;
    tmp[1] = y;
    self->x = tmp[0];
    self->y = tmp[1];
}
