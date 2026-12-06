#include "common.h"
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void TObject_Construct(void*, void*);
extern u8 D_0085CE10[];
extern "C" void func_000FD090(void*);
extern "C" void DisplayerBase_Construct2(void*);
extern "C" void NNTexList_Construct(void*);
extern "C" void func_004DDCB0(void*, void*, void*);
extern "C" void func_000FE160(void*, void*);
extern void* D_008727B0;
extern "C" void* func_004DDBE0(void* a, char* b, void* c) {
    if (*(s32*)(b + 0x18) <= 16) return 0;
    char* p;
    if ((p = (char*)func_000D6BD0(0x100)) != 0) {
        TObject_Construct(p, a);
        *(void**)(p + 0x1C) = D_0085CE10;
        func_000FD090(p + 0x30);
        DisplayerBase_Construct2(p + 0x64);
        NNTexList_Construct(p + 0x90);
        *(void**)p = D_008727B0;
        func_004DDCB0(p, b, c);
        func_000FE160(p + 0x30, c);
        *(s32*)(p + 0x20) = 1;
        *(s32*)(p + 0xF4) = 0;
    }
    return p;
}
