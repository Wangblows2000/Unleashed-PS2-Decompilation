#include "common.h"
extern "C" void* func_000D6BD0(u32 n);
extern "C" s32 D_008711EC;
extern "C" u8 D_0084F3E0[];
extern "C" void TObject_Construct(void* p, void* a);
extern "C" void CVector_Construct13();
extern "C" void func_001F33D0();
extern "C" void __construct_array(void* p, void (*ctor)(), void (*dtor)(), u32 size, u32 n);
struct T62S1F3 {
    s32 w0;
    char pad4[0x18];
    void* vp1C;
    void* w20;
    void* w24;
    char pad28[8];
    char arr[0x800];
    s32 w830;
    void* w834;
};
extern "C" void* func_001F3440(void* a, void* b, void* c) {
    T62S1F3* p;
    if ((p = (T62S1F3*)func_000D6BD0(0x840)) != 0) {
        TObject_Construct(p, a);
        p->vp1C = D_0084F3E0;
        __construct_array(p->arr, CVector_Construct13, func_001F33D0, 0x20, 0x40);
        p->w0 = D_008711EC;
        p->w20 = b;
        p->w24 = a;
        p->w830 = 0;
        p->w834 = c;
    }
    return p;
}
