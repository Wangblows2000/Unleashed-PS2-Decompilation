#include "common.h"
struct V4 { f32 x, y, z, w; };
struct V3 { f32 x, y, z; };
struct L { s32 t; V4 c; f32 r; V3 d; };
struct P { char b[0x20]; };
struct Slot { s32 type; void* ptr; };
struct S {
    char pad0[0xEC];
    s32 wEC;
    char padf0[0x374 - 0xF0];
    V4 amb;
    s32 n384;
    L src[7];
    s32 w484;
    s32 w488;
    s32 w48C;
    char pad490[0x5A8 - 0x490];
    s32 n5A8;
    P pts[13];
    char pad74c[4];
    L dst[10];
    char pad8b8[0xC];
    V4 amb2;
    L lights[3];
    s32 n940;
    char pad944[8];
    Slot slots[16];
};
extern "C" {
extern char D_008776C0[];
void func_000E04F0(void*);
void func_000E0500(void*, f32, f32, f32);
void func_000E02E0(void*, Slot*);
}
extern "C" void func_0010FB70(S* self) {
    func_000E04F0(D_008776C0);
    func_000E0500(D_008776C0, self->amb.x, self->amb.y, self->amb.z);
    s32 k = 0;
    for (s32 i = 0; i < self->n384; k++, i++) {
        self->slots[k].type = 1;
        self->dst[k] = self->src[i];
        self->slots[k].ptr = &self->dst[k];
        func_000E02E0(D_008776C0, &self->slots[k]);
    }
    for (s32 i = 0; i < self->n5A8; k++, i++) {
        self->slots[k].type = 0x100;
        self->slots[k].ptr = &self->pts[i];
        func_000E02E0(D_008776C0, &self->slots[k]);
    }
    self->amb2 = self->amb;
    if (self->n384 > 3) self->n940 = 3; else self->n940 = self->n384;
    for (s32 j = 0; j < self->n940; j++) self->lights[j] = self->src[j];
    if (self->w48C <= 0 || self->w484 <= 0) {
        self->wEC = 0;
    } else {
        self->wEC = 1;
    }
}
