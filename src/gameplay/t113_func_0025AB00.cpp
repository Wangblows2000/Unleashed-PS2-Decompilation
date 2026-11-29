#include "common.h"
struct Pad { u8 pad[8]; u32 x8; u32 pad2; u32 x10; };
struct List { s32 n0; s32 n4; };
struct S { u8 pad0[4]; s32 p4; u8 pad8[0xF0 - 8]; u8* pF0; u8 padF4[0x108 - 0xF4]; s32 p108; u8 pad10C[0x150 - 0x10C]; List* p150; };
extern u8 D_008730D0;
extern s32 D_008730D4;
extern s32 D_00871354;
extern "C" char D_007CA080[], D_007CA090[];
extern "C" {
void func_0039BE70(S* self);
void* func_000E5A40();
Pad* func_000E1830(void* p, s32 n);
void func_00533280(u32 c);
void func_00681230(char* buf, const char* fmt, ...);
void func_005332D0(s32 a, s32 line, char* buf);
s32 func_00527BA0(List* l, u32 i);
double func_00688688(f32 f);
}
extern "C" void func_0025AB00(S* self) {
    func_0039BE70(self);
    if (!self->p4) return;
    if (!self->p108) return;
    if (!self->p150) return;
    Pad* pad = func_000E1830(func_000E5A40(), 0);
    s32 line = 0xE;
    func_00533280(0xFF00FFFF);
    if (pad->x8 & 0x40) D_008730D0 = !D_008730D0;
    if (!D_008730D0) return;
    char buf[0x80];
    func_00681230(buf, D_007CA080);
    func_005332D0(1, line++, buf);
    if (D_008730D4 > 0 && (pad->x10 & 0x1000)) D_008730D4--;
    if (D_008730D4 + D_00871354 < self->p150->n4 && (pad->x10 & 0x4000)) D_008730D4++;
    for (u32 i = D_008730D4; i < D_008730D4 + D_00871354; i++) {
        if (i & 1) func_00533280(0xFF00FFFF); else func_00533280(0xFF20FFFF);
        f32* v = (f32*)(self->pF0 + i * 0x30);
        func_00681230(buf, D_007CA090, i, func_00527BA0(self->p150, i), func_00688688(v[0]), func_00688688(v[1]), func_00688688(v[2]));
        func_005332D0(1, line++, buf);
    }
}
