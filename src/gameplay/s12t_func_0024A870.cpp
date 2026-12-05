#include "common.h"
extern "C" void func_002C2510(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_002C2570();
extern "C" void func_002C0BE0(int, int, int);
extern "C" void func_002C2230(int, int);
extern "C" void func_002C2260(int, int);
extern "C" void func_002C4FC0(int, int, int, int, int, int);
extern "C" void func_0024ADA0(char*, int);
struct G { u8 on; char pad[3]; int h; int c; };
struct E { int snd; int type; };
extern char D_00874A00[];
extern char D_00880FD0[];
extern G* D_00873264;
extern char D_00872C2C;
extern E D_007C80F0[];
#define X(a) extern const int D_##a;
X(007C8030) X(007C8034) X(007C8038) X(007C803C) X(007C8040) X(007C8044) X(007C8048)
X(007C804C) X(007C8050) X(007C8054) X(007C8058) X(007C805C) X(007C8060) X(007C8064)
X(007C8068) X(007C806C) X(007C8070) X(007C8074) X(007C8078) X(007C807C) X(007C8080)
X(007C8084) X(007C8088) X(007C808C) X(007C8090) X(007C8094) X(007C8098) X(007C809C)

static inline G* Get() {
    if (D_00873264 == 0) {
        if (D_00872C2C == 0) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_00880FD0);
            D_00872C2C = 1;
        }
        D_00873264 = (G*)D_00874A00;
    }
    return D_00873264;
}

static inline int Pick0(u32 st) {
    switch (st) {
            case 4: return D_007C8068;
            case 3: return D_007C807C;
            case 2: return D_007C806C;
            case 5: return D_007C8080;
            case 7: return D_007C8078;
            case 8: return D_007C8074;
            case 0: case 1: case 6: case 9: default: return D_007C8070;
    }
}
static inline int Pick1(u32 st) {
    switch (st) {
            case 4: return D_007C8030;
            case 3: return D_007C8044;
            case 2: return D_007C8034;
            case 5: return D_007C8048;
            case 7: return D_007C8040;
            case 8: return D_007C803C;
            case 0: case 1: case 6: case 9: default: return D_007C8038;
    }
}
static inline int Pick2(u32 st) {
    switch (st) {
        case 4: return D_007C804C;
        case 3: return D_007C8060;
        case 2: return D_007C8050;
        case 5: return D_007C8064;
        case 7: return D_007C805C;
        case 8: return D_007C8058;
        case 0: case 1: case 6: case 9: default: return D_007C8054;
    }
}
static inline int Pick3(u32 st) {
    switch (st) {
        case 4: return D_007C8084;
        case 3: return D_007C8098;
        case 2: return D_007C8088;
        case 5: return D_007C809C;
        case 7: return D_007C8094;
        case 8: return D_007C8090;
        case 0: case 1: case 6: case 9: default: return D_007C808C;
    }
}

extern "C" void func_0024A870(char* self, int idx) {
    int snd = D_007C80F0[idx].snd;
    if (idx == 0x3C) {
        func_002C0BE0(Get()->c, 0xC, 0);
        func_002C2230(Get()->c, 1);
    } else if (idx == 0x3D) {
        func_002C2230(Get()->c, 1);
    } else if (idx == 0x32) {
        func_002C2260(Get()->c, 1);
    }
    if (idx == 1) {
        if (*(u8*)(self + 0x37E)) {
            snd = Pick0(*(u32*)(self + 0x2774));
        } else {
            snd = Pick1(*(u32*)(self + 0x2774));
        }
    } else if (idx == 0x1B) {
        snd = Pick2(*(u32*)(self + 0x2774));
    } else if (idx == 4) {
        snd = Pick3(*(u32*)(self + 0x2774));
    }
    if (snd == 0) return;
    if (D_007C80F0[idx].type == 1) {
        if (snd) {
            G* g = Get();
            if (g && g->on && g->h) func_002C4FC0(g->h, snd, 100, 0, 1, 0);
        }
    } else {
        func_0024ADA0(self, snd);
    }
}
