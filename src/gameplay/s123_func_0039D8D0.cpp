#include "common.h"
extern "C" s32 D_0087F7C4[];
extern "C" s32 D_0087F7B0[];
extern "C" f32 D_00761220[];
extern "C" f32 D_00761448[];
extern "C" void* D_00872F48;
extern "C" u32 func_001EE370(void* a);
extern "C" f32 func_001EE380(void* a, int i);
extern "C" int func_0010D300(void* a);
extern "C" int func_0039DA30(void* a);
extern "C" int func_0039DA60(void* a);
extern "C" int func_0039DAD0(void* a);
extern "C" void func_0039D8D0(char* self) {
    int s1;
    if (D_0087F7C4[0] == 0) {
        f32 v = func_001EE380(D_00872F48, func_001EE370(D_00872F48) - 1);
        f32 t[3];
        int k = D_0087F7B0[0];
        if (k == 0x58) {
            t[0] = D_00761448[0];
            t[1] = D_00761448[1];
            t[2] = D_00761448[2];
        } else {
            f32* p = D_00761220 + k * 3;
            t[0] = p[0];
            t[1] = p[1];
            t[2] = p[2];
        }
        unsigned i = 0;
        for (; i < 3; i++) {
            if (v < t[i]) break;
        }
        s1 = 3 - i;
    } else {
        s1 = 0;
        if (func_0010D300(D_0087F7B0)) {
            if (func_0039DA30(self)) s1 = 3;
        } else {
            if (func_0039DA30(self)) s1++;
            if (func_0039DA60(self)) s1++;
            if (func_0039DAD0(self)) s1++;
        }
    }
    *(s32*)(self + 0xC6C) = s1;
}
