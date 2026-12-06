#include "common.h"
struct S16 { u32 w0; char c[4]; u32 p; };
struct Self { char pad[0x184]; s32 state; f32 t; char pad18C[4]; f32 dt; };
extern "C" {
extern char D_007FDF68[];
extern f32 D_008723C0;
void func_0047A450(Self*);
void func_0047A510(Self*);
s32 EvNpcTalkL_CheckOpenMotion(Self*);
void func_00479B70(Self*);
void func_00479CE0(Self*);
void func_0047AFB0(Self*, s32);
void func_002C5C30(s32, s32, s32, s32);
void func_00479CA0(Self*);
void func_00479DB0(Self*);
void func_0047A580(Self*);
void func_0047B000(Self*);
s32 EvNpcTalkL_CheckCloseMotion(Self*);
void func_0047A4D0(Self*);
s32 func_0047B030(Self*);
void func_000DCC90(S16*, char*);
void func_0047AB90(Self*, s32, S16*);
void func_000D2760(S16*, s32);
void func_0047B4A0(Self*);
s32 func_0047B800(Self*);
void func_0047B6A0(Self*);
s32 func_0047B810(Self*);
void func_004799B0(Self*, s32);
}
extern "C" void func_00478F60(Self* self) {
    switch (self->state) {
    case 0:
        func_0047A450(self);
        func_0047A510(self);
        self->state++;
        break;
    case 1:
        if (EvNpcTalkL_CheckOpenMotion(self)) {
            func_00479B70(self);
            func_00479CE0(self);
            func_0047AFB0(self, 0);
            self->t = 0.0f;
            func_002C5C30(0x1804A9, 0x10, 1, 0);
            self->state++;
        }
        break;
    case 2:
        self->t = self->t + self->dt;
        if (D_008723C0 < self->t) {
            func_00479CA0(self);
            func_00479DB0(self);
            func_0047A580(self);
            func_0047B000(self);
            self->state++;
        }
        break;
    case 3:
        if (EvNpcTalkL_CheckCloseMotion(self)) {
            func_0047A4D0(self);
            func_0047AFB0(self, 1);
            self->state++;
        }
        break;
    case 4:
        if (func_0047B030(self)) {
            func_0047B000(self);
            S16 s;
            func_000DCC90(&s, D_007FDF68);
            func_0047AB90(self, 0, &s);
            func_000D2760(&s, -1);
            func_0047B4A0(self);
            func_002C5C30(0x1904A9, 0x10, 1, 0);
            self->state++;
        }
        break;
    case 5:
        if (func_0047B800(self)) {
            func_0047B6A0(self);
            if (func_0047B810(self)) func_004799B0(self, 4);
            else func_004799B0(self, 5);
        }
        break;
    }
}
