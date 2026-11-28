#include "common.h"
struct W22C { u8 unk0[0xA90]; u32 unkA90; u8 unkA94[0xAB8-0xA94]; u8* unkAB8; u8 unkABC[0xAC4-0xABC]; u8* unkAC4; u8 unkAC8[0xBD0-0xAC8]; u8* unkBD0; u8* unkBD4; };
extern "C" void func_008F2490(W22C* self, u32 v) {
    self->unkA90 = v;
    if (self->unkAB8) {
        if (self->unkBD0) *(u32*)(self->unkBD0 + 0x99C) = v;
    }
    if (self->unkAC4) {
        *(u32*)(self->unkBD4 + 0x5A0) = v;
    }
}
