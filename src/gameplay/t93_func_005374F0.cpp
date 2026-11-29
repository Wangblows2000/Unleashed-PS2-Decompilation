#include "common.h"
typedef int V __attribute__((mode(TI)));
struct Buf { V* base; V* cur; u32 f8; u32 fC; char p10[0xC]; u32 n; u32 f20; char p24[8]; u32 f2C; char p30[0x10]; };
struct Ctx { u32 f0; u16 idx; char p6[2]; u32 f8; u32 fC; char p10[0x10]; Buf buf[2]; };
extern "C" u32 D_008A415C[];
extern "C" int func_006624A0();
extern "C" void func_006624F0();
extern "C" void func_005371C0(int a, int b);
extern "C" void func_005379A0(Buf* b, V* p);
extern "C" void func_005374F0(Ctx* c) {
    int r = func_006624A0();
    Buf* b = &c->buf[c->idx];
    if ((c->f0 & 3) == 2) {
        if (D_008A415C[0] & 0x200) func_005371C0(0x61, 0);
        V* q = b->cur;
        *q = 0;
        *(s16*)((char*)q + 2) = 0x6000;
        *(u32*)((char*)q + 8) = 0x11000000;
        b->cur = b->cur + 1;
        b->n = b->n + 1;
        if (c->fC < b->f20) c->fC = b->f20;
        if (c->f8 < b->n) c->f8 = b->n;
        b->f2C = 1;
        c->idx = c->idx ^ 1;
        b->n = 0;
        b->f20 = 0;
        b->fC = b->f8;
        b->cur = b->base;
        b = &c->buf[c->idx];
        func_005379A0(b, b->base + 2);
        q = b->cur;
        *q = 0;
        *(s16*)((char*)q + 2) = 0x7000;
        b->cur = b->cur + 1;
        b->n = b->n + 1;
    }
    if (r) func_006624F0();
}
