#include "common.h"
struct S32Str { u32 flag; u32 pad; char* p; u32 pad2; };
extern "C" void func_00332800(S32Str*, void*, s32);
extern "C" s32 func_002173B0(void*, void*);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern "C" void func_00334040(void*, s32);
extern "C" void func_00334250(void*, s32);
extern "C" void func_000D2760(void*, s32);
#define CS(s) (((s).flag & 1) ? (void*)(s).p : (void*)((char*)&(s) + 1))
extern "C" void func_00335030(char* self) {
    u32 i = 0;
    do {
        s32* p = (s32*)(self + i * 4 + 0xB8);
        switch (*p) {
        case 0: {
            S32Str s;
            func_00332800(&s, self, i);
            if (func_002173B0(self + 0x1A4, CS(s))) {
                if (*p >= 0) *p = *p + 1;
                if (i == 0) *(s32*)(self + 0x70) = func_002C5C30(0x1403A9, 0x10, 1, 0);
                func_002C5C30(0x1303A9, 0x10, 1, 0);
            }
            func_000D2760(&s, -1);
            break;
        }
        case 1:
            func_00334040(self, i);
            break;
        case 2:
            func_00334250(self, i);
            break;
        }
        i++;
    } while (i < 8);
}
