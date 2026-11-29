#include "common.h"
extern "C" void* D_00872F48;
extern "C" s32 D_0087F7C4[];
extern "C" s32 D_0087F7BC[];
extern "C" s32 D_0087F7B0[];
extern "C" u16 D_0087F86C[];
extern "C" s32 func_001ED750(void* p, s32 a, s32 b);
extern "C" s32 func_0010D340(void* p);
extern "C" s32 func_0010CE10(s32 a, s32 b);
extern "C" s32 func_00296BA0(void* s, s32 a);
extern "C" void func_00298100(void* s);
extern "C" void func_00298290(void* s);
extern "C" void func_00298860(void* s);
extern "C" void func_002988E0(void* s);
extern "C" void func_00298E50(void* s);
extern "C" void func_00299BA0(void* s);
extern "C" void func_00297BE0(void* s, s32 a);
extern "C" void func_003BA290(void* p);
struct Q { s32 a, b, c, d; };
struct P { s32 a, b; };
struct S {
    char pad[0x20]; char* o; s32 f24; s32 f28; s32 f2c; Q q; char pad2[0x90 - 0x40]; Q q2;
    char pad3[0xF0 - 0xA0]; s32 ff0; char pad4[0x574 - 0xF4]; s32 a574[5]; s32 a588[5]; P p59c[1];
    char pad5[0x620 - 0x5A4]; char o620[0x68C - 0x620]; u8 b68c;
};
static inline void set(S* s, s32 b, s32 c) { s->q.a = 1; s->q.b = b; s->q.c = c; s->q.d = D_0087F7BC[0]; }
extern "C" void func_00291170(S* s, char* o) {
    s->o = o;
    s->f24 = func_001ED750(D_00872F48, 0, 0);
    s->f28 = D_0087F7C4[0];
    *(s32*)(s->o + 0x344) = s->f24;
    s32 k = 0;
    if (s->f28 == 1) {
        switch (D_0087F7BC[0]) {
        case 0: k = 0; break;
        case 1: k = 1; break;
        case 2: k = 2; break;
        case 3: k = 3; break;
        case 4: k = 4; break;
        }
    }
    s32 a;
    s32 b;
    if (func_0010D340(D_0087F7B0) == 0) {
        a = s->a574[k];
        b = s->a588[k];
    } else {
        u16 i = D_0087F86C[0];
        a = s->p59c[i].a;
        b = s->p59c[i].b;
    }
    s32 r = func_00296BA0(s, a);
    if (r == -1) {
        if (s->f28 == 0) {
            if (func_0010D340(D_0087F7B0) != 0 && func_0010CE10(D_0087F7B0[0], D_0087F7BC[0]) == 0) set(s, 6, -1);
            else set(s, 2, -1);
        } else set(s, 0x10, -1);
    } else set(s, r, b);
    s->q2 = s->q;
    func_00298100(s);
    func_00298290(s);
    func_00298860(s);
    func_002988E0(s);
    func_00298E50(s);
    func_00299BA0(s);
    s->f2c = 0;
    func_00297BE0(s, 0);
    if (s->f28 == 1) func_003BA290(s->o620);
    s->ff0 = 0;
    s->b68c = 1;
}
