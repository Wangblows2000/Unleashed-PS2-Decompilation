#include "common.h"
class O;
typedef void (O::*PM)();
struct P6 { u8 a, b; char c[4]; };
class O {
public:
    int f0;
    int f4;
    u8 p8[0x10C - 8];
    u8 b10C;
    u8 p10D[0x240 - 0x10D];
    char m240[0x20];
    PM pm;
    int f26C;
    int f270, f274, f278;
    void* f27C;
    u8 p280[4];
    u8 b284, b285;
    s8 b286;
    u8 b287;
    int f288, f28C;
    void func_00503330();
    void func_005033C0();
};
extern "C" void func_0066EB90(int, int, P6*);
extern "C" int func_0066EAD8(int, int, int, int);
extern "C" void func_000D6700(void*);
extern "C" void func_0067ECC8(void*, int, int);
extern "C" void CAnalysisPadBase_vfunc02(O*);
extern "C" void func_005031D0(O* s, u32* ev) {
    switch (*ev) {
    case 0:
        if (s->b286) {
            P6 x = { 0 };
            x.a = 0;
            x.b = 0;
            s->b287 = 0;
            s->f26C = 0;
            func_0066EB90(s->f288, s->f28C, &x);
        }
        s->f270 = 0;
        s->f274 = 0;
        s->f278 = 0;
        if (s->f27C) {
            func_000D6700(s->f27C);
            s->f27C = 0;
        }
        func_0067ECC8(s->m240, 0, 0x20);
        CAnalysisPadBase_vfunc02(s);
        s->b10C = 0;
        s->b284 = 0;
        s->b285 = 0;
        s->b286 = 0;
        s->b287 = 0;
        s->f4 = 0;
        s->pm = &O::func_00503330;
        break;
    case 2:
    case 6:
        if (func_0066EAD8(s->f288, s->f28C, 1, 3) == 1) s->b284 = 1;
        s->pm = &O::func_005033C0;
        break;
    case 1:
    case 3:
    case 4:
    case 5:
    case 7:
        break;
    }
}
