#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
extern "C" u8 D_00854E30[];
extern "C" u8 D_00854E60[];
extern S509 D_0087C7C0;
extern W19B D_00886B50;
extern S509* D_00872D88;
extern s8 D_00872D50;
extern "C" s32 D_008733B4;
extern "C" void func_00109CD0(S509*);
extern "C" void func_00109D60();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" void func_00109FD0(S509*, void*);
extern "C" void func_003637F0(void*, s32);
extern "C" void func_0010BA90(void*, s32);
extern "C" void TObject_Destruct(void*, s32);
extern "C" void func_000D6BF0(void*);
extern "C" char* func_003617A0(char* t, s16 flag) {
    if (t) {
        *(void**)(t + 0x1C) = D_00854E30;
        *(void**)(t + 0x48) = D_00854E60;
        char* m = t;
        if (t) m += 0x20;
        if (!D_00872D88) {
            if (!D_00872D50) {
                func_00109CD0(&D_0087C7C0);
                func_00539F80(&D_0087C7C0, func_00109D60, &D_00886B50);
                D_00872D50 = 1;
            }
            D_00872D88 = &D_0087C7C0;
        }
        func_00109FD0(D_00872D88, m);
        D_008733B4 = 0;
        func_003637F0(t + 0x4C, -1);
        func_0010BA90(t + 0x20, 0);
        TObject_Destruct(t, 0);
        if (flag > 0) func_000D6BF0(t);
    }
    return t;
}
