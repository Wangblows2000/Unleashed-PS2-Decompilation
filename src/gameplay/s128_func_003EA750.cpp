#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct Blk { u32 d[19]; };
extern "C" u8 D_008574F0[];
extern "C" u8 D_00857520[];
extern "C" u8 D_00857470[];
extern "C" u8 D_008574A0[];
extern "C" void func_0035C180(void*);
extern S509 D_00877120;
extern W19B D_008914D0;
extern S509* D_00872CD8;
extern s8 D_00872C48;
extern "C" void TMainTask_Construct(S509*);
extern "C" void func_000E4CE0();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" int func_000E5540(S509*, int);
extern "C" void func_00108940(void*, int, int);
extern "C" void func_003D7AB0(void*);
extern "C" void func_003D7AE0(void*);
extern "C" void func_000DA100(void*);
extern "C" void func_000DA130(void*);
extern "C" void __construct_array(void*, void (*)(void*), void (*)(void*), int, int);
extern "C" void* func_003EA750(char* t, Blk* a) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, func_000E4CE0, &D_008914D0);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    func_00108940(t, (int)a, func_000E5540(D_00872CD8, 5));
    *(void**)(t + 0x1C) = D_008574F0;
    *(void**)(t + 0x48) = D_00857520;
    *(Blk*)(t + 0x170) = *a;
    __construct_array(t + 0x1BC, func_003D7AB0, func_003D7AE0, 0x20, 3);
    __construct_array(t + 0x21C, func_000DA100, func_000DA130, 0x18, 3);
    *(int*)(t + 0x264) = 0;
    *(int*)(t + 0x268) = 0;
    *(void**)(t + 0x1C) = D_00857470;
    *(void**)(t + 0x48) = D_008574A0;
    func_0035C180(t + 0x270);
    return t;
}
