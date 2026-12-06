#include "common.h"
extern "C" u8 D_00859930[];
extern "C" char* D_00872CD8;
extern "C" char D_00872C48;
extern "C" char* D_00872C64;
extern "C" char D_00872C54;
extern "C" char D_00877120[];
extern "C" char D_008771D0[];
extern "C" char D_00897C20[];
extern "C" char D_00897C30[];
extern "C" void func_000FC870(void*);
extern "C" void TMainTask_Construct(char*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(char*, void*, char*);
extern "C" char* func_000E5540(char*, int);
extern "C" void func_000E4710(char*);
extern "C" void func_000D2F60(char*);
extern "C" void func_000D2F90();
extern "C" void func_000D3100(char*);
extern "C" void func_000D9040(void*);
extern "C" void func_0044DAC0(void*, int);
extern "C" void func_000D85F0(void*, int);
extern "C" void func_000D6BF0(void*);
extern "C" char* MItemGet_Destruct(char* t, s16 flag) {
    if (t) {
        *(void**)t = D_00859930;
        func_000FC870(t);
        *(int*)(*(char**)(t + 4) + 0x130) = 0;
        int i = 3;
        do {
            if (D_00872CD8 == 0) {
                if (D_00872C48 == 0) {
                    TMainTask_Construct(D_00877120);
                    func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00897C20);
                    D_00872C48 = 1;
                }
                D_00872CD8 = D_00877120;
            }
            char* x = func_000E5540(D_00872CD8, i);
            if (x) func_000E4710(x);
            i++;
        } while (i < 16);
        if (D_00872C64 == 0) {
            if (D_00872C54 == 0) {
                func_000D2F60(D_008771D0);
                func_00539F80(D_008771D0, (void*)func_000D2F90, D_00897C30);
                D_00872C54 = 1;
            }
            D_00872C64 = D_008771D0;
        }
        func_000D3100(D_00872C64);
        func_000D9040(t);
        func_0044DAC0(*(char**)(t + 4), 1);
        func_000D85F0(t, 0);
        if (flag > 0) func_000D6BF0(t);
    }
    return t;
}
/* MItemGet_Destruct was func_0044D5B0 (address 0x0044D5B0); evidence: analysis/naming/names.csv */
