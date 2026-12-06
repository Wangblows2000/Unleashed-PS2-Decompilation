#include "common.h"
extern char D_00877120[];
extern char D_008812E0[];
extern "C" u8 D_00851D50[];
extern "C" void TMainTask_Destruct();
extern void* D_00872CD8;
extern s8 D_00872C48;
extern "C" void TMainTask_Construct(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void* func_000E5540(void*, int);
extern "C" void TObject_Construct(void*, void*);
extern "C" char* CTrickJumpQTE_Construct(char* t) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_008812E0);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    TObject_Construct(t, func_000E5540(D_00872CD8, 6));
    *(void**)(t + 0x1C) = D_00851D50;
    *(int*)(t + 0x20) = 0;
    *(u8*)(t + 0x24) = 0;
    *(u8*)(t + 0x25) = 0;
    *(u8*)(t + 0x26) = 0;
    *(u8*)(t + 0x27) = 0;
    *(u8*)(t + 0x28) = 0;
    *(int*)(t + 0x2C) = 0;
    *(int*)(t + 0x30) = 0;
    *(int*)(t + 0x38) = 0;
    *(int*)(t + 0x3C) = 0;
    *(int*)(t + 0x40) = 0;
    *(int*)(t + 0x48) = 0;
    *(int*)(t + 0x4C) = 0;
    *(int*)(t + 0x50) = 0;
    return t;
}
/* CTrickJumpQTE_Construct was func_0027CFE0 (address 0x0027CFE0); evidence: analysis/naming/names.csv */
