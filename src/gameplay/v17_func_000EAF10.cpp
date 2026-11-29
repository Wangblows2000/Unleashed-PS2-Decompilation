/*
 * func_000EAF10 -- SLUS_218.46, 0x000EAF10, 836 bytes. Names are placeholders.
 * Incremental walk over child nodes (indices +0x28 / +0x2C), accumulating sizes in +0x34
 * and submitting entries through func_002C4C60. Node handles are local objects with
 * out-of-line ctors (0x000FE1A0 from node, 0x000FD090 default), assignment 0x000FE160 and
 * dtor 0x000FD0C0 (called with -1).
 */
#include "common.h"
extern "C" void* func_000FDA10(void* n, int i);
extern "C" void func_000FE1A0(void* d, void* s);
extern "C" void func_000FD090(void* d);
extern "C" void func_000FE160(void* d, void* s);
extern "C" void func_000FD0C0(void* d, int f);
extern "C" s32 func_000EA5C0(void* n);
extern "C" u8* func_000EA5D0(void* n);
extern "C" s32 func_000EAF00(void* n);
extern "C" s32 func_000E77C0(void* p);
extern "C" void* func_000E7FB0();
extern "C" void* func_000E7F90(void* p);
extern "C" s32 func_002C4C60(void* h, int a, void* b);
extern "C" char D_0087F7B0[];

struct X {
    char pad[0x30];
    X() { func_000FD090(this); }
    X(void* n) { func_000FE1A0(this, n); }
    ~X() { func_000FD0C0(this, -1); }
    void set(void* n) { func_000FE160(this, n); }
};

struct S {
    char pad[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
};

extern "C" s32 func_000EAF10(S* s, void* n) {
    X a(func_000FDA10(n, 4));
    X b(func_000FDA10(&a, 0xD));
    X c;
    u8* p = 0;
    if (func_000EA5C0(func_000FDA10(n, 6)) >= 32) {
        s32 k = func_000EAF00(func_000FDA10(n, 6));
        if (func_000E77C0(D_0087F7B0) < k) {
            void* t = func_000FDA10(n, 6);
            p = func_000EA5D0(func_000FDA10(t, func_000E77C0(D_0087F7B0)));
        }
    }
    s32 i = s->f28;
    if (i < func_000EAF00(&a) - 1) {
        if (i != 2 && i != 9) {
            c.set(func_000FDA10(&a, i));
            s32 r = func_000EA5C0(&c);
            if (r >= 32) {
                s->f34 += r;
                u8* v = func_000EA5D0(&c);
                if (!(u8)func_002C4C60(func_000E7F90(func_000E7FB0()), s->f30, v)) return 0;
                s->f30++;
            }
        }
        s->f28++;
    } else {
        i = s->f2C;
        if (i < func_000EAF00(&b)) {
        if (func_000EAF00(func_000FDA10(&b, i)) > 0) {
            if (p == 0 || p[s->f2C] != 0) {
                s32 r = func_000EA5C0(func_000FDA10(func_000FDA10(&b, s->f2C), 0));
                if (r >= 32) {
                    s->f34 += r;
                    u8* v = func_000EA5D0(func_000FDA10(func_000FDA10(&b, s->f2C), 0));
                    if (!(u8)func_002C4C60(func_000E7F90(func_000E7FB0()), s->f30, v)) return 0;
                    s->f30++;
                }
            }
        }
        } else {
            return 1;
        }
        s->f2C++;
    }
    return 0;
}
