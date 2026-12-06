#include "common.h"
extern "C" u8 D_00877240[];
extern "C" u8* D_00873C08;
extern "C" s8 D_00872C60;
extern "C" int D_00815CA0[];
extern "C" void CTextureSwap_Construct(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void* func_005096A0(void*, void*);
extern "C" void func_005095F0(void*, void*);
extern "C" void func_00504790(int);
extern "C" void func_000D6700(int);
extern "C" void func_000D6BF0(void*);
extern "C" void CTextureSwap_Destruct();
extern "C" u8 D_0089B440[];
static inline u8* getm() {
    if (!D_00873C08) {
        if (!D_00872C60) {
            CTextureSwap_Construct(D_00877240);
            func_00539F80(D_00877240, (void*)CTextureSwap_Destruct, D_0089B440);
            D_00872C60 = 1;
        }
        D_00873C08 = D_00877240;
    }
    return D_00873C08;
}
struct O { char pad[0x70]; int f70; int f74; int pad2[2]; int f80; };
extern "C" O* func_005064C0(O* t, s16 flag) {
    if (t) {
        int s = D_00815CA0[0];
        if (t->f80 != *(volatile int*)&D_00815CA0[0]) {
            int* r = (int*)func_005096A0(getm(), &t->f80);
            func_00504790(r[1]);
            func_005095F0(getm(), &t->f80);
            t->f80 = s;
        }
        if (t->f74) {
            func_000D6700(t->f74);
            t->f74 = 0;
        }
        t->f70 = 0;
        if (flag > 0) func_000D6BF0(t);
    }
    return t;
}
