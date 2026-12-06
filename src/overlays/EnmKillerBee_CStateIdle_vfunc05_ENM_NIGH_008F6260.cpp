#include "common.h"
struct S8F6260 { u8 p0[0x5C]; s32 u5C; u32 u60; f32 u64; f32 u68; };
struct O8F6260 { u8 p0[0x594]; u8* u594; u8 p1[0x9F8 - 0x598]; f32 u9F8; u8 p2[0xA14 - 0x9FC]; s32 uA14; };
extern "C" u8 D_009764D8[];
extern "C" O8F6260* func_00164070(void* s);
extern "C" f32* func_00164090(void* s);
extern "C" s32 func_008F1A90(O8F6260* o);
extern "C" s32 func_002F9560();
extern "C" s32 func_008F2460(O8F6260* o, f32 r);
extern "C" void func_008F0970(O8F6260* o, void* p);
extern "C" void func_008F1960(O8F6260* o, s32 a, s32 b, s32 c, f32 f);
extern "C" s32 func_00680488();
extern "C" void EnmKillerBee_CStateIdle_vfunc05_ENM_NIGH(S8F6260* self) {
    O8F6260* o = func_00164070(self);
    if (!func_008F1A90(o)) return;
    switch (self->u5C) {
    case 0:
        if (func_002F9560()) return;
        if (func_008F2460(o, o->u9F8)) {
            o->uA14 = 0;
            func_008F0970(o, D_009764D8);
            return;
        }
        self->u64 = self->u64 + 0.016666668f * *func_00164090(self);
        if (self->u64 > self->u68) {
            func_008F1960(o, 0x12, 1, 0, 0.2f);
            self->u60 = func_00680488() % 2 + 1;
            self->u5C = 1;
        }
        break;
    case 1:
        if (func_008F2460(o, o->u9F8)) {
            func_008F0970(o, D_009764D8);
            return;
        }
        if (*(u32*)(o->u594 + 0x128) >= self->u60) {
            func_008F1960(o, 0x16, 1, 0, 0.2f);
            self->u68 = 1.0f + 3.0f * (4.656613e-10f * (f32)func_00680488());
            self->u64 = 0.0f;
            self->u5C = 0;
        }
        break;
    }
}
