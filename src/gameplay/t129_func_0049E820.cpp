#include "common.h"
struct P2C {
    u8 on;
    char pad[3];
    void* h;
};
struct S49E820 {
    char pad0[0xD0];
    s32 d0;
    char pad1[0x1410 - 0xD4];
    s32 h1410;
    char pad2[0x1450 - 0x1414];
    s32 h1450;
    s32 h1454;
};
struct Buf40 { char b[0x40]; };
extern "C" void* D_00873234;
extern "C" s8 D_00872CEC;
extern "C" char D_0087C600[];
extern "C" P2C* D_00873264;
extern "C" s8 D_00872C2C;
extern "C" char D_00874A00[];
extern "C" char D_00898280[];
extern "C" char D_00898260[];
extern "C" s32 D_00801670[];
extern "C" s32 D_00801660[];
extern "C" f32 D_0080166C[];
extern "C" void func_002AF3C0(void* p);
extern "C" void func_002AF400(void* p, s32 n);
extern "C" void func_002C2510(void* p);
extern "C" void func_002C2570(void* p, s32 n);
extern "C" void func_00539F80(void* o, void* d, void* c);
extern "C" void func_0049F3B0(S49E820* s, Buf40* b);
extern "C" void func_001F9F50(Buf40* b, s32 n);
extern "C" s32 func_002AF780(void* m, s32 a, Buf40* b, s32 c, s32 d);
extern "C" void func_002AFBD0(void* m, s32 h);
extern "C" s32 func_0049C900(S49E820* s, s32 n, f32 f);
extern "C" void func_002C5000(void* h, s32 a, s32 b, s32 c);
static inline void* getMgr() {
    if (D_00873234 == 0) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, (void*)func_002AF400, D_00898280);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
static inline P2C* getP() {
    if (D_00873264 == 0) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_00898260);
            D_00872C2C = 1;
        }
        D_00873264 = (P2C*)D_00874A00;
    }
    return D_00873264;
}
static inline void stopH(s32 v, s32 x) {
    P2C* p = getP();
    if (p && p->on && p->h) func_002C5000(p->h, v, x, -1);
}
static inline void stopV(s32* ph, s32* px) {
    s32 x;
    s32 v = *ph;
    if (v != -1) {
        if (v >= 0) {
            x = *px;
            P2C* p = getP();
            if (p && p->on && p->h) func_002C5000(p->h, v, x, -1);
        }
        *ph = -1;
    }
}
extern "C" void func_0049E820(S49E820* s, s32 on) {
    if (on) {
        if (s->h1410 == -1) {
            Buf40 b;
            func_0049F3B0(s, &b);
            func_001F9F50(&b, 0x7FFF);
            s32 v = s->d0;
            s->h1410 = func_002AF780(getMgr(), 0x158, &b, v, 0);
        }
        if (s->h1454 == -1) s->h1454 = func_0049C900(s, 1, 1.0f);
        if (s->h1450 == -1) s->h1450 = func_0049C900(s, 0, D_0080166C[0]);
    } else {
        if (s->h1410 != -1) {
            func_002AFBD0(getMgr(), s->h1410);
            s->h1410 = -1;
        }
        stopV(&s->h1454, D_00801670);
        stopV(&s->h1450, D_00801660);
    }
}
