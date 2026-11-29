#include "common.h"
struct O9267C0 {
    u8 pad0[0x594];
    u8* unk594;
    u8 pad598[0x994 - 0x598];
    s32 unk994;
    u8 pad998[0xAB0 - 0x998];
    s32 unkAB0;
    s32 unkAB4;
    u8 padAB8[0xC94 - 0xAB8];
    s32 unkC94;
    u8 padC98[0xD3C - 0xC98];
    s32 unkD3C;
};
extern "C" void func_00923760(O9267C0* self);
extern "C" void func_00925420(O9267C0* self);
extern "C" void func_0023AF90(O9267C0* self, s32 a, s32 b);
extern "C" void func_0028FAF0(void* p, s32 a);
extern "C" void func_0039C140(void* p, s32 a);
extern "C" void func_009267C0(O9267C0* self) {
    switch (self->unk994) {
    case 2:
        func_00923760(self);
        break;
    case 4:
        func_0023AF90(self, self->unkAB4, 0);
        func_0023AF90(self, self->unkAB0, 0);
        self->unkC94 = 1;
        self->unkD3C = 0;
        func_0028FAF0(self->unk594 + 0x20, 0);
        func_0039C140(self->unk594, 0);
        break;
    case 8:
        func_00925420(self);
        break;
    }
}
