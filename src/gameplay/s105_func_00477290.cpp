#include "common.h"
extern "C" s32 func_00680488(void);
extern "C" s32 func_002F37E0(void* p);
struct Sub { char pad[8]; s32 w8; s32 wc; s8 b10; };
struct Obj { char pad[0x10]; Sub* sub10; };
struct Self {
    char pad0[0x56C]; u8 b56c; char pad1; u8 b56e;
    char pad2[0x5BA - 0x56F]; char s5ba[1];
    char pad3[0x6CC - 0x5BB]; f32 f6cc; f32 f6d0;
};
extern "C" s32 func_00477290(Self* self, Obj* o) {
    u32 m;
    u8 s0;
    if (self->b56c == 2) {
        o->sub10->w8 = (s32)self->f6d0;
    } else {
        o->sub10->w8 = (s32)self->f6cc;
    }
    if (o->sub10->b10 != 0) {
        s0 = 0;
        m = func_00680488() % 4;
        switch (self->b56e) {
        case 0: if (m < 2) s0 = 1; break;
        case 1: if (m < 3) s0 = 1; break;
        case 2: s0 = 1; break;
        }
        o->sub10->b10 = s0;
    }
    o->sub10->wc = func_002F37E0(self->s5ba);
    return 1;
}
