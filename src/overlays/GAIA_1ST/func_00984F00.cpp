#include "common.h"
struct RC { virtual ~RC() {} u16 unk4; s16 unk6; };
struct O { u8 u0[0xFD0]; RC* arr[3]; s32 w[3]; };
extern "C" void func_0023AF60(O*, s32);
extern "C" void func_00984F00(O* s) {
    for (u32 i = 0; i < 3; i++) {
        func_0023AF60(s, *(s32*)((u8*)s + i * 4 + 0xFDC));
        RC* p = *(RC**)((u8*)s + i * 4 + 0xFD0);
        if (p) {
            if (p->unk4 != 0) {
                if (--p->unk6 == 0) delete p;
            }
            *(RC**)((u8*)s + i * 4 + 0xFD0) = 0;
        }
    }
}
