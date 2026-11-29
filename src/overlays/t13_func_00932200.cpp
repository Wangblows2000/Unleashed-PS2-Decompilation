#include "common.h"
extern "C" f32 D_008705D0;
extern "C" f32 D_00870654;
struct S { char pad[0xD40]; f32 f; };
extern "C" void func_00932200(S* self, s32 id) {
    self->f = D_008705D0;
    switch (id) {
    case 0xA:
        self->f = 0.5f;
        break;
    case 0xB:
        self->f = 0.5f;
        break;
    case 0xC:
        self->f = 0.5f;
        break;
    case 0xD:
        self->f = 0.5f;
        break;
    case 0xE:
        self->f = 0.5f;
        break;
    case 0xF:
        self->f = 0.5f;
        break;
    case 0x13:
        self->f = 1.0f;
        break;
    case 0x14:
        self->f = 1.0f;
        break;
    case 0x23:
        self->f = 0.5f;
        break;
    case 0x24:
        self->f = 0.5f;
        break;
    case 0x25:
        self->f = 0.5f;
        break;
    case 0x2D:
        self->f = 0.5f;
        break;
    case 0x30:
        self->f = D_00870654;
        break;
    case 0x31:
        self->f = D_00870654;
        break;
    case 0x32:
        self->f = 0.5f;
        break;
    }
}
