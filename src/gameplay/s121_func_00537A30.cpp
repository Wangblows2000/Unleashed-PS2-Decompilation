#include "common.h"
struct S121Pkt537A30 { u16 h0; u16 h2; u32 w4; u32 w8; u32 wC; };
struct S121Ctx537A30 { char p0[4]; u16 idx; char p1[0x5A]; };
struct S121Buf537A30 { char p0[4]; S121Pkt537A30* cur; char p1[0x14]; s32 cnt; char p2[0x08]; u32 flag; };
extern "C" void func_00537A30(S121Ctx537A30* c, u32 a1, u32 a2, u32 fl) {
    u32 f = fl & 1;
    S121Buf537A30* b = (S121Buf537A30*)((char*)c + c->idx * 64 + 0x20);
    if (f) {
        S121Pkt537A30* p = b->cur;
        p->h2 = 0x3000;
        p->h0 = a2;
        p->w4 = a1;
        p->w8 = b->flag;
        p->wC = 0;
        b->cur = (S121Pkt537A30*)((char*)b->cur + 0x10);
        b->cnt = b->cnt + 1;
        b->flag = 0x11000000;
    } else {
        S121Pkt537A30* p = b->cur;
        p->h2 = 0x3000;
        p->h0 = a2;
        p->w4 = a1;
        p->w8 = b->flag;
        p->wC = a2 | 0x51000000;
        b->flag = 0;
        b->cur = (S121Pkt537A30*)((char*)b->cur + 0x10);
        b->cnt = b->cnt + 1;
        b->flag = 0x11000000;
    }
}
