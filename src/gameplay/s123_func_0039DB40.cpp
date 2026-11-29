#include "common.h"
extern "C" void* D_00872F48;
extern "C" f32 D_0087007C;
extern "C" char D_0087F7B0[];
extern "C" u8 D_00890F10[];
extern "C" u32 func_001EE370(void* a);
extern "C" f32 func_001EE380(void* a, u32 i);
extern "C" f32 func_001EE390(void* a, u32 i);
extern "C" int func_0039E0F0(void* a, f32 f, f32 g);
extern "C" void func_0039D8D0(void* a);
extern "C" int func_0010D300(void* a);
extern "C" int func_0010D340(void* a);
extern "C" void func_0039DB40(char* self) {
    u32 n = func_001EE370(D_00872F48);
    u32 i = 0;
    goto test;
body:
    *(f32*)(self + i * 4 + 0xCD0) = func_001EE390(D_00872F48, i);
    i++;
test:
    if (i < n) goto body;
    f32 f = func_001EE380(D_00872F48, func_001EE370(D_00872F48) - 1);
    if (func_0039E0F0(self, f, 3600.0f)) f = D_0087007C;
    *(f32*)(self + 0xCF4) = f;
    func_0039E0F0(self, func_001EE380(D_00872F48, func_001EE370(D_00872F48) - 1), 3600.0f);
    func_0039D8D0(self);
    s32 s = *(s32*)(self + 0xC6C);
    if (func_0010D300(D_0087F7B0) || func_0010D340(D_0087F7B0)) {
        if (s) *(s32*)(self + 0xC74) = 1;
    } else {
        *(s32*)(self + 0xC74) = s;
    }
    s32 d = *(s32*)(self + 0xC6C) - (D_00890F10[0] & 3);
    if (d > 0) *(s32*)(self + 0xC70) = d;
}
