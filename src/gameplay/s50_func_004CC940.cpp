#include "common.h"
struct E_004CC940 { s32 a, b, c, d; u8 e, f, g; };
extern "C" void func_004751D0(void* p, s32 n);
extern "C" void* D_008737E0;
extern "C" void func_004CC940(u8* self) {
    self[0x2F3] = 1;
    *(s32*)(self + 0x2D4) = 0;
    *(s32*)(self + 0x2E8) = 0;
    *(s32*)(self + 0x2EC) = 0;
    self[0x2F0] = 0;
    *(s32*)(self + 0x2D0) = 0;
    *(f32*)(self + 0x2DC) = 1.0f;
    *(f32*)(self + 0x2E0) = 1.0f;
    for (s32 i = 0; i < 2; i++) {
        E_004CC940* e = ((E_004CC940**)self)[i];
        if (e) {
            e->b = 0; e->a = 0; e->c = 0; e->d = 0;
            e->e = 0; e->f = 0; e->g = 0;
        }
    }
    func_004751D0(D_008737E0, 3);
}
