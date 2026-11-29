#include "common.h"
struct T35_274580b { char pad[0x37C]; u8 on; char pad2[0x3E0 - 0x37D]; f32 d; };
struct T35_274580 { char pad[0x4A]; u8 f; char pad2[0x70 - 0x4B]; f32 t; };
extern "C" void func_00274580(T35_274580* self, T35_274580b* o) {
    if (o->on != 0) {
        self->t += o->d;
        if (self->t > 0.1f) {
            self->f = 0;
        }
    } else {
        self->t = 0.0f;
    }
}
