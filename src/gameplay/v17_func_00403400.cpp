/*
 * func_00403400 -- SLUS_218.46, 0x00403400, 832 bytes. Names are placeholders.
 * Rebuilds three arrays from the 0xE8-byte entries at +0x60 (count +0x5C):
 * collects ids into a local buffer, sorts and de-duplicates them, then allocates
 * new[] arrays via the MW array runtime (func_00539830 construct, func_00539630 destroy).
 */
#include "common.h"
extern "C" void func_00539630(void* p, void (*dt)(void*));
extern "C" void* func_00539830(void* p, void (*ct)(void*), void (*dt)(void*), int sz, int n);
extern "C" void* func_000D6BE0(int n);
extern "C" void func_000D6C10(void* p);
extern "C" void func_004058E0(void* p);
extern "C" void func_004058F0(void* p);
extern "C" void func_00403740(void* p);
extern "C" void func_00405A70(void* p);
extern "C" s32 func_004057F0(void* e, s32* buf, int n);
extern "C" void func_00405950(void* p, s32 id);
extern "C" void func_00405AA0(void* p, void* e);
extern "C" void func_0067EB10(void* d, void* s, int n);

struct E { char pad[0xC4]; s32 fC4; char padC8[0x20]; };
struct E8 { char pad[8]; };
struct E28 { char pad[0x28]; };

static inline void del(void* p) { if (p) func_000D6C10((char*)p - 0x10); }

struct S {
    char pad[0x5C];
    s32 n5C;
    E* p60;
    E8* p64;
    s32 n68;
    s32* p6C;
    E28* p70;
    char pad74[0x8];
    s32 f7C;
    s32 f80;
    s32 f84;
};

extern "C" void func_00403400(S* s) {
    s32 buf[0x100];
    s32 out[0x100];
    if (s->n68 > 0) {
        if (s->p64) {
            func_00539630(s->p64, func_004058F0);
            s->p64 = 0;
        }
    }
    s->n68 = 0;
    if (s->p6C) {
        del(s->p6C);
        s->p6C = 0;
    }
    E* e = s->p60;
    for (int i = 0; i < s->n5C; i++) {
        s->n68 += func_004057F0(&e[i], &buf[s->n68], 0x100 - s->n68);
    }
    for (int i = 0; i < s->n68; i++) {
        for (int j = i + 1; j < s->n68; j++) {
            s32 b = buf[j];
            s32 a = buf[i];
            if (b < a) {
                buf[j] = a;
                buf[i] = b;
            }
        }
    }
    s32 last = -1;
    int cnt = 0;
    int dup = 0;
    for (int i = 0; i < s->n68; i++) {
        s32 v = buf[i];
        if (last == v) {
            dup++;
        } else {
            last = v;
            s32* d = &out[cnt++];
            *d = v;
        }
    }
    if (dup > 0) {
        s->n68 = cnt;
        func_0067EB10(buf, out, 0x400);
    }
    int n = s->n68;
    s->p64 = (E8*)func_00539830(func_000D6BE0(n * 8 + 0x10), func_004058E0, func_004058F0, 8, n);
    for (int i = 0; i < s->n68; i++) {
        func_00405950(&s->p64[i], buf[i]);
    }
    n = s->n5C;
    if (n > 0) {
        s->p6C = (s32*)func_00539830(func_000D6BE0(n * 4 + 0x10), func_00403740, 0, 4, n);
        for (int i = 0; i < s->n5C; i++) {
            s->p6C[i] = s->p60[i].fC4;
        }
    }
    s->f7C = 0;
    s->f80 = 0;
    s->f84 = 0;
    if (s->p70) {
        del(s->p70);
        s->p70 = 0;
    }
    n = s->n5C;
    s->p70 = (E28*)func_00539830(func_000D6BE0(n * 0x28 + 0x10), func_00405A70, 0, 0x28, n);
    for (int i = 0; i < s->n5C; i++) {
        func_00405AA0(&s->p70[i], &s->p60[i]);
    }
}
