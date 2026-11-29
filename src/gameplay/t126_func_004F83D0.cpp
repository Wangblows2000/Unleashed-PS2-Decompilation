#include "common.h"
struct S {
    void* h; s32 n4; s32 state; s32 nC; s32 idx; char d14[0x6EC];
    s32 n700; s32 cnt704; char* arr708; char p70C[8]; s32 err; u16 f718; char p71A[0x26]; s32 n740;
};
extern "C" char D_00815350[], D_008153E8[], D_008153F0[], D_008153F8[];
extern "C" int func_004F8D90(S* s, char* d);
extern "C" int func_004F9AF0(void* h, char* d, int z);
extern "C" int func_004FA2E0(void* h);
extern "C" int func_004F8D60(S* s, char* n);
extern "C" int func_004F9CB0(void* h, char* n, s32* p, int z);
extern "C" int func_00681890(char* a, char* b);
extern "C" int func_004F9F70(void* h, char* d, int z);
extern "C" s32* func_004FA360(void* h);
extern "C" s32 func_004F7270(s32 v);
extern "C" void func_004F88E0(S* s);
extern "C" void func_004F83D0(S* s) {
    switch (s->state) {
    case 0:
        s->idx = 0;
        s->state = 1;
    case 1:
        if (func_004F8D90(s, s->d14)) {
            u16 f = s->f718;
            if (f & 0x40) {
                s->state = 8;
            } else if (!(f & 1)) {
                s->err = -0x78;
                s->state = 9;
            } else if (f & 2) {
                s->err = -0x82;
                s->state = 9;
            } else if (!(f & 4)) {
                s->err = -0x8C;
                s->state = 9;
            } else if (!(f & 8)) {
                s->err = -0x50;
                s->state = 9;
            } else {
                s->state = 2;
            }
        }
        break;
    case 2:
        s->n740 = 5;
        if (func_004F9AF0(s->h, s->d14, 0)) s->state = func_004FA2E0(s->h) ? 3 : 8;
        break;
    case 3:
        if (func_004F8D60(s, D_00815350)) s->state = 4;
        break;
    case 4:
        if (func_004F9CB0(s->h, D_008153E8, &s->n700, 0)) s->state = func_004FA2E0(s->h) ? 5 : 8;
        break;
    case 5:
        if (s->cnt704 == s->idx) {
            s->state = 7;
        } else if (!func_00681890(s->arr708 + s->idx * 0x24, D_008153F0)) {
            s->idx++;
        } else if (!func_00681890(s->arr708 + s->idx * 0x24, D_008153F8)) {
            s->idx++;
        } else {
            s->state = 6;
        }
        break;
    case 6:
        if (func_004F8D60(s, s->arr708 + s->idx * 0x24)) {
            s->idx++;
            s->state = func_004FA2E0(s->h) ? 5 : 8;
        }
        break;
    case 7:
        if (func_004F9F70(s->h, s->d14, 0)) s->state = 8;
        break;
    case 8: {
        s32 r = func_004F7270(*func_004FA360(s->h));
        s->err = r;
        if (r == -0x78) s->err = -0xA0;
    }
    case 9:
        s->n740 = 0;
        func_004F88E0(s);
    }
}
