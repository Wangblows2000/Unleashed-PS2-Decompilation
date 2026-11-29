#include "common.h"
struct N { u8 unk0[0x14]; s32 unk14; s32 unk18; };
extern "C" N* func_000FDA10(void*, s32);
extern "C" void func_0039C850(void*, s32, s32, s32);
extern "C" void func_0039C910(void*, s32, s32, s32);
extern "C" void func_00984C20(u8* s, void* a) {
    s32 tab[18] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17 };
    func_0039C850(s + 0x5A0, 0x12, func_000FDA10(a, 2)->unk14, 0);
    for (u32 i = 0; i < 18; i++) {
        s32 x;
        s32 k = tab[i];
        x = func_000FDA10(func_000FDA10(a, 2), k)->unk18;
        func_0039C910(s + 0x5A0, k, func_000FDA10(func_000FDA10(a, 2), k)->unk14, x);
    }
}
