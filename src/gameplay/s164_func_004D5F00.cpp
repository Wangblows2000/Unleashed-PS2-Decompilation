#include "common.h"
struct Self {
    char pad0[0xB0];
    char aB0[0x1F0 - 0xB0];
    char a1F0[0x340 - 0x1F0];
    char a340[0x358 - 0x340];
    char a358[0x450 - 0x358];
    s32 n450;
    char pad454[0x464 - 0x454];
    u32 n464;
    char pad468[0x4C0 - 0x468];
    f32 f4C0;
};
extern "C" void func_000D9530(void* p);
extern "C" void func_00531760(s32 a);
extern "C" void func_00531710(s32 a, f32 f);
extern "C" void func_000D9580(void* a, void* b, void* c, u32 f);
extern "C" void func_000D9650(void* a, void* b, void* c, void* d, u32 f);
extern "C" void func_000D9880(void* a, void* b, void* c, u32 f, s32 g);
extern "C" void func_000D9720(void* a, void* b, void* c, u32 f, s32 g);
extern "C" void func_000D9B00(void* a, void* b, void* c, void* d, u32 f);
extern "C" void func_004D5F00(Self* self, void* a, void* b) {
    func_000D9530(self->a340);
    u32 fl = 0;
    if (self->f4C0 < 1.0f) {
        func_00531760(0);
        func_00531710(3, self->f4C0);
        fl |= 0x2800000;
    }
    switch (self->n464 & 3) {
    case 0:
    default:
        if (self->n450 == 2) {
            func_000D9580(a, self->a1F0, b, fl);
        } else {
            func_000D9580(a, self->aB0, b, fl);
        }
        break;
    case 1:
        if (self->n450 == 2) {
            func_000D9650(a, self->a1F0, self->a358, b, fl);
        } else {
            func_000D9650(a, self->aB0, self->a358, b, fl);
        }
        break;
    case 2:
        if (self->n450 == 2) {
            func_000D9880(a, self->a1F0, b, fl, 1);
        } else {
            func_000D9720(a, self->aB0, b, fl, 1);
        }
        break;
    case 3:
        if (self->n450 != 2) {
            func_000D9B00(a, self->aB0, self->a358, b, fl);
        }
        break;
    }
}
