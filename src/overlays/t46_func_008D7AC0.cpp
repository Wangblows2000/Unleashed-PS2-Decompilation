#include "common.h"
class O {
public:
    char p0[0x4D0]; u8 u4D0[0x50];
    char p1[0x524 - 0x520]; f32 u524;
    char p2[0x994 - 0x528]; s32 u994;
    char p3[0xA00 - 0x998]; s32 uA00;
    char p4[0xA38 - 0xA04]; s32 uA38; s32 uA3C; s32 uA40;
    char p5[0xA48 - 0xA44]; s32 uA48;
    char p6[0xAE0 - 0xA4C]; f32 uAE0;
    char p7[0xAEC - 0xAE4]; s32 uAEC;
    void func_008D7850(); void func_008D7A30(); void func_008D87F0(); void func_008D8A80();
    void func_008D94E0(); void func_008D9810(); void func_008D9BE0();
};
typedef void (O::*PM)();
extern "C" void* D_00873234;
extern "C" s8 D_00873F90;
extern "C" u8 D_00948170[];
extern "C" u8 D_00948450[];
extern "C" void func_002AF3C0(void* p);
extern "C" void func_002AF400(void* p, s32 a);
extern "C" void func_00539F80(void* o, void* d, void* r);
extern "C" s32 func_002AF780(void* m, s32 a, void* b, s32 c, s32 d);
inline void* GetMgr() {
    if (D_00873234 == 0) {
        if (D_00873F90 == 0) {
            func_002AF3C0(D_00948170);
            func_00539F80(D_00948170, (void*)func_002AF400, D_00948450);
            D_00873F90 = 1;
        }
        D_00873234 = D_00948170;
    }
    return D_00873234;
}
extern "C" void func_008D7AC0(O* s) {
    if (s->u524 >= 2.25f + s->uAE0) {
        if (s->uA00 == 1) {
            func_002AF780(GetMgr(), 0x63, s->u4D0, 0, 1);
            s->uAEC = 1;
            s->u994 = 0;
        }
        s->uA48 = 0;
        PM tab[7] = { &O::func_008D7850, &O::func_008D7A30, &O::func_008D87F0, &O::func_008D8A80,
                      &O::func_008D94E0, &O::func_008D9810, &O::func_008D9BE0 };
        s->uA40 = s->uA3C;
        s->uA3C = 2;
        s->uA38 = 0;
        (s->*tab[s->uA3C])();
    }
}
