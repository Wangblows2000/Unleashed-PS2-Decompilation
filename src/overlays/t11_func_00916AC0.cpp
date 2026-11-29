#include "common.h"
struct T_00916AC0 {
    u8 pad0[4];
    u16 flags;
    u8 pad6[0x618 - 6];
    s32 i618;
};
struct O_00916AC0 {
    u8 pad0[0x994];
    s32 state;
    u8 pad998[0xB60 - 0x998];
    u8 vB60[0xBBC - 0xB60];
    T_00916AC0* pBBC;
    T_00916AC0* pBC0[4];
};
extern "C" void func_001F94C0(void* p);
extern "C" void func_00916AC0(O_00916AC0* self) {
    switch (self->state) {
    case 3:
        func_001F94C0(self->vB60);
        break;
    case 5: {
        T_00916AC0* p = self->pBBC;
        if (p) {
            p->flags |= 1;
            self->pBBC = 0;
        }
        break;
    }
    case 6:
        for (s32 i = 0; i < 4; i++) {
            T_00916AC0* p = self->pBC0[i];
            if (p && p->i618) {
                p->flags |= 1;
                self->pBC0[i] = 0;
            }
        }
        func_001F94C0(self->vB60);
        break;
    }
}
