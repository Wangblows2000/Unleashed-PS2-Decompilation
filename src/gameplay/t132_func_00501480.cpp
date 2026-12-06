#include "common.h"
struct Sub { u16 f30, f32, f34, f36, f38, f3A, f3C, f3E, f40, f42, f44, f46; };
struct Self { char pad[0x30]; Sub s; char pad2[0x120 - 0x48]; s32 f120; };
struct Prm { u16 a, b, c, d, e, f, g, h, i, j; };
extern "C" s32 D_00873C08;
extern "C" s8 D_00872C60;
extern "C" char D_00877240[];
extern "C" char D_0089B340[];
extern "C" void CTextureSwap_Destruct();
extern "C" void func_00671C70(s32, s32, s16, s16);
extern "C" void func_005371C0(s32, s32);
extern "C" void func_00502740(void);
extern "C" void func_004FEAD0(Self*);
extern "C" void func_004FED60(Self*);
extern "C" void func_004FFF90(Self*);
extern "C" void func_004FFE80(Self*);
extern "C" void func_00672800(s32);
extern "C" void CTextureSwap_Construct(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_00509700(s32);
extern "C" void func_00509740(s32);
extern "C" void func_000DED00(void);
extern "C" void func_000DED10(void);
extern "C" void func_0051ECF0(void);
extern "C" void func_0051EC70(s32, s32);
extern "C" void func_00536460(f32);
extern "C" void func_005369E0(void*, f32, f32, f32, f32, f32, f32);
extern "C" void func_00536A10(void*);
extern "C" void func_004FF280(Self*, s32, s32, s32*);
extern "C" void func_00521690(Prm*);
static inline s32 inst() {
    if (D_00873C08 == 0) {
        if (D_00872C60 == 0) {
            CTextureSwap_Construct(D_00877240);
            func_00539F80(D_00877240, (void*)CTextureSwap_Destruct, D_0089B340);
            D_00872C60 = 1;
        }
        D_00873C08 = (s32)D_00877240;
    }
    return D_00873C08;
}
extern "C" void func_00501480(Self* self, u16 mode) {
    s32 r;
    char buf[44];
    Prm p;
    Sub* s = &self->s;
    self->s.f32 = mode;
    if (self->s.f36 == 1 && s->f32 == 2) {
        s->f42 = 0x1C0; s->f40 = 0x280; s->f3C = 0x1C0; s->f3A = 0x200;
    } else if (self->s.f36 == 1 && s->f32 == 3) {
        s->f42 = 0x200; s->f40 = 0x280; s->f3C = 0x1C0; s->f3A = 0x200;
    } else {
        s->f42 = 0x1C0; s->f40 = 0x280; s->f3C = 0x1C0; s->f3A = 0x200;
    }
    s->f34 = s->f42 < 0x101;
    s32 b = s->f32 != 0x50;
    s->f30 = b;
    func_00671C70(0, b, s->f32, s->f34);
    func_005371C0(0x46, 1);
    func_00502740();
    if (s->f36 == 0) func_004FEAD0(self); else func_004FED60(self);
    func_004FFF90(self);
    func_004FFE80(self);
    func_00672800(0);
    s32 base = self->f120;
    s32 len = 0x400000 - base;
    func_00509700(inst());
    func_000DED00();
    func_0051ECF0();
    func_0051EC70(base, len);
    func_000DED10();
    func_00509740(inst());
    func_00536460(1.0f);
    func_005369E0(buf, (f32)(s->f3A >> 1), (f32)-(s->f3C >> 1), 2048.0f, 2048.0f, (f32)0xFFFFFF, 0.0f);
    func_00536A10(buf);
    func_004FF280(self, 0, 0, &r);
    p.a = s->f30; p.b = s->f32; p.c = s->f34; p.d = s->f3E; p.e = s->f3A; p.f = s->f3C;
    p.j = s->f46; p.g = 0x200; p.h = 0x1C0; p.i = r;
    func_00521690(&p);
}
