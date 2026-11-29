#include "common.h"
typedef struct { u32 DX:12; u32 DY:11; u32 MAGH:4; u32 MAGV:2; u32 p0:3; u32 DW:12; u32 DH:11; u32 p1:9; } GsDisplay;
typedef struct { u64 FBP:9; u64 p0:55; } GsFrame;
struct Sub {
    char p30[2];
    u16 m32;
    char p34[6];
    u16 m3A;
    u16 m3C;
    u16 m3E;
    u16 m40;
    u16 m42;
    char p44[0x2];
    u16 m46;
    char p48[0xD8];
    s32 m120;
    char p124[0xC];
    char m130[8];
    char p138[0x10];
    GsDisplay d0;
    char p150[0x20];
    GsDisplay d1;
    char p178[0x18];
    GsFrame f190;
    char p198[0x8];
    GsFrame f1A0;
    char p1A8[0x68];
    GsFrame f210;
    char p218[0x8];
    GsFrame f220;
    char p228[0x88];
    u64 m2B0;
    char p2B8[0x48];
    GsFrame f300;
    char p308[0x8];
    GsFrame f310;
    char p318[0x68];
    GsFrame f380;
    char p388[0x8];
    GsFrame f390;
    char p398[0x88];
    u64 m420;
};
struct Self { char p0[0x30]; Sub s; };
extern "C" {
void func_00672F80(void* db, s16 psm, s16 w, s16 h, s32 zt, s16 zpsm, s32 clr);
u32 func_005011D0(Self* s, u16 w, u16 h, u16 psm);
}
extern "C" void func_004FEAD0(Self* self) {
    Sub* d = &self->s;
    func_00672F80(d->m130, d->m3E, d->m3A, d->m3C, 2, d->m46, 1);
    d->m2B0 = 0x3F80000080000000ULL;
    d->m420 = 0x3F80000080000000ULL;
    if (d->m3C > 0x100) {
        u32 r = func_005011D0(self, d->m3A, d->m3C, d->m3E);
        u32 fbp = r >> 13;
        u32 z = 0;
        d->f190.FBP = z;
        d->f210.FBP = z;
        d->f300.FBP = fbp;
        d->f380.FBP = fbp;
        d->f1A0.FBP = fbp << 1;
        d->f220.FBP = fbp << 1;
        d->f310.FBP = fbp << 1;
        d->f390.FBP = fbp << 1;
    }
    if (d->m32 == 0x50) {
        u32 magh = (d->m40 == 0x140) ? 3 : 1;
        u32 magv = d->m42 == 0xE0;
        d->d0.DX = 0x138; d->d1.DX = 0x138;
        d->d0.DY = 0x32; d->d1.DY = 0x32;
        d->d0.MAGH = magh; d->d1.MAGH = magh;
        d->d0.MAGV = magv; d->d1.MAGV = magv;
        d->d0.DW = 0x4FF; d->d1.DW = 0x4FF;
        d->d0.DH = 0x1BF; d->d1.DH = 0x1BF;
    }
    d->m120 = func_005011D0(self, d->m3A, d->m3C, d->m3E) << 1;
    d->m120 += func_005011D0(self, d->m3A, d->m3C, d->m46);
}
